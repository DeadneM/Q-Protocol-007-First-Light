#pragma once
#include <windows.h>
#include <Xinput.h>
#include <atomic>
#include <mutex>
#include <string>
#include <cstring>
#include "runtime/ControllerBindings.h"

namespace qp::experimental {
inline std::mutex settingsMutex;
inline std::array<Binding,ActionCount> bindings{};
inline std::wstring ini;
inline bool enabled=false;
inline unsigned revision=0;
inline int controller=0;
inline bool automatic=true;
inline std::atomic<int> detected{-1};
inline int captureAction=-1;
inline ControllerCapture capture;
inline ULONGLONG captureDeadline=0;
inline std::atomic<unsigned> pending{0};
inline std::atomic<bool> connected{false};
inline std::atomic<int> result{0};
inline const char* names[]={"Ground weapon","Drop equipped weapon","Manual ammo","Manual loadout","Q-Pistol swap","Toggle menu","License To Kill","Weapon 1","Weapon 2","Weapon 3","Weapon 4","Weapon 5","Weapon 6","Weapon 7","Weapon 8"};
inline const wchar_t* sections[]={L"ControllerGround",L"ControllerDrop",L"ControllerAmmo",L"ControllerLoadout",L"ControllerSwap",L"ControllerMenu",L"ControllerLicense",L"ControllerWeapon1",L"ControllerWeapon2",L"ControllerWeapon3",L"ControllerWeapon4",L"ControllerWeapon5",L"ControllerWeapon6",L"ControllerWeapon7",L"ControllerWeapon8"};
inline const char* buttonNames[]={"Unassigned","A / Cross","B / Circle","X / Square","Y / Triangle","LB / L1","RB / R1","Back / Share","Start / Options","Left stick","Right stick","D-pad up","D-pad down","D-pad left","D-pad right","LT / L2","RT / R2"};
inline constexpr std::uint32_t buttonMasks[]={0,0x1000,0x2000,0x4000,0x8000,0x100,0x200,0x20,0x10,0x40,0x80,1,2,4,8,0x10000,0x20000};
inline void Load(const std::wstring& path){
    std::lock_guard<std::mutex> lock(settingsMutex);ini=path;
    enabled=GetPrivateProfileIntW(L"ExperimentalController",L"Enabled",0,path.c_str())!=0;
    controller=static_cast<int>(GetPrivateProfileIntW(L"ExperimentalController",L"Index",0,path.c_str()));
    if(controller<0 || controller>3)controller=0;
    // Keep an explicitly selected legacy slot; new configurations detect it.
    wchar_t oldIndex[16]{};
    GetPrivateProfileStringW(L"ExperimentalController",L"Index",L"",oldIndex,16,path.c_str());
    automatic=GetPrivateProfileIntW(L"ExperimentalController",L"AutoDetect",oldIndex[0]?0:1,path.c_str())!=0;
    captureAction=-1;
    for(unsigned i=0;i<ActionCount;++i){
        bindings[i].button=GetPrivateProfileIntW(sections[i],L"Button",0,path.c_str());
        bindings[i].modifier=GetPrivateProfileIntW(sections[i],L"Modifier",0,path.c_str());
        bindings[i].chord=GetPrivateProfileIntW(sections[i],L"Chord",0,path.c_str())!=0;
    }
    ++revision;pending.store(0);
}
inline bool Save(){ // Called with settingsMutex held. Existing sections are untouched.
    auto put=[&](const wchar_t* section,const wchar_t* key,unsigned value){
        const auto text=std::to_wstring(value);
        return WritePrivateProfileStringW(section,key,text.c_str(),ini.c_str())!=0;
    };
    bool ok=put(L"ExperimentalController",L"Enabled",enabled?1u:0u);
    ok=put(L"ExperimentalController",L"Index",static_cast<unsigned>(controller))&&ok;
    ok=put(L"ExperimentalController",L"AutoDetect",automatic?1u:0u)&&ok;
    for(unsigned i=0;i<ActionCount;++i){
        ok=put(sections[i],L"Button",bindings[i].button)&&ok;
        ok=put(sections[i],L"Modifier",bindings[i].modifier)&&ok;
        ok=put(sections[i],L"Chord",bindings[i].chord?1u:0u)&&ok;
    }
    return ok;
}
inline bool Take(Action action){
    const unsigned bit=1u<<action;
    return (pending.fetch_and(~bit)&bit)!=0;
}
inline void Poll(bool ready,bool visible){
    using GetState=DWORD(WINAPI*)(DWORD,XINPUT_STATE*);
    static GetState get=[](){
        HMODULE module=LoadLibraryExW(L"xinput1_4.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        if(!module)module=LoadLibraryExW(L"xinput9_1_0.dll",nullptr,LOAD_LIBRARY_SEARCH_SYSTEM32);
        GetState result=nullptr;
        if(module){const auto address=GetProcAddress(module,"XInputGetState");static_assert(sizeof(result)==sizeof(address));memcpy(&result,&address,sizeof(result));}
        return result;
    }();
    static ControllerEdges edges;
    static unsigned seen=~0u;
    static int previousIndex=-1;
    std::array<Binding,ActionCount> copy{};bool active=false;int index=0;bool autoSelect=false;
    {std::unique_lock<std::mutex> lock(settingsMutex,std::try_to_lock);
     if(!lock){edges.armed=false;return;}
     copy=bindings;active=enabled;index=controller;autoSelect=automatic;
     if(seen!=revision){seen=revision;edges.armed=false;pending.store(0);}}
    XINPUT_STATE state{};bool online=false;
    if(get && autoSelect){
        if(previousIndex>=0 && get(static_cast<DWORD>(previousIndex),&state)==ERROR_SUCCESS){index=previousIndex;online=true;}
        else for(int slot=0;slot<4;++slot)if(get(static_cast<DWORD>(slot),&state)==ERROR_SUCCESS){index=slot;online=true;break;}
    }else if(get)online=get(static_cast<DWORD>(index),&state)==ERROR_SUCCESS;
    const int selected=online?index:-1;
    const bool deviceChanged=selected!=previousIndex;
    if(deviceChanged){edges.armed=false;pending.store(0);}
    previousIndex=selected;detected.store(selected);
    connected.store(online);
    std::uint32_t buttons=state.Gamepad.wButtons;
    if(state.Gamepad.bLeftTrigger>128)buttons|=0x10000;
    if(state.Gamepad.bRightTrigger>128)buttons|=0x20000;
    {std::unique_lock<std::mutex> lock(settingsMutex,std::try_to_lock);
     if(!lock){edges.armed=false;return;}
     if(captureAction>=0){
         edges.armed=false;pending.store(0);
         if(deviceChanged)capture={};
         if(!visible || GetTickCount64()>=captureDeadline){captureAction=-1;result.store(7);}
         else if(!online)capture={};
         else {
             Binding value;
             if(capture.Step(buttons,value)){
                 bindings[static_cast<unsigned>(captureAction)]=value;
                 enabled=true;captureAction=-1;++revision;
                 result.store(Save()?6:5);
             }
         }
         return;
     }}
    const unsigned actions=edges.Step(buttons,online,active,ready&&!visible,copy);
    if(!ready)pending.fetch_and(1u<<Menu);
    pending.fetch_or(actions);
}
}
