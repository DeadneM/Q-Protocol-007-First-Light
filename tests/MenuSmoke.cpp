// Exercise the actual ImGui presentation on CPU. No window, game, GPU or network.
#include "../src/OverlayA19.cpp"
#include "imgui_internal.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include <cmath>
namespace qp { void Log(const char*, ...) {} }

int main() {
    if(qp::updates::Beta() || !qp::updates::CheckAtStart()) return 7;
    namespace fs=std::filesystem;
    fs::path dir=fs::temp_directory_path()/(L"QProtocol-MenuSmoke-"+std::to_wstring(GetCurrentProcessId()));
    fs::create_directories(dir);
    const fs::path ini=dir/L"QProtocol.ini";
    if(!qp::updates::EnsureDefaultIni(ini.wstring())) return 1;
    { std::ofstream out(ini,std::ios::app|std::ios::binary); out << "\n; personal settings retained\n"; }
    auto read=[&](){std::ifstream f(ini,std::ios::binary);return std::string(std::istreambuf_iterator<char>(f),{});};
    const auto personal=read();
    if(!qp::updates::EnsureDefaultIni(ini.wstring()) || read()!=personal) return 2;
    for(const ImVec2 display : {ImVec2(640,480),ImVec2(900,720),ImVec2(1280,900)}) {
        ImGui::CreateContext();
        auto& io=ImGui::GetIO();io.IniFilename=nullptr;io.LogFilename=nullptr;
        io.DisplaySize=display;io.DeltaTime=1.0f/60;
        unsigned char* pixels=nullptr;int w=0,h=0;io.Fonts->GetTexDataAsRGBA32(&pixels,&w,&h);
        qp::g_iniPath=ini.wstring();qp::g_uiLoaded=false;qp::ApplyStyle();
        for(int frame=0;frame<3;++frame) {
            ImGui::NewFrame();qp::DrawOverlayWindow();ImGui::Render();
            auto* window=ImGui::FindWindowByName("Q Protocol");
            if(!window || window->Size.x>display.x || window->Size.y>display.y) return 3;
            auto* data=ImGui::GetDrawData();
            if(!data || !data->Valid || (frame==2 && data->TotalVtxCount==0)) return 4;
            for(int n=0;n<data->CmdListsCount;++n) for(const auto& v:data->CmdLists[n]->VtxBuffer)
                if(!std::isfinite(v.pos.x)||!std::isfinite(v.pos.y)) return 5;
        }
        // Also construct the real Updates tab without starting its worker.
        ImGui::NewFrame();ImGui::Begin("Updates test");qp::DrawUpdatesTab();ImGui::End();ImGui::Render();
        ImGui::NewFrame();ImGui::Begin("Experimental test");qp::DrawExperimentalTab();ImGui::End();ImGui::Render();
        ImGui::DestroyContext();
    }
    if(read()!=personal) return 6;
    // Exercise catalog expansion against an OLD personal INI, not just a fresh package.
    qp::LoadWeaponCatalog();
    for(const auto& addition:qp::kAdditionalWeapons){
        const auto* weapon=qp::FindWeapon(addition.alias);
        if(!weapon || weapon->rid!=addition.rid || weapon->status!="Experimental" || weapon->role!=addition.role)return 12;
        qp::g_showExperimentalLoadout=false;if(qp::LoadoutWeaponVisible(*weapon))return 13;
        qp::g_showExperimentalLoadout=true;if(!qp::LoadoutWeaponVisible(*weapon))return 14;
    }
    if(read()!=personal)return 15; // Loading the expanded list cannot migrate personal settings.
    const auto oldProfile=qp::ReadIniW(L"AutoLoadout",L"TwoHanded",L"");
    const auto oldPistol=qp::ReadIniW(L"WeaponCatalog",L"QPistolSilenced",L"");
    qp::SaveAdditionalWeaponCatalog();
    if(qp::ReadIniW(L"WeaponCatalog",L"M4",L"")!=L"015304861E109A77" ||
       qp::ReadIniW(L"AutoLoadout",L"TwoHanded",L"")!=oldProfile ||
       qp::ReadIniW(L"WeaponCatalog",L"QPistolSilenced",L"")!=oldPistol)return 16;
    qp::WriteIniW(L"WeaponCatalog",L"M4",L"016886A4B599391C");
    qp::WriteIniW(L"WeaponRole",L"M4",L"OneHanded");
    qp::WriteIniW(L"WeaponValidation",L"M4",L"Not Working");
    qp::LoadWeaponCatalog();qp::SaveAdditionalWeaponCatalog();
    const auto* custom=qp::FindWeapon("M4");
    if(!custom || custom->rid!=0x016886A4B599391C || custom->role!="OneHanded" || custom->status!="Not Working")return 17;
    if(qp::ReadIniW(L"WeaponCatalog",L"M4",L"")!=L"016886A4B599391C")return 18;
    WritePrivateProfileStringW(L"WeaponCatalog",L"MP5",nullptr,ini.wstring().c_str());
    qp::WriteIniW(L"WeaponCatalog",L"MyMP5",L"010AAD2C2C623375");
    qp::LoadWeaponCatalog();qp::SaveAdditionalWeaponCatalog();
    if(qp::FindWeapon("MP5") || !qp::FindWeapon("MyMP5"))return 19;
    qp::experimental::Load(ini.wstring());
    if(qp::experimental::enabled) return 8;
    {std::lock_guard<std::mutex> lock(qp::experimental::settingsMutex);
     qp::experimental::enabled=true;
     qp::experimental::bindings[qp::experimental::Loadout]={0x1000,0x100,true};
     if(!qp::experimental::Save()) return 9;}
    qp::experimental::Load(ini.wstring());
    const auto binding=qp::experimental::bindings[qp::experimental::Loadout];
    if(!qp::experimental::enabled || binding.button!=0x1000 || binding.modifier!=0x100 || !binding.chord) return 10;
    if(read().find("personal settings retained")==std::string::npos) return 11;
    fs::remove_all(dir);
    printf("Menu/bootstrap smoke PASS: 3 viewport sizes, real Updates/Experimental tabs, default INI creation, byte-preserving reuse, additive firearm catalog with personal overrides and controller settings roundtrip. No game or network.\n");
    return 0;
}
