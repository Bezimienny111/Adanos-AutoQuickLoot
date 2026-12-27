// SPDX-License-Identifier: MPL-2.0
#include "Loot.h"

using namespace adanos;

namespace {
LootSettings config;

// Win64, Adanos 1.3.1 (1e5bb572). Core checks the complete EXE hash before enabling callbacks.
// libc++ passes these aggregates indirectly. No STL objects cross the DLL boundary.
struct Focus { unsigned index; float distance; };
struct OptionalId { uint8_t bytes[20], present; };
struct Text { const char* data; size_t length; };
static_assert(sizeof(Focus)==8 && sizeof(OptionalId)==21 && sizeof(Text)==16);

template<class T> T native(uintptr_t rva) {
    return std::bit_cast<T>(uintptr_t(GetModuleHandleW(nullptr))+rva);
}

class Game {
    Reader reader{GetCurrentProcess()};
    loot::Area area;
    uintptr_t app{},simulation{},interaction{};
    Vec3 hero{};

    bool visible(Vec3 point) const {
        auto sight=native<bool(*)(uintptr_t,Vec3,Vec3,OptionalId)>(0x8f810);
        return sight(app,hero+Vec3{0,1.55f,0},point,{}) ||
               sight(app,hero+Vec3{0,.45f,0},point,{});
    }

