/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef DC_LOC_STRINGS_H
#define DC_LOC_STRINGS_H

#include "Define.h"

// Every player-visible dungeon-clear string, keyed by a stable id. The English
// text for each id lives in data/sql/db-world/module_string.sql and
// its translations in module_string_locale.sql — never inline in the code.
// Adding a message: new id here, new row there, done.
namespace DcLocString
{
    enum Id : uint32
    {
        // ==== Generic / commands ====
        ModuleDisabled = 1,
        MustBeInGame = 2,
        NoTankBot = 3,
        NotLeaderOfClear = 4,
        NoPlayerNamedOnline = 5,        // %s name
        InvalidParameterChars = 6,

        // ==== .dc config / settings ====
        ConfigHeader = 10,
        ConfLineOverride = 11,          // key, eff, conf
        ConfLineHeroic = 12,            // key, eff, normal
        ConfLinePlain = 13,             // key, value
        UnknownSetting = 14,            // key
        SettingNotPlayerFacing = 15,    // key
        SetRequiresKeyValue = 16,
        InvalidValueFor = 17,           // key
        ValueClamped = 18,              // key, clamped, min, max
        OnlyLeaderCanChangeSettings = 19,

        // ==== Spectator (whyNot / refuse) ====
        NoPlayer = 30,
        YouAreDead = 31,
        SpectateDisabled = 32,
        AlreadySpectating = 33,
        FreeFlyOnlyInsideDungeon = 34,
        FailedToSummonCamera = 35,
        PossessionFailed = 36,
        NoBotHereToFollow = 37,
        TargetNotFollowable = 38,
        BotNotAvailable = 39,
        NoOtherBotHere = 40,
        NoBotsHereToWatch = 41,
        CannotSpectateVehicle = 42,
        CannotSpectateFlightPath = 43,
        CannotSpectateControl = 44,
        CannotSpectateViewpoint = 45,
        CameraEndedMidSwitch = 46,
        AlreadyWatching = 47,           // %s bot name
        NowWatching = 48,               // %s bot name
        CameraOnSeat = 49,              // %s bot name
        CameraOn = 50,
        FollowingBot = 51,              // %s bot name
        InvalidBotName = 52,
        NoWatchableBotMatching = 53,    // %s name
        NoWatchableBotMatchingHere = 54,// %s name
        SpectateUsage = 55,
        RosterHeader = 56,
        RosterLeaderTank = 57,
        RosterTank = 58,
        RosterLevelLine = 59,           // level, hp%
        NoCameraRunning = 60,
        ReturnedBeforeWatching = 61,
        TankNotInWorld = 62,
        WatchingBot = 63,               // %s name
        GmModeEnabled = 64,
        TeleportRefused = 65,
        CameraOff = 66,
        CameraHandedOff = 67,           // %s next watcher name

        // ==== dc on / off / run flow ====
        NotAuthorizedEnable = 80,
        NotAuthorizedDisable = 81,
        NotAuthorizedSkip = 82,
        NotAuthorizedWing = 83,
        NotAuthorizedGo = 84,
        NotAuthorizedPause = 85,
        NotAuthorizedPull = 86,
        NotInDungeon = 87,
        NoBossesForMap = 88,
        MemberDeadRezAndRetry = 89,     // %s name
        DungeonClearEnabled = 90,       // %s wing note, %s target
        HeadingToNextBoss = 91,         // %s target
        DungeonClearDisabled = 92,
        DungeonClearMoved = 93,         // %s tank name
        NotEnabled = 94,
        NoCurrentBossToSkip = 95,
        SkippedEvent = 96,              // %s event name
        SkippedBossHeadingTo = 97,      // %s old, %s next
        SkippedBossNoBossesLeft = 98,   // %s old
        WingNotPartOfDungeon = 99,      // %s param, %s tokens
        DungeonHasNoWing = 100,
        WingStatus = 101,               // %s wing, %s tokens
        SwitchingRunToWing = 102,       // %s wing
        CouldNotSwitchWing = 103,       // %s wing
        BossStatusLine = 104,           // %s order+name, %s status  (built)
        ObjectiveStatusLine = 105,      // built in code, see below
        TargetingBoss = 106,            // %s boss
        BossAlreadyDone = 107,          // %s boss
        BossAlreadyDead = 108,          // %s boss
        BossIsDead = 109,               // %s boss
        ObjectiveAlreadyDone = 110,     // %s objective
        EventOnTheWay = 111,            // %s event
        CouldNotFindBossMatching = 112, // %s param
        DungeonClearPaused = 113,
        ResumedHeadingTo = 114,         // %s target
        DoorOpenedResuming = 115,       // %s target
        PullEnabled = 116,              // %s when
        PullDynamic = 117,              // %s when
        PullDisabled = 118,             // %s when
        PullAppliesOnStart = 119,
        GoUsage = 120,
        GoRequiresEntryId = 121,
        InvalidCreatureEntry = 122,     // %s param
        CreatureNotBossHere = 123,      // %s param
        PullRequiresTriState = 124,

