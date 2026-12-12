#include "../src/runtime/NativeSourceBindings.h"
#include <map>
#include <cstdio>
#include <cstdlib>
using namespace qp::runtime;
struct Memory {
    std::map<std::uintptr_t,unsigned char> bytes;
    std::map<std::uintptr_t,unsigned> reads;
    std::uintptr_t mutate=0;
    template<class T> void Put(std::uintptr_t at,const T& value){
        auto p=reinterpret_cast<const unsigned char*>(&value);
        for(std::size_t i=0;i<sizeof(T);++i)bytes[at+i]=p[i];
    }
    template<class T> bool operator()(std::uintptr_t at,T& value){
        if(++reads[at]==2&&at==mutate)Put<std::uint64_t>(at,0xDEAD);
        auto p=reinterpret_cast<unsigned char*>(&value);
        for(std::size_t i=0;i<sizeof(T);++i){auto it=bytes.find(at+i);if(it==bytes.end())return false;p[i]=it->second;}
        return true;
    }
};
constexpr std::uintptr_t base=0x140000000,spawner=0x20000000,begin=0x21000000;
constexpr std::uintptr_t component=0x22000000,entity=0x23000000,generationTable=0x24000000;
constexpr std::uintptr_t vt=base+0x02F9A180;
static Memory Good(){
    Memory m;m.Put(spawner+0x18,NativeRange{begin,begin+24});
    m.Put(begin,CharacterBinding{{entity,0x100000005},component+0xA8});
    m.Put(base+0x05E1B2C8,generationTable);m.Put<std::uint32_t>(generationTable+5*4,1);
    m.Put(component,vt);m.Put(component+0xA8,base+0x02F9A350);return m;
}
static unsigned checks=0;
static void Check(bool yes){++checks;if(!yes){std::printf("Source binding check %u failed\n",checks);std::abort();}}
static SourceComponents Read(Memory& m,std::uint32_t mask=0xFFFFFFFF){return ReadSourceComponents(m,base,mask,spawner,vt);}
int main(){
    auto m=Good();auto r=Read(m);
    Check(r.valid&&r.components.size()==1&&r.components[0]==component);
    Check(r.components[0]!=entity); // Cached typed component is a different address/domain.
    // The one-source 24-byte fixture above was rejected by the historical 16-byte gate.
    m=Good();m.Put(spawner+0x18,NativeRange{begin,begin+48});
    m.Put(begin+24,CharacterBinding{{entity+0x100,0x100000006},component+0x100+0xA8});
    m.Put<std::uint32_t>(generationTable+6*4,1);m.Put(component+0x100,vt);m.Put(component+0x100+0xA8,base+0x02F9A350);r=Read(m);
    Check(r.valid&&r.components.size()==2&&r.components[1]==component+0x100);
    m=Good();m.Put<std::uintptr_t>(component,vt+8);r=Read(m);Check(r.valid&&r.components.empty());
    m=Good();m.Put<std::uint32_t>(generationTable+5*4,2);r=Read(m);Check(r.valid&&r.components.empty());
    m=Good();m.Put(begin,CharacterBinding{{entity,0x100000005},0});m.Put(entity,vt);r=Read(m);
    Check(r.valid&&r.components.empty()); // No fallback from missing cache to raw entity pointer.
    m=Good();m.Put(spawner+0x18,NativeRange{begin,begin+16});Check(!Read(m).valid);
    m=Good();m.mutate=spawner+0x18;Check(!Read(m).valid);
    m=Good();m.mutate=begin;Check(!Read(m).valid);
    m=Good();m.mutate=component;Check(!Read(m).valid);
    m=Good();m.mutate=generationTable+5*4;Check(!Read(m).valid);
    m=Good();Check(!Read(m,0).valid);
    m=Good();m.Put(spawner+0x18,NativeRange{begin,begin+24*3000});Check(!Read(m).valid);
    m=Good();m.bytes.erase(begin+20);Check(!Read(m).valid);
    m=Good();m.Put(spawner+0x18,NativeRange{});r=Read(m);Check(r.valid&&r.components.empty());
    m=Good();m.Put(component+0xA8,base+0x02F9B160);r=Read(m);Check(r.valid&&r.components.empty()); // Humanoid interface is not a weapon.
    m=Good();m.Put(begin,CharacterBinding{{entity,0x100000005},component});r=Read(m);Check(r.valid&&r.components.empty()); // Primary is not the cached interface.
    m=Good();m.mutate=component+0xA8;Check(!Read(m).valid);
    m=Good();m.Put(begin,CharacterBinding{{entity,0x100000005},0x80});r=Read(m);Check(r.valid&&r.components.empty());
    std::printf("1.4 source binding CPU PASS: %u checks, 24-byte vector, cached component identity, generation and coherent reread. No game.\n",checks);
}
