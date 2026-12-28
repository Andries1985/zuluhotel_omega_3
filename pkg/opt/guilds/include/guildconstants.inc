var GUILD_PRICE := 120000;
var TEXT_ENTRY_GUILDNAME := 1;
var TEXT_ENTRY_GUILDABV := 2;

CONST HEAR_ALL := 3;
CONST HEAR_OWN := 2;
CONST HEAR_ALLY := 1;
CONST HEAR_NONE := 0;

CONST TALK_ALL := 3;
CONST TALK_OWN := 2;
CONST TALK_ALLY := 1;
CONST TALK_NONE := 0;

const MAX_GUILD_NAME_SIZE:=45;
const MAX_GUILD_ABREV_SIZE:=6;
const MAX_GUILD_TITLE_SIZE:=20;

const REQUEST_DECLARE_WAR := "DW";
const REQUEST_END_WAR := "EW";
const REQUEST_FORM_ALLIANCE := "RA";

const SEND_SURRENDER := "S";

const STATUS_WAR_STARTING := "WS";
const STATUS_WAR_ENDING := "WE";
const STATUS_ALLIANCE_FORMING := "FA";
const STATUS_ALLIANCE_ENDING := "EA";

const GUILD_UNIFORM_PRICE := 150000;
const GUILD_COLOUR_TIME := 7; // days (2026-10-04: one week, was 24 hours)
const GUILD_COLOUR_TIME_SET := "TimeGuildColour";
const GUILD_NAME_TIME := 7; // days
const GUILD_NAME_TIME_SET := "TimeGuildName";
const GUILD_UNIFORM := "GuildUniform";
const GUILD_COLOUR := "GuildColour";
const GUILD_NAME := "GuildName";
const GUILD_ABV := "GuildAbv";

const GUILD_MEMBER_TITLE := "GuildTitle";

// Guild-side property (parallel to "GuildHouse") holding the serial of the
// guild's placed guildstone item, if any.
const GUILD_STONE := "GuildStone";

const GUILDSTONE_OBJTYPE := 0x1A390;
const GUILDSTONE_DEFAULT_GRAPHIC := 0xed6;

// Doors swing/open into adjacent tiles, so keep the guildstone (and any
// statue-set companion pieces, which are wider) clear of them.
const GUILDSTONE_DOOR_PLACEMENT_DISTANCE := 2;
const GUILDSTONE_DOOR_SET_DISTANCE := 4;

// Statue-set guildstones (multi-piece companions) require a guild house at
// least Tower-sized. Tower (objtype 0x16069)'s own footprint is
// {x-10,y-6,x+11,y+5} -- 22 x 12 = 264 tiles -- per
// :house:multiDeed/use.src's GetHouseFootprintBounds(). Compared against
// each house's actual footprint (via GetMultiDimensions()) rather than a
// name/type whitelist, since regular housing alone has 150+ individually
// named house types and custom housing has none at all.
const GUILDSTONE_SET_MIN_HOUSE_AREA := 264;

// Guild membership ranks -- display/record-keeping only for now, no
// gameplay effect yet. Stored in the registry datafile (see guilds.inc's
// GetGuildMemberRanks()/SetGuildMemberRanks()), which is the sole source of
// truth for ranks -- unlike GuildHouse/GuildStone there's no guild CProp
// mirror, since nothing else in the codebase reads/writes rank yet.
const GUILD_RANK_LEADER := "Guild Leader";
const GUILD_RANK_OFFICER := "Officer";
const GUILD_RANK_VETERAN := "Veteran";
const GUILD_RANK_MEMBER := "Member";
const GUILD_RANK_RECRUIT := "Recruit";
const GUILD_DEFAULT_RANK := "Member";

const GUILD_MEMBER_RANKS_PROP := "MemberRanks";

// Guild house permissions -- per-rank secure/teleporter/lockdown/manager
// access to the guild's own house, mirroring :house:'s friend permission
// system. Stored in the registry datafile (GetGuildHousePerms()/
// SetGuildHousePerms() in guilds.inc), read directly (no shared include) by
// :house:multiSign/method.src's HasHousePermission() -- see that function's
// GuildRankHasHousePermission() for the consuming side. These 4 string
// values are the actual perm_key strings HasHousePermission() expects; keep
// them in sync with that file if ever renamed.
const GUILD_HOUSE_PERM_SECURE := "secure";
const GUILD_HOUSE_PERM_TELEPORTER := "teleporter";
// 2026-12-24: the six single permissions. A rank with SECURE or TELEPORTER set has all three of them.
const GUILD_HOUSE_PERM_VIEW := "secure_view";
const GUILD_HOUSE_PERM_ADD := "secure_add";
const GUILD_HOUSE_PERM_REMOVE := "secure_remove";
const GUILD_HOUSE_PERM_RECALL := "travel_recall";
const GUILD_HOUSE_PERM_GATE_TO := "travel_gateto";
const GUILD_HOUSE_PERM_GATE_FROM := "travel_gatefrom";
const GUILD_HOUSE_PERM_LOCKDOWN := "lockdown";
const GUILD_HOUSE_PERM_MANAGER := "house_manager";

const GUILD_HOUSE_PERMS_PROP := "HousePerms";

// 2026-12-21 (review): the rank, permission, uniform and colour lists moved to guildlists.inc, which only
// .guilds includes. This file is in every equip and unequip, so keep it to constants.
