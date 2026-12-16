#pragma once
#include <array>
#include <cstdint>
namespace qp::experimental {
enum Action : unsigned { Ground, Drop, Ammo, Loadout, Swap, Menu, License, Weapon1, Weapon2, Weapon3, Weapon4, Weapon5, Weapon6, Weapon7, Weapon8, ActionCount };
struct Binding { std::uint32_t button=0,modifier=0; bool chord=false; };
// Capture after release; one button on release, or hold one and press a second.
struct ControllerCapture {
    bool released=false;
    std::uint32_t first=0;
    bool Step(std::uint32_t buttons, Binding& value) {
        if(!released){released=buttons==0;return false;}
        if(!first){
            if(buttons && !(buttons&(buttons-1)))first=buttons;
            return false;
        }
        if(!buttons){value={first,0,false};return true;}
        const auto second=buttons&~first;
        if((buttons&first) && second && !(second&(second-1))){
            value={second,first,true};return true;
        }
        return false;
    }
};
struct ControllerEdges {
    std::uint32_t previous=0;
    bool armed=false;
    unsigned Step(std::uint32_t buttons,bool connected,bool enabled,bool gameplay,
        const std::array<Binding,ActionCount>& bindings) {
        if(!connected || !enabled){armed=false;previous=buttons;return 0;}
        if(!armed){armed=true;previous=buttons;return 0;}
        const auto pressed=buttons & ~previous;
        previous=buttons;
        unsigned result=0;
        for(unsigned i=0;i<ActionCount;++i){
            const auto& b=bindings[i];
            if(!b.button || (b.button&(b.button-1)) || !(pressed&b.button) ||
                (!gameplay && i!=Menu))continue;
            if(b.chord && (!b.modifier || (b.modifier&(b.modifier-1)) || b.modifier==b.button || !(buttons&b.modifier)))continue;
            bool conflict=false;
            for(unsigned j=0;j<ActionCount;++j){
                if(i==j)continue;
                const auto& other=bindings[j];
                if(other.button!=b.button)continue;
                if(!b.chord && other.chord && other.modifier && other.modifier!=other.button &&
                    !(other.modifier&(other.modifier-1)) && (buttons&other.modifier))conflict=true;
                if(b.chord==other.chord && (!b.chord || b.modifier==other.modifier))conflict=true;
            }
            if(!conflict)result|=1u<<i;
        }
        return result;
    }
};
}
