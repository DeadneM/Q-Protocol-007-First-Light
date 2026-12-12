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
// Cache is the secondary native entry interface (RTTI complete-object offset A8h),
// not the primary entry pointer used by RID/graph/native grant code.
// Never identify the complete object by assuming it equals reference.pointer.
template<class Reader>
SourceComponents ReadSourceComponents(Reader& read,std::uintptr_t base,std::uint32_t mask,
    std::uintptr_t spawner,std::uintptr_t expectedVtable) {
    SourceComponents result{};
    NativeRange range{},after{};
    if(!mask||!spawner||!read(spawner+0x18,range)||range.end<range.begin||
        (range.end-range.begin)%sizeof(CharacterBinding)||range.end-range.begin>0x10000||
        (!range.begin&&range.end))return result;
    constexpr std::uintptr_t interfaceOffset = 0xA8;
    const auto interfaceVtable = base + 0x02F9A350;
    auto primaryEntry = [&](std::uintptr_t cached) -> std::uintptr_t {
        std::uintptr_t cachedVtable = 0, primaryVtable = 0;
        if (cached < interfaceOffset || !read(cached, cachedVtable) ||
            cachedVtable != interfaceVtable ||
            !read(cached-interfaceOffset, primaryVtable) || primaryVtable != expectedVtable) return 0;
        return cached-interfaceOffset;
    };
    std::vector<CharacterBinding> selected;
    std::vector<std::uintptr_t> addresses;
    for(auto at=range.begin;at<range.end;at+=sizeof(CharacterBinding)) {
        CharacterBinding binding{};
        if(!read(at,binding))return {};
        if(!binding.component||!LiveEntity(read,base,mask,binding.reference))continue;
        if(!primaryEntry(binding.component))continue;
        selected.push_back(binding);addresses.push_back(at);
    }
    for(std::size_t i=0;i<selected.size();++i) {
        CharacterBinding stable{};
        if(!read(addresses[i],stable)||stable!=selected[i]||
            !LiveEntity(read,base,mask,stable.reference))return {};
        const auto primary = primaryEntry(stable.component);
        if(!primary)return {};
        result.components.push_back(primary);
    }
    if(!read(spawner+0x18,after)||after!=range)return {};
    result.valid=true;
    return result;
}
} // namespace qp::runtime
