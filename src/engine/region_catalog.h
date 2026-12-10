#pragma once

#include <array>
#include <cstdint>

namespace DomEngine {

struct RegionCatalogEntry {
    std::uint8_t id;
    const char* name;
};

inline constexpr std::array<RegionCatalogEntry,33> RegionCatalog{{
    {1,"Temple Woods"},{2,"Bramblemead Valley"},{3,"Whispering Swamp"},{4,"Fractured Plains"},
    {5,"Stormtouched Highlands"},{6,"Bloodblight Swamp"},{7,"Bleakfields Valley"},{8,"Hope's Fall"},
    {9,"Lake of Lost Souls"},{10,"Coalridge Pass"},{11,"Silverthorn Keep"},{12,"Dragons' Run"},
    {13,"Witchwillow Range"},{14,"Emberwood"},{15,"Forgotten Temple"},{16,"The Approach"},
    {17,"The Library"},{18,"The Courtyard"},{19,"The Menagerie"},{20,"The Garrison"},
    {21,"The Nexus"},{22,"The Pastures"},{23,"The Cathedral"},{24,"The Bastion"},
    {25,"The Grand Hall"},{26,"Alcarrid Oasis"},{27,"Dunes of Uzzer"},{28,"Manafem Plains"},
    {29,"The Burning Spire"},{30,"Rasthin's Rest"},{31,"Scorned Wilderness"},
    {32,"Southern Disgleiried"},{33,"Northern Disgleiried"},
}};

} // namespace DomEngine
