#include "../src/runtime/EquippedWeapon.h"
#include "../src/runtime/WorldPlacement.h"
#include <map>
#include <cstdio>
#include <cstdlib>
#include <limits>
using namespace qp::runtime;
struct Memory {
    std::map<std::uintptr_t,unsigned char> bytes;
    template<class T> void Put(std::uintptr_t at,const T& value){auto p=reinterpret_cast<const unsigned char*>(&value);for(std::size_t i=0;i<sizeof(T);++i)bytes[at+i]=p[i];}
    template<class T> bool operator()(std::uintptr_t at,T& value){auto p=reinterpret_cast<unsigned char*>(&value);for(std::size_t i=0;i<sizeof(T);++i){auto it=bytes.find(at+i);if(it==bytes.end())return false;p[i]=it->second;}return true;}
};
static void Table(Memory& m,std::uintptr_t table,std::uintptr_t page,std::uintptr_t aux){
    m.Put(table,NativeRange{aux,aux+8});m.Put(table+0x18,aux+0x1000);m.Put(table+0x30,aux+0x3000);m.Put(aux,page);
    m.Put(aux+0x1000,aux+0x2000);m.Put<std::uint32_t>(aux+0x1018,1);
    for(std::uintptr_t i=0;i<13;++i)m.Put<std::uint8_t>(aux+0x2000+i,255);
    for(std::uintptr_t i=0;i<100;++i)m.Put<std::uint8_t>(aux+0x3000+i,1);
}
static int checks=0;
static void Check(bool yes){++checks;if(!yes){std::printf("World lab failed check %d\n",checks);std::abort();}}
int main(){
    constexpr std::uintptr_t base=0x140000000,root=0x20000000,inventory=0x21000000,manager=0x22000000,character=0x23000000,item=0x24000000;
    constexpr std::uint32_t actor=0x1010003,player=0x1010002,id=0x1010004;
    Memory m;m.Put(base+0x06453CF8,root);m.Put(root+0x38,inventory);m.Put(character+0x200,actor);m.Put(base+0x06454EC8,manager);
    m.Put<std::uintptr_t>(base+0x05CF8750,0x25000000);m.Put<std::uint32_t>(0x25000014,1);
    Table(m,inventory+0xE0,0x30000000,0x31000000);m.Put<std::uint32_t>(0x3000000c,id);
    Table(m,inventory+0x1A0,0x32000000,0x33000000);m.Put(0x32000030,NativeRange{0x34000000,0x34000004});m.Put(0x34000000,id);
    Table(m,manager+0x90,0x35000000,0x36000000);m.Put(0x35000040,EntityReference{item,0x100000005});m.Put(item+0x4A,id);
    auto equipped=qp::worldlab::EquippedItem(m,base,0xFFFFFFFF,character,actor,player);Check(equipped&&equipped.id==id);
    Check(!qp::worldlab::EquippedItem(m,base,0xFFFFFFFF,character,player,player)); // Wrong ID domain.
    auto bad=m;bad.Put<std::uint32_t>(0x34000000,7);Check(!qp::worldlab::EquippedItem(bad,base,0xFFFFFFFF,character,actor,player));
    bad=m;bad.Put<std::uint32_t>(0x25000014,2);Check(!qp::worldlab::EquippedItem(bad,base,0xFFFFFFFF,character,actor,player));
    bad=m;bad.Put<std::uint32_t>(item+0x4A,7);Check(!qp::worldlab::EquippedItem(bad,base,0xFFFFFFFF,character,actor,player));
    std::array<float,12> matrix{1,0,0,0,1,0,0,0,1,10,20,30};qp::worldlab::WorldPacket packet{};
    Check(qp::worldlab::BuildPlacement(matrix,1.2f,.25f,packet));Check(packet.position[0]==10&&std::abs(packet.position[1]-21.2f)<.001f&&packet.position[2]==30.25f);
    matrix[3]=-1;matrix[4]=0;matrix[0]=0;matrix[1]=1;Check(qp::worldlab::BuildPlacement(matrix,2.f,.5f,packet));Check(packet.position[0]==8&&packet.position[1]==20);
    matrix[4]=1;Check(!qp::worldlab::BuildPlacement(matrix,2.f,.5f,packet));
    matrix={1,0,0,0,1,0,0,0,1,10,20,30};matrix[9]=std::numeric_limits<float>::quiet_NaN();Check(!qp::worldlab::BuildPlacement(matrix,1.f,.25f,packet));
    matrix[9]=10;Check(!qp::worldlab::BuildPlacement(matrix,100.f,.25f,packet));Check(!qp::worldlab::BuildPlacement(matrix,1.f,-1.f,packet));
    std::printf("World lab CPU PASS: %d checks; typed equipped actor domain, ownership/generation, packet layout and bounded transform. No native calls or gameplay.\n",checks);
}
