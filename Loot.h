// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Plugin.h"
#include "Reader.h"
#include <span>

namespace adanos::loot {

struct Button {
    bool held=true;
    bool edge(bool down) {
        bool pressed=down && !held;
        held=down;
        return pressed;
    }
};

inline bool ignored(std::string_view names,std::string_view id) {
    while (!names.empty()) {
        auto end=names.find(';');
        auto token=names.substr(0,end);
        while (!token.empty() && token.front()==' ') token.remove_prefix(1);
        while (!token.empty() && token.back()==' ') token.remove_suffix(1);
        if (token.size()==id.size() && !_strnicmp(token.data(),id.data(),id.size())) return true;
        if (end==names.npos) break;
        names.remove_prefix(end+1);
    }
    return false;
}

// heroKnockedOut returns an optional structure, not bool. Both simulation
// accessors also require a stopped simulation worker. Only sample their flags.
inline bool heroReady(const Reader& reader,uintptr_t simulation) {
    namespace sim=profile::simulation;
    uintptr_t state{},check{};
    uint8_t dead{},knockedOut{};
    return reader.get(simulation+sim::state,state) && state>65536 &&
           reader.get(state+sim::heroDead,dead) && !dead &&
           reader.get(state+sim::heroKnockedOut,knockedOut) && !knockedOut &&
           reader.get(simulation+sim::state,check) && state==check;
}

struct Target {
    unsigned index;
    float distance2;
    Vec3 point;
    bool body;
};

struct Area {
    std::vector<Target> targets;
    std::vector<Vec3> observers;
    bool skipped=false;

    void scan(const Reader& reader,LootSettings& config,Vec3 hero,unsigned heroId,bool watched,
              std::span<const Object> objects,std::span<const Pose> poses) {
        targets.clear();
        observers.clear();
        skipped=false;
        const float radius=config[LootRange]*.1f;
        const unsigned caution=config[LootCaution];
        for (const auto& pose:poses) {
            if (pose.id==heroId || pose.id==0) continue;
            if (pose.lootable!=1) {
                if (caution==2 && (pose.feet()-hero).squared()<=(radius+10)*(radius+10))
                    observers.push_back(pose.feet());
                continue;
            }
            if (!config[LootBodies]) continue;
            auto point=pose.hasRagdoll==1 ? pose.ragdoll : pose.feet()+Vec3{0,.3f,0};
            auto d=(point-hero).squared();
            if (d<=radius*radius) targets.push_back({pose.id,d,point,true});
        }
        const bool items=config[LootItems]!=0, plants=config[LootPlants]!=0;
        if (items || plants) for (unsigned i=0;i<objects.size();++i) {
            const auto& obj=objects[i];
            if (obj.kind!=2 || obj.removed || obj.focusable!=1 || obj.useType==0x6a) continue;
            float d=(obj.position-hero).squared();
            if (!(d<=radius*radius)) continue;
            auto id=reader.name(obj);
            if (id.empty() || ignored(config.ignored,id)) continue;
            for (auto& ch:id) if (ch>='A' && ch<='Z') ch+='a'-'A';
            auto type=classify(2,id,obj.useType);
            if (isPlant(type) ? !plants : !items) continue;
            // Adanos excludes use type 17 in GameSimulation::mindsTheft.
            if (caution && obj.useType!=17 && (watched || std::any_of(observers.begin(),observers.end(),[&](Vec3 npc){
                return (npc-hero).squared()<=100 || (npc-obj.position).squared()<=100;
            }))) {
                skipped=true;
                continue;
            }
            targets.push_back({i,d,obj.position+Vec3{0,.08f,0},false});
        }
        std::sort(targets.begin(),targets.end(),[](auto& a,auto& b){return a.distance2<b.distance2;});
    }
};

} // namespace adanos::loot
