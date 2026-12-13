#include "../src/runtime/OverlayFence.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
using namespace qp::runtime;
static unsigned checks=0;
static void Check(bool yes){++checks;if(!yes)std::abort();}
int main(){
    using S=OverlayFenceState;
    Check(PollOverlayFence(0,0,0)==S::Ready);
    Check(PollOverlayFence(9,9,8)==S::Pending); // Actual beta.5 failure, not device loss.
    Check(PollOverlayFence(9,9,9)==S::Ready);
    Check(PollOverlayFence(0,9,8)==S::Pending); // Different/unused backbuffer; upload ring still busy.
    Check(PollOverlayFence(3,9,8)==S::Pending);
    Check(PollOverlayFence(9,3,8)==S::Pending); // Protect frame even with inconsistent lower last submission.
    Check(PollOverlayFence(0,0,~std::uint64_t{0})==S::DeviceLost);
    Check(PollOverlayFence(9,9,~std::uint64_t{0})==S::DeviceLost);
    unsigned resets=0,submissions=0,presents=0;
    std::uint64_t frame=9,last=9;
    for(auto completed:{std::uint64_t{8},std::uint64_t{8},std::uint64_t{8},std::uint64_t{9}}){
        if(PollOverlayFence(frame,last,completed)==S::Ready){++resets;++submissions;frame=++last;}
        ++presents; // Pending returns to original Present, preserving game queue progress.
    }
    Check(presents==4&&resets==1&&submissions==1&&last==10);
    Check(PollOverlayFence(frame,last,9)==S::Pending);
    Check(PollOverlayFence(frame,last,10)==S::Ready);
    std::printf("Overlay fence CPU PASS: %u checks, pending frames skipped, upload ring protected, recovery and device-loss distinct. No GPU.\n",checks);
}
