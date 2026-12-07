/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option) any later version.
 */

#include "DcLoc.h"

#include "Log.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "WorldSession.h"

#include <mutex>
#include <string>
#include <unordered_map>

namespace DcLoc
{
    std::string const& Str(Player* player, uint32 id)
    {
        // Realm default (enUS) when there is no session - console and the
        // test driver; the reader's own locale otherwise.
        std::size_t const realmIdx = 0; // enUS
        std::size_t const idx = player && player->GetSession()
            ? static_cast<std::size_t>(player->GetSession()->GetSessionDbLocaleIndex())
            : realmIdx;

        // Never call the 3-arg ObjectMgr::GetModuleString. On a missing row
        // (SQL not imported, `.reload` mid-edit, an id added to the enum
        // without a seed row) it returns `(std::string*)"error"`: a char
        // literal reinterpreted as a std::string. Dereferencing that (every
        // DcLoc::Fmt does) is undefined behaviour and in practice a
        // worldserver crash. Read the store directly and fall back ourselves.
        if (ModuleString const* ms = sObjectMgr->GetModuleString(kModule, id))
        {
            if (idx < ms->Content.size() && !ms->Content[idx].empty())
                return ms->Content[idx];
            if (realmIdx < ms->Content.size() && !ms->Content[realmIdx].empty())
                return ms->Content[realmIdx];
        }

        // Missing row: log once per id and answer with a visible, format-safe
        // marker (no braces, so Fmt with any arg count yields the marker).
        static std::mutex s_missingMutex;
        static std::unordered_map<uint32, std::string> s_missing;
        std::lock_guard<std::mutex> lock(s_missingMutex);
        auto [it, inserted] = s_missing.try_emplace(id, "[mod-dungeon-clear #" + std::to_string(id) + "]");
        if (inserted)
            LOG_ERROR("module", "mod-dungeon-clear: module_string id {} missing - import "
                      "data/sql/db-world/*.sql and run .reload module_string", id);
        return it->second;
    }
}
