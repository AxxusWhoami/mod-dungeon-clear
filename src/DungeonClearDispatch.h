/*
 * mod-dungeon-clear — DungeonClearDispatch.h
 *
 * Shared helper that dispatches DungeonClear subcommands to a player's tank
 * bot(s). Used by both the `.dc` chat command (DungeonClearCommand.cpp) and
 * the addon-message hook (DungeonClearAddonHook.cpp).
 */

#ifndef _DUNGEON_CLEAR_DISPATCH_H
#define _DUNGEON_CLEAR_DISPATCH_H

#include <string>
#include "Event.h"
#include "Group.h"
#include "Player.h"
#include "Playerbots.h"
#include "PlayerbotAI.h"
#include "Ai/Dungeon/DungeonClear/Util/DungeonClearUtil.h"

namespace DungeonClearDispatch
{
    // Fix-S04: the run's tank for command dispatch. While the elected leader
    // tank is DEAD mid-run, FindLeaderTank is null (it only elects living
    // tanks) and a plain caller returned 0 — the addon panel showed "no tank
    // bot" for every command during exactly the wipe/rez window it matters
    // most. Fall back to the run's owner (alive or dead): DC state lives on
    // the leader's flags, and the leader election keeps the owner stable
    // across a death, so a `pause` or `skip` typed while the tank is being
    // rezzed still lands on the run.
    inline Player* ResolveRunTank(Player* issuer)
    {
        if (!issuer)
            return nullptr;
        if (Player* leader = DcLeaderSignal::FindLeaderTank(issuer))
            return leader;
        return DcLeaderSignal::FindRunOwner(issuer);
    }

    // Dispatch "dc <sub>" to the issuer's group's elected leader tank — the
    // single bot that owns the run for the whole party or raid (see
    // DcLeaderSignal::FindLeaderTank). All DC state lives on the leader, so
    // every subcommand (on/off/skip/pause/status/bosses/go) goes there alone;
    // followers react to the leader's flags on their own. Returns the number of
    // bots that handled it (0 or 1); 0 means "no tank bot found in the group".
    inline uint32 DispatchToTankBots(Player* issuer, std::string const& action, std::string const& param = "")
    {
        if (!issuer)
            return 0;

        Player* leader = ResolveRunTank(issuer);
        if (!leader)
            return 0;

        PlayerbotAI* botAI = GET_PLAYERBOT_AI(leader);
        if (!botAI)
            return 0;

        botAI->DoSpecificAction(action, Event("dc", param, issuer), true);
        return 1;
    }
}

#endif
