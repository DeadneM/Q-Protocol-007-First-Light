#pragma once
#include "NativeInventory.h"
#include <vector>

namespace qp::runtime {
struct SourceComponents {
    bool valid = false;
    std::vector<std::uintptr_t> components;
};

// 1.4 native spawn loop: begin/end at spawner+18/+20; stride 18h.
// The first 16 bytes are the entity reference; +10h caches the typed component.
// Never identify the component by assuming it equals reference.pointer.
template<class Reader>
SourceComponents ReadSourceComponents(Reader& read,std::uintptr_t base,std::uint32_t mask,
    std::uintptr_t spawner,std::uintptr_t expectedVtable) {
    SourceComponents result{};
    NativeRange range{},after{};
    if(!mask||!spawner||!read(spawner+0x18,range)||range.end<range.begin||
        (range.end-range.begin)%sizeof(CharacterBinding)||range.end-range.begin>0x10000||
        (!range.begin&&range.end))return result;
    std::vector<CharacterBinding> selected;
    std::vector<std::uintptr_t> addresses;
    for(auto at=range.begin;at<range.end;at+=sizeof(CharacterBinding)) {
        CharacterBinding binding{};std::uintptr_t vtable=0;
        if(!read(at,binding))return {};
        if(!binding.component||!LiveEntity(read,base,mask,binding.reference))continue;
        if(!read(binding.component,vtable))return {};
        if(vtable!=expectedVtable)continue;
        selected.push_back(binding);addresses.push_back(at);
    }
    for(std::size_t i=0;i<selected.size();++i) {
        CharacterBinding stable{};std::uintptr_t vtable=0;
        if(!read(addresses[i],stable)||stable!=selected[i]||
            !LiveEntity(read,base,mask,stable.reference)||!read(stable.component,vtable)||
            vtable!=expectedVtable)return {};
        result.components.push_back(stable.component);
    }
    if(!read(spawner+0x18,after)||after!=range)return {};
    result.valid=true;
    return result;
}
} // namespace qp::runtime
