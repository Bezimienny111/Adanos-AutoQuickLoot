// SPDX-License-Identifier: MPL-2.0
#include "Loot.h"
#include <cassert>
#include <cstdio>

using namespace adanos;
int main() {
    Reader reader(GetCurrentProcess());
    namespace sim=profile::simulation;
    std::vector<uint8_t> simulation(sim::state+sizeof(uintptr_t)), state(sim::heroKnockedOut+1);
    const auto address=uintptr_t(simulation.data());
    assert(!loot::heroReady(reader,address));
    auto data=state.data();
    std::memcpy(simulation.data()+sim::state,&data,sizeof(data));
    assert(loot::heroReady(reader,address));
    state[sim::heroDead]=1;
    assert(!loot::heroReady(reader,address));
    state[sim::heroDead]=0;
    state[sim::heroKnockedOut]=1;
    assert(!loot::heroReady(reader,address));
    state[sim::heroKnockedOut]=0;
    assert(loot::heroReady(reader,address));
    LootSettings config;
    lootConfig=&config;
    loadLoot(L"AutoQuickLoot.ini");
    assert(config.blocked && !config[LootActive] && !config[LootRight] && config[LootRange]==75);
    assert(config[LootToggle]==(shiftKey|VK_OEM_1) && config[LootOnce]==VK_OEM_1);
    loot::Button button;
    assert(!button.edge(true) && !button.edge(false) && button.edge(true) && !button.edge(true));
    assert(loot::ignored(" a ;B;ccc","b") && !loot::ignored("aaa;b","a"));
    auto item=[](float x,const char* name,unsigned use=0){
        Object obj{};
        obj.kind=2;
        obj.focusable=1;
        obj.position.x=x;
        obj.name[0]=uint8_t(strlen(name)*2);
        std::memcpy(obj.name+1,name,strlen(name));
        obj.useType=use;
        return obj;
    };
    Object objects[]{item(7.5f,"It_Gold"),item(2,"It_Plant",17),item(1,"It_Bradley_SlaveList"),
                     item(7.51f,"It_Gold"),item(1,"Chest",106),item(1,"It_Axe"),item(1,"It_Axe")};
    objects[5].removed=1;
    objects[6].kind=3;
    Pose poses[3]{};
    poses[0].id=12;
    poses[1].id=5;
    poses[1].lootable=1;
    poses[1].matrix[12]=30;
    poses[1].hasRagdoll=1;
    poses[1].ragdoll.x=4;
    poses[2].id=8;
    poses[2].matrix[12]=25;
    loot::Area area;
    auto scan=[&](bool watched=false){area.scan(reader,config,{},12,watched,objects,poses);};
    scan();
    assert(area.targets.size()==3 && area.targets[0].index==1 && area.targets[1].body && area.targets[2].index==0);
    scan(true);
    assert(area.skipped && area.targets.size()==2 && area.targets[0].index==1 && area.targets[1].body);
    poses[2].matrix[12]=16;
    scan();
    assert(!area.skipped && area.targets.size()==3);
    config[LootCaution]=2;
    scan();
    assert(area.skipped && area.targets.size()==2);
    config[LootBodies]=0;
    config[LootPlants]=0;
    scan();
    assert(area.targets.empty());
    config[LootCaution]=0;
    scan();
    assert(area.targets.size()==1 && area.targets[0].index==0);
    objects[0].removed=1;
    scan();
    assert(area.targets.empty());
    puts("AutoQuickLoot: defaults, keys, range, order, NPC, bodies, categories and exclusions OK");
}
