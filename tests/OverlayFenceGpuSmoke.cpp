// Real D3D12 software queue held behind a game-like dependency. No game/hardware GPU.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <d3d12.h>
#include <dxgi1_4.h>
#include <wrl/client.h>
#include <cstdio>
#include "../src/runtime/OverlayFence.h"
using Microsoft::WRL::ComPtr;
int main(){
    ComPtr<IDXGIFactory4> factory;ComPtr<IDXGIAdapter> warp;ComPtr<ID3D12Device> device;
    if(FAILED(CreateDXGIFactory1(IID_PPV_ARGS(&factory)))||FAILED(factory->EnumWarpAdapter(IID_PPV_ARGS(&warp)))||
       FAILED(D3D12CreateDevice(warp.Get(),D3D_FEATURE_LEVEL_11_0,IID_PPV_ARGS(&device))))return 1;
    ComPtr<ID3D12CommandQueue> queue;D3D12_COMMAND_QUEUE_DESC desc{};desc.Type=D3D12_COMMAND_LIST_TYPE_DIRECT;
    ComPtr<ID3D12CommandAllocator> allocator;ComPtr<ID3D12GraphicsCommandList> list;
    ComPtr<ID3D12Fence> dependency,done;
    if(FAILED(device->CreateCommandQueue(&desc,IID_PPV_ARGS(&queue)))||
       FAILED(device->CreateCommandAllocator(desc.Type,IID_PPV_ARGS(&allocator)))||
       FAILED(device->CreateCommandList(0,desc.Type,allocator.Get(),nullptr,IID_PPV_ARGS(&list)))||
       FAILED(device->CreateFence(0,D3D12_FENCE_FLAG_NONE,IID_PPV_ARGS(&dependency)))||
       FAILED(device->CreateFence(0,D3D12_FENCE_FLAG_NONE,IID_PPV_ARGS(&done)))||FAILED(list->Close()))return 2;
    if(FAILED(queue->Wait(dependency.Get(),1)))return 3;
    ID3D12CommandList* lists[]={list.Get()};queue->ExecuteCommandLists(1,lists);
    if(FAILED(queue->Signal(done.Get(),9))){dependency->Signal(1);return 4;}
    const auto started=GetTickCount64();
    const auto pending=qp::runtime::PollOverlayFence(9,done->GetCompletedValue());
    const auto skipped=qp::runtime::PollOverlayFence(0,done->GetCompletedValue());
    const auto elapsed=GetTickCount64()-started;
    // Unblock before any failure exit, allowing all submitted GPU resources to retire.
    if(FAILED(dependency->Signal(1)))return 5;
    HANDLE event=CreateEventW(nullptr,FALSE,FALSE,nullptr);if(!event)return 6;
    const HRESULT hr=done->SetEventOnCompletion(9,event);
    const DWORD waited=SUCCEEDED(hr)?WaitForSingleObject(event,10000):WAIT_FAILED;CloseHandle(event);
    if(waited!=WAIT_OBJECT_0)return 7;
    if(pending!=qp::runtime::OverlayFenceState::Pending||skipped!=qp::runtime::OverlayFenceState::Ready||elapsed>100)return 8;
    if(qp::runtime::PollOverlayFence(9,done->GetCompletedValue())!=qp::runtime::OverlayFenceState::Ready)return 9;
    if(FAILED(allocator->Reset())||FAILED(list->Reset(allocator.Get(),nullptr))||FAILED(list->Close()))return 10;
    std::printf("Overlay D3D12 WARP PASS: blocked DIRECT queue defers without wait; alternate free slot stays available while in-flight slot stays protected; completion recovers and allocator resets safely. No game.\n");
}
