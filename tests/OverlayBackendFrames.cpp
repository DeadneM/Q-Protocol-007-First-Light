// Exercise the actual selected backend with a CPU-only ImGui context.
#include "../src/first_debug/imgui_impl_dx12_first_debug.cpp"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
static unsigned checks=0;
static void Check(bool value){++checks;if(!value)std::abort();}
int main(){
    Check(!ImGui_ImplDX12_QP_SelectFrame(0));
    ImGui::CreateContext();
    ImGui_ImplDX12_Data data{};data.numFramesInFlight=3;
    ImGui::GetIO().BackendRendererUserData=&data;
    for(UINT index:{0u,1u,2u,0u,2u,1u,0u}){
        Check(ImGui_ImplDX12_QP_SelectFrame(index));
        // The real RenderDrawData advances once before selecting its upload buffer.
        ++data.frameIndex;Check(data.frameIndex % data.numFramesInFlight==index);
    }
    const auto previous=data.frameIndex;
    Check(!ImGui_ImplDX12_QP_SelectFrame(3));Check(data.frameIndex==previous);
    ImGui::GetIO().BackendRendererUserData=nullptr;ImGui::DestroyContext();
    std::printf("Actual ImGui backend frame selection PASS: %u checks, wrap, close/reopen/skip order and invalid-index rejection. No GPU/game.\n",checks);
}