        // ==== disable reasons ====
        AllBossesCleared = 140,
        WipedDisabling = 141,
        DiedNoRezzerDisabling = 142,    // %s name
        RezTimedOutDisabling = 143,     // %s name
        DiedDisabling = 144,            // %s name
        DoorPauseBlocked = 145,         // %s target
        DoorPauseTimeout = 146,         // %s target
        DoorOpening = 147,              // %s target
        GateClosedWaiting = 148,
        PausedAtYourRequest = 149,
        EventCantProgressLegacy = 150,  // %s boss (superseded by 323)
        StuckNearNoMobs = 151,          // %s target
        CantPathToBoss = 152,           // %s boss, %s reason
        CantPullBack = 153,             // %s boss
        StuckNearNoProgress = 154,      // %s boss
        WaitingAtBoss = 155,            // %s boss

        // ==== pull / progress chat ====
        RepathingNudge = 170,           // %s boss
        ClearingPathPulling = 171,      // %s target
        ReachedObjectiveContinuing = 172, // %s name
        EventDoneContinuing = 173,      // %s event
        MusteringTopOff = 174,          // %s boss
        WipedRegrouping = 175,
        PartyRestoredResuming = 176,
        RescuedMembers = 177,           // %u count
        RescuedOneMember = 178,
        BrokeCombatUnreachable = 179,   // %u count
        BrokeCombatOneUnreachable = 180,
        CouldntClearRoomPulling = 181,  // %s boss
        RezWaitingForYou = 182,         // %s name
        RezCantDuringEncounter = 183,   // %s name
        RezNoOneLeftFight = 184,        // %s name
        RezComing = 185,                // %s rezzer, %s name
        RezBlockedEncounter = 186,      // %s name
        RezUnsafeEnemies = 187,         // %s name
        RezNoOneLeftAtAll = 188,        // %s name
        RezComingFor = 189,             // %s name, %s rezzer
        RezWaitingYouTimeout = 190,     // %s name, %u seconds
        FightingBoss = 191,             // %s boss
        FightingTrash = 192,            // %s target
        ClearingTrashPath = 193,
        RunningEvent = 194,             // %s event
        StuckReplanning = 195,          // %s boss
        ClosingInOn = 196,              // %s boss
        PlottingRoute = 197,            // %s boss
        SwimmingToward = 198,           // %s boss
        Swimming = 199,
        EnRouteTo = 200,                // %s boss
        Advancing = 201,
        HoldingNear = 202,              // %s boss
        Idle = 203,
        HoldingPosition = 204,
        PullingPackBackLos = 205,
        PullingPackBack = 206,
        PullingPartyHolding = 207,      // %s los tag
        PullLosTag = 208,
        RecoveringMember = 209,         // %s who (built by DescribeWait)
        CollectingLoot = 210,
        RestingParty = 211,

        // ==== queue fills ====
        BgFillFailed = 230,
        DfFillFailed = 231,

