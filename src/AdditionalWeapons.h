#pragma once
#include <array>
#include <cstdint>
namespace qp {
struct AdditionalWeapon { const char* alias; const char* display; std::uint64_t rid; const char* role; };
// Exact TEMP identities checked against installed resource indexes. Delivery is experimental.
inline constexpr std::array<AdditionalWeapon,5> kAdditionalWeapons{{
    {"M4", "M4", 0x015304861E109A77, "TwoHanded"},
    {"MP5", "MP5", 0x010AAD2C2C623375, "TwoHanded"},
    {"WaltherPPK", "Walther PPK", 0x0182A15783338B5B, "OneHanded"},
    {"GreenwaySniperRifle", "Greenway Sniper Rifle", 0x011626F3D0A25FF4, "TwoHanded"},
    {"ServicePistolSilenced", "Service Pistol Silenced", 0x016A44AC4E5C4F53, "OneHanded"}
}};
}
