#pragma once
#include "NativeInventory.h"
namespace qp::worldlab {
template<class Reader>
runtime::NativeItem RegisteredItem(Reader& read,std::uintptr_t base,std::uint32_t id,std::uint32_t mask){
    std::uintptr_t manager=0,afterManager=0;runtime::EntityReference ref{},after{};std::uint32_t actual=0;
    if(!id||id==0xFFFFFFFF||!read(base+0x06454EC8,manager)||!manager)return {};
    const auto slot=runtime::NativeHandleSlot(read,manager+0x90,id,16);
    if(!slot||!read(slot,ref)||!runtime::LiveEntity(read,base,mask,ref)||!read(ref.pointer+0x4A,actual)||actual!=id||
       !read(slot,after)||after!=ref||!read(base+0x06454EC8,afterManager)||afterManager!=manager||
       runtime::NativeHandleSlot(read,manager+0x90,id,16)!=slot)return {};
    return {ref,ref.pointer,id};
}
// Native GetFirearmFromHumanoid selected branch: character+200 -> inventory+E0.
// This key is NOT the runtime player ID used by the inventory-membership table.
template<class Reader>
runtime::NativeItem EquippedItem(Reader& read,std::uintptr_t base,std::uint32_t mask,std::uintptr_t character,
    std::uint32_t actor,std::uint32_t runtimePlayer){
    std::uintptr_t root=0,inventory=0,finalRoot=0,finalInventory=0;std::uint32_t id=0,again=0,characterActor=0;
    if(!character||!actor||!runtimePlayer||!read(character+0x200,characterActor)||characterActor!=actor||
       !read(base+0x06453CF8,root)||!root||!read(root+0x38,inventory)||!inventory)return {};
    const auto slot=runtime::NativeHandleSlot(read,inventory+0xE0,actor,4);
    if(!slot||!read(slot,id))return {};
    auto item=RegisteredItem(read,base,id,mask);
    if(!item||runtime::ReadAttachment(read,base,mask,runtimePlayer,item)!=runtime::Attachment::Present||
       !read(slot,again)||again!=id||runtime::NativeHandleSlot(read,inventory+0xE0,actor,4)!=slot||
       !read(base+0x06453CF8,finalRoot)||finalRoot!=root||!read(root+0x38,finalInventory)||finalInventory!=inventory||
       !read(character+0x200,characterActor)||characterActor!=actor)return {};
    return item;
}
}
