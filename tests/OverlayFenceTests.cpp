#include "../src/runtime/OverlayFence.h"
#include <cstdio>
#include <cstdlib>
using namespace qp::runtime;
static unsigned checks=0;
static void Check(bool yes){++checks;if(!yes)std::abort();}
int main(){
    using S=OverlayFenceState;
    Check(PollOverlayFence(0,0)==S::Ready);
    Check(PollOverlayFence(9,8)==S::Pending);
    Check(PollOverlayFence(9,9)==S::Ready);
    Check(PollOverlayFence(0,8)==S::Ready); // A free alternate slot can render while previous submission is pending.
    Check(PollOverlayFence(3,8)==S::Ready);
    Check(PollOverlayFence(9,8)==S::Pending); // Same slot cannot reset early.
    Check(PollOverlayFence(0,~std::uint64_t{0})==S::DeviceLost);
    Check(PollOverlayFence(9,~std::uint64_t{0})==S::DeviceLost);
    std::uint64_t slots[2]={9,0},last=9,completed=8;unsigned submitted=0;
    for(unsigned n=0;n<12;++n){
        const auto index=(n+1)%2;
        Check(PollOverlayFence(slots[index],completed)==S::Ready);
        slots[index]=++last;++submitted;++completed;
    }
    Check(submitted==12); // Beta.6's global last-submission gate skipped these alternate frames.
    Check(PollOverlayFence(slots[0],8)==S::Pending);
    Check(PollOverlayFence(slots[0],last)==S::Ready);
    std::printf("Overlay per-slot CPU PASS: %u checks, 12 consecutive pipelined frames, busy-slot protection and device-loss classification. No GPU.\n",checks);
}
