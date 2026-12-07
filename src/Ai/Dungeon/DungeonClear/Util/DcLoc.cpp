/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "DcLoc.h"

#include "LocaleEnUS.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "WorldSession.h"

namespace DcLoc
{
    std::string const& Str(Player* player, uint32 id)
    {
        // Session locale of whoever READS the message; null player (console,
        // the test driver's fake session) falls back to the realm's DBC locale.
        LocaleConstant const locale =
            player && player->GetSession()
                ? player->GetSession()->GetSessionDbLocaleIndex()
                : LocaleConstant(sObjectMgr->GetDBCLocaleIndex());

        if (std::string const* str = sObjectMgr->GetModuleString(kModule, id, locale))
            return *str;

        // Unreachable in practice: ObjectMgr::GetModuleString returns a
        // placeholder (and logs) when the row is missing. A static empty keeps
        // the reference valid so a format call can never crash a live session.
        static std::string const kEmpty;
        return kEmpty;
    }
}
