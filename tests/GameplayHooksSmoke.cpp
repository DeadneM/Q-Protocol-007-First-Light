#include <cstdint>
#include <cstdio>
#include <cstdlib>
extern "C" {
volatile std::uint32_t g_qpLtkObservedPacked=0,g_tickSmokeCount=0;
std::uintptr_t g_qpLtkObserveTrueTarget=0,g_qpLtkObserveFalseTarget=0;
std::uint64_t g_ltkAndSmoke=0,g_ltkRaxSmoke=0;
std::uint64_t InvokeGameplayHookSmoke(std::uint64_t);
double InvokeGameplayDoubleSmoke(double);
unsigned InvokeLtkHookSmoke(unsigned,const std::uint64_t*,unsigned,std::uint64_t);
}
static unsigned count=0;
static void Check(bool yes){++count;if(!yes){std::printf("Gameplay hook CPU check %u failed\n",count);std::abort();}}
int main(){
 Check(InvokeGameplayHookSmoke(0x123456789ABCDEF0ull)==0x123456789ABCDEF0ull);
 Check(g_tickSmokeCount==1);
 Check(InvokeGameplayDoubleSmoke(12345.625)==12345.625);
 Check(g_tickSmokeCount==2);
 const std::uint64_t table[]={0xAA55,0x123456789,0xFFFFFFFFFFFFFFFFull};
 for(unsigned state=0;state<2;++state)for(unsigned index=0;index<3;++index){
  const std::uint64_t mask=0xAAull;
  Check(InvokeLtkHookSmoke(state,table,index,mask)==state);
  Check(g_qpLtkObservedPacked==state+1);
  Check(g_ltkAndSmoke==(table[index]&mask));
  Check(g_ltkRaxSmoke==mask);
 }
 std::printf("Gameplay/LTK actual x64 CPU PASS: %u checks, 1.4 stack epilogue, RAX/XMM0 return channels, R9B native decision and replayed AND. No game.\n",count);
}
