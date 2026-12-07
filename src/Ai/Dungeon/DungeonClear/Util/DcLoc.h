/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef DC_LOC_H
#define DC_LOC_H

#include "Define.h"
#include "StringFormat.h"

#include <string>
#include <utility>

class Player;

// Module localization over the core's native system: every player-visible
// string the dungeon-clear writes lives in WorldDatabase tables
// `module_string` (module, id, string — the English default) and
// `module_string_locale` (module, id, locale, string — the translations).
// Both load into ObjectMgr's in-memory store at startup (and on `.reload
// module_string`), so lookups are map reads, never SQL.
//
// The module name must match the module directory ("mod-dungeon-clear") and
// the `module` column in both tables.
//
// IDs are stable numeric constants (DcLocString) so translations can never
// dangle: the SQL seed and this enum are the only two places a string exists.
namespace DcLoc
{
    inline constexpr char const* kModule = "mod-dungeon-clear";

    // Resolve the text for `player`'s session locale (or the realm default
    // when player/session is null — console, test driver). Returns the
    // English text when the tables have no row for that locale; if the ID is
    // missing from the DB entirely, ObjectMgr logs and returns an error
    // placeholder, so never ship an id without a seed row.
    std::string const& Str(Player* player, uint32 id);

    // Str + Acore::StringFormat(fmt, args...). Args follow the fmt-style
    // formatting the core's Acore::StringFormat implements.
    template <typename... Args>
    std::string Fmt(Player* player, uint32 id, Args&&... args)
    {
        return Acore::StringFormat(Str(player, id), std::forward<Args>(args)...);
    }
}

#endif