        // ==== test / lab harness (GM) ====
        TestPlanNotStarted = 250,       // %s why
        StoppingAllTestPlans = 251,
        TestPlanEnded = 252,            // %s plan, %s label, %s result, %u ok, %u total, ...
        LabRunLine = 253,               // built in Report(): %u/%u, runId, ...
        LabPartyReleased = 254,         // %s runId, %s result, %u seconds, %s reason
        TestRunEnded = 255,             // %s dungeon, %s result, %u/%u bosses, %u s, %s reason
        SupportedTestDungeons = 256,
        TestDungeonRow = 257,           // token, name, map, level, heroic, scenario
        TestGearUsage = 258,
        NoHeroicMode = 259,             // %s token
        TestGearChoices = 260,          // name, heroic, level, default
        GearLadderRow = 261,            // ilvl, label
        GearLadderNone = 262,
        IlvlRangeError = 263,
        QualityRangeError = 264,
        PartyRunNoLevelSeed = 265,
        SizeRangeError = 266,
        TraceArmed = 267,               // %s msg
        LabNoScenarios = 268,           // %s glob
        LabScenarioCount = 269,         // %u count
        LabScenarioLine = 270,          // id, knownFailure, about
        LabScenarioLoadError = 271,     // id, err
        LabScenarioError = 272,         // id, err
        LabScenarioAbout = 273,         // id, about
        LabScenarioDetail = 274,        // map, dungeon, heroic, objective, x, y, z, radius, comp, react, timeout
        LabScenarioPacks = 275,         // packs, synthetic, injections, human
        LabScenarioInject = 276,        // label
        LabScenarioKnownFailure = 277,  // failure
        LabScenarioWarning = 278,       // warning
        LabUsage = 279,
        LabQueueStopped = 280,          // %u queued
        LabStopNothing = 281,
        TestStopNothing = 282,          // %s selector
        TestStopStopped = 283,          // %s selector
        QueueFillCancelUsage = 284,     // .dc dungeonqueuefill cancel
        QueueFillTestUsage = 285,       // .dc dungeonqueuefill test
        BgFillCancelUsage = 286,        // .dc bgqueuefill cancel
        BgFillTestUsage = 287,          // .dc bgqueuefill test
        TestWatchUsage = 288,           // .dc test watch
        WingStatusNone = 289,           // %s tokens
        StatusEnabledDisabled = 290,    // enabled ? on : off
        StatusNextBossNone = 291,       // built: "Next boss: %s. Skipped: %u."
        StatusStalled = 292,            // %s stall
        BosseListChatLine = 293,        // built in code
        EventChatLine = 294,            // %s name, %s status
        AddonModuleDisabled = 295,
        SettingSetOk = 296,             // %s key, %s value
        SettingResetOk = 297,           // %s key
        FollowAgainToStop = 298,
        TestStartUsage = 299,
        TestDungeonHeroic = 300,        // %u heroic level
        TestDungeonScenario = 301,      // %s scenario token
        LabScenarioHumanSlot = 302,     // %u slot
        StatusOn = 303,
        StatusOff = 304,
        StatusNone = 305,
        TheNextBoss = 306,
        DungeonClearStatusLine = 307,   // on/off, next boss, skipped count
        BossListLine = 308,             // order, name, x, y, z, status token
        ObjectivePrefix = 309,          // %s objective name
        EventPrefix = 310,              // %s event name
        TheBoss = 312,
        ClearingRoomBeforePull = 313,   // %s boss
        Someone = 314,
        EscortStalled = 315,            // %s escortee name
        SwimStuck = 316,
        CrossingStuck = 317,            // %s event name
        BossNotSpawned = 318,           // %s boss
        DeadEndsShort = 319,            // %s boss
        NoNextBossLeft = 320,
        MoveNotProgressing = 321,       // %s boss
        NoNavigableRoute = 322,         // pathfinder failure fallback
        EventCantProgressStalled = 323, // %s event name (Fix-L04)

        // ==== panel wait phrases (DcPartyState / DcSmartRest describe) ====
        WaitingOn = 324,                // %s names, %u extra count
        PlusMore = 325,                 // %u extra count
        ReasonOutOfRange = 326,
        ReasonLowHp = 327,
        ReasonLowMana = 328,
        ReasonHpPct = 329,              // %u percent
        ReasonManaPct = 330,            // %u percent
        SmartRestWaitingOn = 331,       // %s names, %u extra count
        LootingTag = 332,               // %s names, %u extra count
        RecoveringFallen = 333,

        // ==== addon panel errors (DungeonClearAddonHook / DcSettings) ====
        NotRunOwnerPanel = 334,
        CreatureNotBossHere = 335,      // %s entry as typed
        PullModeArgRequired = 336,
        SettingUnknownGeneric = 337,
        SettingNotOverridable = 338,
        SettingNoActiveRun = 339,
    };
}

#endif
