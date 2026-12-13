#pragma once
#include <array>
#include <cstdint>
namespace qp {
struct ExperimentalWeaponCandidate { std::uint64_t rid; const char* alias; const char* label; };
// Exact TEMP resource identities; not promoted into loadout roles or AUTO.
inline constexpr std::array<ExperimentalWeaponCandidate,18> kExperimentalWeaponCandidates{{
    {0x011CA48F0B5553C0, "Experimental_ar_military_flashlight", "AR military flashlight"},
    {0x014366C6064DA8C2, "Experimental_lightpistol_9mm_biometric", "lightpistol 9mm biometric"},
    {0x015304861E109A77, "Experimental_m4", "M4"},
    {0x01F5466F8377B1B3, "Experimental_shotgun_compact_a_exodamien", "shotgun compact a ExoDamien"},
    {0x01CF263F117AB2FD, "Experimental_ar_military_a_airstrip", "AR military a airstrip"},
    {0x01735F33DDB3FBD8, "Experimental_shotgun_pumpaction_a_redroom", "shotgun pumpaction a redroom"},
    {0x016A44AC4E5C4F53, "Experimental_servicepistol_silenced", "servicepistol silenced"},
    {0x010AAD2C2C623375, "Experimental_mp5", "MP5"},
    {0x0182A15783338B5B, "Experimental_waltherppk", "Walther PPK"},
    {0x01A17ECF31290483, "Experimental_smg_fastfire_flashlight", "SMG fastfire flashlight"},
    {0x011626F3D0A25FF4, "Experimental_sniperrifle_greenway_a", "sniperrifle greenway a"},
    {0x01DF27FB36B341E1, "Experimental_ar_military_a_bossfight", "AR military a bossfight"},
    {0x016F9CFC376AFFED, "Experimental_smg_fastfire_weaponlocked", "SMG fastfire weaponlocked"},
    {0x01B13F8B4A47C4F7, "Experimental_smg_fastfire_wl_flashlight", "SMG fastfire wl flashlight"},
    {0x01FDF05E4375462A, "Experimental_waltherppk_flashlight_attachment_assasinbossfight", "Walther PPK flashlight attachment assasinbossfight"},
    {0x01EEAE3EFDBB8A21, "Experimental_shotgun_semiauto_flashlight", "shotgun semiauto flashlight"},
    {0x01E02DD1C82DCBEA, "Experimental_lightpistol_9mm_flashlight", "lightpistol 9mm flashlight"},
    {0x01A03E16B1EDB522, "Experimental_handcannon_assassin_nolaser", "handcannon assassin nolaser"},
}};
inline bool IsExperimentalWeaponCandidate(std::uint64_t rid) {
    for(const auto& item:kExperimentalWeaponCandidates)if(item.rid==rid)return true;
    return false;
}
}