    bool takeBody(unsigned id,uint8_t mode) const {
        // Same character page, inventory seed and name as collectFocusCharacters/updateBodyLoot.
        uintptr_t count{},page{},root{},catalog{};
        if (!id || !reader.get(simulation+0x8138,count) || id>=count || count>100000 ||
            !reader.get(simulation+0x130+(id>>8)*8,page) || page<=65536 ||
            !reader.get(app+0x2c78,catalog) || !catalog ||
            !reader.get(app+profile::app::bodies,root) || reader.emptyInventory(root,id)) return false;
        auto character=page+(id&255)*0x128;
        uint8_t name[24]{},active{},eligible{};
        if (!reader.get(character+4,active) || !reader.get(character+0x114,eligible) ||
            (!active && !eligible) || !reader.get(character+8,name)) return false;
        auto text=reader.engineString(name);
        if (text.empty()) return false;
        auto inventory=native<uintptr_t(*)(uintptr_t,unsigned,uint8_t)>(0x9e270)(app,id,mode);
        Array stacks{};
        if (!inventory || !reader.get(inventory+8,stacks) || !stacks.valid(profile::interaction::stackSize) ||
            stacks.begin==stacks.end) return false;
        auto take=native<int(*)(uintptr_t,unsigned,uintptr_t,Text)>(0x434d30);
        return take(interaction,id,inventory,{text.data(),text.size()})>0;
    }

public:
    LootNotice collect(HWND window,bool automatic,bool right) {
        auto state=reader.menuState(window);
        if (!state.canToggle || state.paused || state.page!=0) return LootNotice::Waiting;
        app=state.app;
        simulation=state.simulation;
        uintptr_t snapshot{},physics{};
        unsigned heroId{};
        uint8_t combat{},busy{},transformed{},watched{};
        Vital hp{};
        if (!reader.get(app+0x1458,snapshot) || snapshot<=65536 ||
            !reader.get(snapshot+0x23c,transformed) || !reader.get(snapshot+0x240,heroId) ||
            !reader.get(snapshot+0x244,watched) || !reader.get(snapshot+0x260,combat) ||
            !reader.get(app+0xfe8,physics) || !physics ||
            !reader.get(app+profile::app::interaction,interaction) || !interaction ||
            !reader.get(app+profile::app::vitals,hp) || !hp.valid() || hp.current<=0 ||
            !reader.get(app+profile::app::player,hero) || !(hero.squared()<1e8f)) return LootNotice::Snapshot;
        for (auto offset:{0x1288,0x12c8,0x12e8})
            if (!reader.get(app+offset,busy) || busy) return LootNotice::Busy;
        using Check=bool(*)(uintptr_t);
        if (native<Check>(0x8fbd0)(app)) return LootNotice::Focus;
        if (!loot::heroReady(reader,simulation)) return LootNotice::Incapacitated;
        if (combat && (right || !config[LootCombat])) return LootNotice::Combat;
        if (transformed && !config[LootTransform]) return LootNotice::Transformed;
        uint8_t hands[24]{};
        if ((right || !config[LootHands]) && (!reader.get(app+0x1540,hands) ||
            reader.engineString(hands)!="none_none")) return LootNotice::Hands;

        Interactions world{};
        Array characters{};
        if (!reader.get(reader.address.objects,world) || !world.valid() ||
            !reader.get(app+profile::app::poses,characters) || !characters.valid(sizeof(Pose)) ||
            characters.begin==characters.end) return LootNotice::Objects;
        // Borrow the live frame only on its owning thread. No position or inventory survives a frame.
        std::span poses(reinterpret_cast<const Pose*>(characters.begin),(characters.end-characters.begin)/sizeof(Pose));
        std::span objects(reinterpret_cast<const Object*>(world.entries.begin),world.count());
        area.scan(reader,config,hero,heroId,watched!=0,objects,poses);
        unsigned taken=0;
        bool inSight=false;
        for (auto target:area.targets) {
            if (config.blocked || (automatic && taken>=8)) break;
            if (!visible(target.point)) continue;
            inSight=true;
            if (target.body) {
                auto pose=std::find_if(poses.begin(),poses.end(),[&](const Pose& p){return p.id==target.index;});
                if (pose!=poses.end() && pose->lootable==1 && takeBody(pose->id,pose->bodyMode)) ++taken;
            } else {
                Array current{};
                if (!reader.get(reader.address.objects,current) || current.begin!=world.entries.begin ||
                    current.end!=world.entries.end) break;
                const auto& object=objects[target.index];
                if (!object.visible() || object.kind!=2 || object.useType==0x6a) continue;
                Focus focus{target.index,std::sqrt(target.distance2)};
                auto take=native<bool(*)(uintptr_t,const Focus*)>(0x88b80);
                uint8_t removed{};
                if (take(app,&focus) && reader.get(current.begin+target.index*sizeof(Object)+offsetof(Object,removed),removed)
                    && removed==1) ++taken;
            }
        }
        if (taken) return automatic ? LootNotice::Active : LootNotice::Once;
        if (area.skipped) return LootNotice::Nearby;
        if (!area.targets.empty()) return inSight ? LootNotice::Refused : LootNotice::Hidden;
        return automatic ? LootNotice::Active : LootNotice::Empty;
    }
};

void frame() {
    static Game game;
    static loot::Button toggle,once,mouse;
    static ULONGLONG next{},until{};
    auto down=[](unsigned key){return GetAsyncKeyState(int(key))<0;};
    auto mods=modifiers(down(VK_CONTROL),down(VK_SHIFT),down(VK_MENU));
    auto pressed=[&](loot::Button& key,unsigned code){
        return key.edge(code && down(code&255)) && (code&~255u)==mods;
    };
    bool switching=pressed(toggle,config[LootToggle]);
    bool manual=pressed(once,config[LootOnce]);
    bool right=mouse.edge(down(VK_RBUTTON)) && config[LootRight] && !mods;
    if (config.notice==LootNotice::Error) return;
    HWND window=GetActiveWindow();
    if (config.blocked || !window || window!=GetForegroundWindow() || IsIconic(window) ||
        GetWindowThreadProcessId(window,nullptr)!=GetCurrentThreadId()) {
        config.notice=LootNotice::None;
        return;
    }
    auto now=GetTickCount64();
    if (switching) {
        Reader reader(GetCurrentProcess());
        auto state=reader.menuState(window);
        if (!state.canToggle || state.page || state.paused) {
            config.notice=LootNotice::Waiting;
            until=now+1400;
            return;
        }
        config[LootActive]=!config[LootActive];
        next=until=0;
        if (!config[LootActive]) {
            config.notice=LootNotice::Disabled;
            until=now+1400;
            return;
        }
    }
    bool automatic=config[LootActive]!=0;
    if (!automatic && !manual && !right) {
        if (now>=until) config.notice=LootNotice::None;
        return;
    }
    if (automatic && now<next) return;
    next=now+500;
    until=automatic ? 0 : now+1400;
    config.notice=game.collect(window,automatic,right && !automatic);
}
}

extern "C" __declspec(dllexport) LootSettings* GetAdanosLootV1() { return &config; }
extern "C" __declspec(dllexport) const PluginV1* GetAdanosPluginV1() {
    static const PluginV1 api{.tab=LootTab,.countFrame=frame};
    return &api;
}
