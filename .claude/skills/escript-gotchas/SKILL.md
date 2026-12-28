---
name: escript-gotchas
description: "EScript (POL2.5/POL3.0) compiler gotchas and this repo's own conventions - foreach dotted-RHS restriction, module-name collisions (target/Target), include resolution rules, cfgfile keyless-block lookups, DataFile open/create/unload pattern, objtype relocation, new deed-item workflow, textcmd synopsis sync, print-vs-sysmessage, ecompile policy, no short-circuit evaluation in and/or conditions, crafting consume-first-then-create pattern, SaveOnExit 0 for temporary items that must not survive a save or reboot, engine-attached use scripts (RequiresAttention) serialize item use per character, item.container of a worn item is the wearing mobile, two unset values (.party, absent CProps) compare equal so guard with truthiness first. TRIGGER before writing or editing any .src/.inc file in this repo, before adding a new craftable/deed item, before relocating an objtype, before adding/renaming a textcmd script, or before reading a .cfg block via cfgfile.em., file-scope var initialisers in includes run at every including script's start (use a lazy Get...() getter), NPC stat/vital fields and attribute limits (Base*mod CProps folded, temp mods rejected past +-3000 and never saved), foreach over a dictionary yields its values (take d.keys() for the keys), packet hook return values (0 = the core still handles the packet) and the order and run-to-completion nature of logon/reconnect/logoff scripts"
---

# EScript gotchas & repo conventions (POL3.0 / zuluhotel_omega_3)

Checklist to run through before/while writing or editing EScript in this repo. These are mistakes that have actually been made and corrected multiple times in this codebase — check them proactively, don't wait for a compile error or user correction to catch them.

## Compiler-level gotchas (apply to POL2.5 too)

**1. `foreach x in EXPR` — EXPR must be a plain variable, never a dotted expression.**
`foreach x in record.entries` or `foreach x in who.backpack` fails to compile ("mismatched input '.' expecting 'endforeach'"). Always pre-assign first:
```
var entries := record.entries;
foreach entry in entries
    ...
endforeach
```
Hit 10+ times historically — check every new `foreach ... in ...` for a dotted RHS before considering the edit done.

Also: `foreach x in someArray` auto-provides `_x_iter` (1-based index) with no declaration needed. Don't mistake a bare `_x_iter` reference for a dead/undeclared variable — check for an enclosing `foreach x in ...` first.

**2. Never name a function or local var the same as a `.em` builtin (case-insensitive).**
Classic repeat offender: `var target := Target(character);` collides with `uo.em`'s `Target()` and fails to compile. Use `targetted` instead, every time, on the first pass — don't write `target` and plan to fix it later. For other builtins, pick a specific name rather than a generic verb.

**2a. Reserved words can't be variable OR struct-member names.** The compiler rejects them with "Did not expect reserved word 'x' in this context" and then cascades into dozens of bogus endif/endfor errors. Hit 2026-10-25 in pkg/opt/arcomage: `var out := ""` and a struct member `choice.use` (`"use" := 1` in the literal is fine, the `.use` read is not). Never name anything: `out`, `use`, `in`, `include`, `program`, `function`, `var`, `const`, `case`, `default`, `error`, `struct`, `array`, `dictionary`, `uninit`, `true`, `false`, `class`, `enum`, `byref`, `unused`, `exit`, `goto`, `repeat`, `until`, `do`, `to`, `and`, `or`, `not`, `this`, `super`, `new`, `step` (2026-10-31: `var step` in arcomage pvpmatch.src broke 39 lines). Pick a specific word instead (`joined`, `play`, `turn_step`). The same case-blind rule holds between your OWN names: a `const TBM_RESPAWN` and a `function TBM_Respawn` in one script fail with "Cannot define a constant with the same name as function" (2026-12-17, pkg/opt/testbed testbedmenu.inc); give button constants a different stem from the functions. The builtin-name rule (2) also catches short generic locals: `var pack` collides with basic.em's `Pack()` ("Cannot define a variable with the same name as function", 2026-10-31).

**2b. Every builtin needs the `use` line of the module that declares it, and the module is often not the obvious one.** "Unknown identifier 'X'" = missing `use`. Grep `scripts/modules/*.em` for `^X(` before writing the call. Ones that have bitten: `GetItemDescriptor` is polsys.em (not uo/os); `POLCore()` is uo.em; `StrFormatTime`, `RandomInt`, `RandomFloat` are util.em; `Max`/`Min` are math.em; `Print` is basicio.em; `SplitWords`/`Lower` are basic.em. The reverse also bites: a `use` line in a SHARED include puts that module's function names into every script that includes it, so any of those scripts with a same-named variable stops compiling. Hit 2026-12-06: `use polsys;` (for ReadMillisecondClock) in a new include pulled in by scripts/include/damages.inc broke every script with `var realms` (polsys.em declares `Realms()`), e.g. areaspawnergump.inc:189. Fixed by renaming the clashing variable (areaspawnergump.inc `realms` -> `realm_list`), which kept polsys in combatlog.inc; so damages.inc includers must never name a variable after a polsys function (Realms, Packages, GetItemDescriptor, ReadMillisecondClock...). Before adding a `use` to a shared include, grep the repo for variables named like that module's functions.

**2c. Before handing back a new or edited script, compile it** when the user has asked for compile-checking: from the repo root, `scripts\ecompile.exe -b -r <dir>` (add `-f` to force files the compiler thinks are up to date). Fix until 0 errors, 0 warnings.

**3. `include` resolution:**
- `include "name";` — next to the calling `.src`.
- `include "include/name";` — under `scripts/include`.
- `include ":pkgName:name";` — resolves to `name.inc` inside that package — **always `.inc`, never `.src`**, even if the target `.src` file exists and has an `exported function`. If a colon-qualified include target has a `program` block, split it: a real `.inc` (no `program`, holding the exported function + everything it calls) plus a thinned `.src` that includes the new `.inc`. Cheaper alternative to check first: can the new caller just reuse the same `Script :pkg:name` value directly (no dispatch needed)? Many crafting-tool programs are just `ReserveItem` + open a gump with no per-item logic.
- Include paths are case-sensitive against the actual filename on disk even on Windows — `include "include/eventID"` fails with "Case mismatch" if the real file is `eventid.inc`.
- No confirmed cycle protection — keep the include graph a strict DAG by hand.
- Global vars declared in an include become global in the including script — don't reuse global var names across includes used together.
- **The four include rules (user, 2026-12-23, new code only, old code is not moved for them):**
  1. An include lives in the package it belongs to and is called as `:package:file`, never by a `../` path (all 91 were changed that day; the 9 left point at `pkg/mobiles/npcs`, which has no pkg.cfg and so no name). The name is the one in pkg.cfg, not the folder (`pkg/opt/moongates` is `:dirmoongates:`).
  2. Including a file only defines things, it never runs anything (gotcha 25).
  3. Settings come from a `Get...()` function, without `UnloadConfigFile` (that re-reads the file from disk on every call; `.unloadcfg` is for after an edit).
  4. The second time code is needed, it moves to an include instead of being pasted. Already there: `:house:signcommon` (house signs), `ai/combat/close_*.inc` (CloseDistance), `ai/combat/soulwhispererfight`, `ai/main/vendortraining`, `ai/main/walkhome`, `:lifestones:lifestone`, `:keys:keyringgump`.
- Include what the script itself uses. A constant that only arrived through some other include breaks when that include is tidied (`EVID_*` is in `include/eventid`).

**4. `cfgfile.em` block lookups: a one-token block header keys as `""`, not the header word.**
`Global\n{` (used by `regions/{fish,ore,wood,sand,clay}.cfg`) has no name after `Global`, so `FindConfigElem(cfg, "Global")` always fails — use `FindConfigElem(cfg, "")`. Only a two-line header like `Region Background\n{` keys as `"Background"`. Check for a bare single-word header before assuming the word itself is the key.

**4a. Reading a whole config: `foreach elem in cfg` works, and `GetConfigIntArray` is the one that parses `0x`.**
A `ConfigFile` is iterable — the engine’s `ConfigFileIterator` (`pol/module/cfgmod.cpp`) walks `elements_byname_`, yielding each ConfigElem with its name in the hidden iteration var — so you can read every block without knowing their names, which is how `GetEdibleObjtypes()` in `scripts/include/itemutil.inc` eats all four blocks of `config/food.cfg`. Only NAMED elements are yielded; a keyless block (gotcha 4) is not among them. For numeric lists use `GetConfigIntArray`, not `GetConfigStringArray` + `CInt`: it converts with `std::stoi( value, nullptr, 0 )` (`cfgmod.cpp:532`), so the `0x09d0` form the configs are written in comes back as a number. And note an old include may not have `use cfgfile;` yet (`itemutil.inc` did not until 2026-10-04) — add it, or every `ReadConfigFile`/`GetConfig*` call is an unknown identifier.

**5. Data type choice:** array (ordered/multi-return), struct (fixed known named fields, dot-access, `.+field` to add a new member), dictionary (dynamic key-value, `.Exists()`/`.Keys()`). Structs/dicts are the standard way to shape CProp/GProp data.

**5a. There is NO short-circuit evaluation in this repo.** `scripts/ecompile.cfg` has `ShortCircuitEvaluation=0` (the engine default), so BOTH operands of `and`/`or`/`&&`/`||` are always evaluated. Two consequences:
- Never put a call with side effects in a compound condition — `if( !HasStuff() or !ConsumeResource(...) )` consumes even when the first half already failed. Use nested `if`s.
- `if( x and SomeCall(x) )` does NOT skip `SomeCall` when `x` is 0/error. Usually harmless (the call just returns an error), but it has real side effects when the call awards or writes something: `carpentry.src`'s `( skillid2 ) && !CheckSkill( character, cint(skillid2), ... )` runs a `CheckSkill` on skill id 0 (Alchemy) for every craft that has no co-skill. When reading old code, don't assume the right-hand side was skipped.

## This repo's own conventions

**6. DataFile (`use datafile;`) open/create/unload pattern** — always: `OpenDataFile` first, `CreateDataFile` only if that failed, then `UnloadDataFile` on **every** return path of the function that opened it.
```
var df := OpenDataFile(FILESPEC);
if(!df)
    CreateDataFile(FILESPEC, flags := DF_KEYTYPE_STRING);
    df := OpenDataFile(FILESPEC);
endif
```

**7. Debug/trace output means `Print(...)` to the server console, not `SendSysmessage`.** Don't add `use basicio;` defensively — match whatever the file already declares (`use uo;`/`use os;` is enough in practice).

**8. Don't run `ecompile.exe`** (or a Bash/PowerShell equivalent) on the user's behalf, and don't append a "please compile" reminder — the user compiles to launch the shard anyway. No standing exception currently applies.

**9. Textcmd changes require a regen, and this one you DO run yourself:** creating/renaming a `.src` under `scripts/textcmd/<level>/` or `pkg/**/textcmd|commands/<level>/`, or changing its `// Synopsis:` line, means running `python pythonscripts/_gen_command_synopses_cfg.py` from repo root immediately — proactively, not just flagged. Never hand-edit `config/command_synopses.cfg`.

**10. `.create <name>` spawns an itemdesc item; `.createnpc <name>` spawns an npcdesc NpcTemplate.** They are not interchangeable — check which kind of block the target is before giving a spawn command.

**11. Max skill on this shard is 150, not the vanilla 100.** Use 150 as the GM/max reference point in any skill-scaled formula or example.

**12. Before concluding a stat "never changes," check whether it's a live-computed getter, not just whether anything writes to it or whether save files ever show an override.** POL only serializes a stored field when it diverges from default — a formula evaluated on read (e.g. `UArmor::ar() = ar_base * hp/maxhp()`) will never show up as a save-file override no matter how much it varies. Escalate to the engine source's accessor (not just mutators) before asserting "static."

**13. Don't use a `"#"`-prefixed key for anything that must survive a server restart** (`GetObjProperty`/`SetObjProperty`). Plain (no `#`) keys on the character mobile are confirmed durable (`setph.src`'s `pph_use_time` pattern); `#`-prefixed ones are for short-lived runtime flags only.

**14. When porting a POLMD gump, include `:mdgumps:gumps` / `:mdgumps:gumps_ex`, never `pkg/utils/gumps`.** Keeps POLMD-sourced GF*-function code isolated from this repo's own hand-maintained gump copy.

**15. Watch for leftover test-tuning values in crafting/loot code.** A `Random(N)` roll that doesn't match its sibling skills' pattern (e.g. `Random(150)` for deed-capable exceptional rolls) may be a temporarily-loosened test value that was never reverted — cross-check against sibling implementations, and check `git blame` for a commit that strips a debug `Print()`/commented-out real value without also fixing the live number.

**16. Crafting scripts: consume first, check the result, then create.** `ConsumeResource()` (`scripts/include/resourcemanager.inc`) returns 0 when it comes up short (or only partly consumed) and has **no refund path**. Backpack material stacks are not reserved by the resource-manager flow, so a player can lift them out during a craft delay (`Sleep`/`_Play_Sound`) or while a quantity prompt is open. Create-then-consume with the result ignored therefore handed out free items, and a bulk path that capped its quantity before the prompt and never re-checked handed out whole free batches (found and fixed across ~10 scripts, 2026-09-21). The pattern:
```
if( CheckSkill( ... ) )
    if( !HasCraftingResources( character, req1, amt1, req2, amt2 ) )   // only needed for 2+ materials
        SendSysMessage( character, "You no longer have the materials for that." );
        break;      // or return -- but release any lease first
    endif
    if( !ConsumeResource( character, req1, amt1 ) )
        break;
    endif
    ...
    var theitem := CreateItemInBackpack( ... );
    if( !theitem )
        SendSysMessage( character, "Your backpack is full." );
        break;
    endif
```
- `HasCraftingResources()` must sit immediately before the consumes — no `Sleep`, gump or `Target` in between — so every material is confirmed before the first is charged.
- A full backpack still costs one set of materials, on purpose: `CheckSkill` has already paid out the skill gain, so a free failure would be a no-cost training loop.
- `break` out of an AutoLoop rather than `return`, so `ReleaseResourceLease` + `AutoLoop_finish` after the loop still run.
- Announce success (and award fame) only after the item really exists.
- Clamp bulk quantities to 60000 before charging — `CreateItemInBackpack` refuses a larger amount (`item_create_params_ok`), which used to charge the whole batch for nothing.
- For stackable output, set the colour on the item descriptor (`desc.Color := ...`) before creating, not on the item afterwards: the engine only merges into an existing stack when `item.color == descriptor.color`, so recolouring afterwards either repaints an existing plain stack or leaves a pile of unstackable singles.

**17. Use `SaveOnExit 0` for anything that must not outlive a save or a reboot.** The engine writes an item to the world save only when BOTH its itemdesc `SaveOnExit` (default 1) and the item's own `.saveonexit` member are true (`pol-core/pol/savedata.cpp`) — this applies to every periodic save, not just shutdown. Two ways to use it:
- **Whole item type:** `SaveOnExit 0` in its `itemdesc.cfg` block. Right for an objtype that is ONLY ever temporary — spell gates, splash/effect items, field tiles, markers a script creates and destroys itself.
- **One instance:** `item.saveonexit := 0;` right after creating it (the member is writable; NPCs have it too). Right when the objtype is also used for permanent items.

Why it matters: the usual "create it, `Sleep(n)`, destroy it" pattern has no cleanup if the script never reaches its destroy line — a server restart kills the script, but a saved item comes back without it. Real case (fixed 2026-09-21): the Gate spell's `Item 0x99b1` had `SaveOnExit 1`, so a save + restart inside its 30 s window left a permanent, immovable, never-decaying two-way gate. When writing a script that creates a short-lived item, check the objtype's `SaveOnExit` before relying on the script's own cleanup. Before flipping an existing objtype to 0, grep every creator of it (hex, case-insensitive) — anything that places it permanently would silently vanish on the next restart.

**18. The engine already serializes item use per character — don't invent "parallel use" exploits.** Every double-click use script starts *attached* to the character (`Item::double_click` → `start_itemuse_script(..., requires_attention)`, and `RequiresAttention` defaults to true in itemdesc), and while any script is attached (`chr->script_ex` set, or a spell in progress) a further double-click of a `RequiresAttention` item is refused with "I am already doing something else." `Attach(who)` fails the same way, and `UseItem()` goes through the same check. So a use script with a `Sleep`/loop and no `Detach()` blocks every other item use for its whole duration — "split the stack and double-click each pile" cannot run two heals at once (wrong finding, 2026-09-21). Only treat overlap as possible when the script `Detach()`es before its sensitive work, the action is reached via `Start_Script` without `Attach`, the itemdesc sets `RequiresAttention 0`, or the second copy is started by another character. The flip side: a script that *should* let the player keep acting (long background effects) must `Detach()` early, or it locks them out of every item.

**19. `item.container` of a worn item is the wearer, not a container.** The engine's `WornItemsContainer::make_ref()` returns the character (`pol-core/pol/mobile/wornitems.cpp`), so for equipped gear `item.container` is a mobile ref: `item.container.isa(POLCLASS_NPC)` is TRUE for something a hireling or pet wears, `.serial` is the wearer's serial, `.backpack` works. Don't call a `wfh := item.container; if( wfh.isa(POLCLASS_NPC) )` block dead (wrong finding, 2026-09-22 — it was the hireling undress path in the double-click packet hook). Only an unworn item has a container item there; when you need the top-level holder, walk `item.container` until it is no longer a container and treat a mobile at the top as "equipped on".

**20. Two "unset" values compare EQUAL: `.party`, `.master`, an absent CProp.** A character with no party gets `BError("Not a member of a party")` from `.party` (engine `uoscrobj.cpp` MBR_PARTY), and `BError == BError` is true, so `a.party == b.party` is TRUE for two party-less characters; the same holds for `GetObjProperty(a,"x") == GetObjProperty(b,"x")` when neither has the property. Guard with the truthiness first: `a.party && (a.party == b.party)`, or compare serials/values you know are set. Found 2026-09-22 in `scripts/include/bard.inc` ValidSongBoost and `pkg/opt/versebook/include/versefunctions.inc` SmartSongBoost (a solo bard boosted, hid and drained every party-less stranger in sight).

**21. A mobile has no `hp`, `maxhp`, `mana`, `stamina`, `strength`, `dexterity` or `intelligence` member in this engine.** `objmembers.h` has no MBR_DEXTERITY/STRENGTH/INTELLIGENCE at all, and MBR_HP/MBR_MAXHP/MBR_MANA/MBR_STAMINA are handled only in the Item block of `uoscrobj.cpp` (durability); on a character the read is an error and an assignment is a silent no-op. `ar` does exist (MBR_AR, the live armour rating). Use `GetHP/GetMaxHP/GetMana/GetStamina/GetDexterity` and `SetMana/SetStamina/...` from `include/attributes`. Because `CInt(error)` is 0 and `number > error` is always false, a `me.dexterity`-based delay silently collapses to a constant and an `x.mana > 20` test is never true (found 2026-09-23 in damages.inc, chaosmultikillpcs, vortexloopkill, sum, soulwhisperer, humuc).

**22. Call dictionary and array methods WITH parentheses: `d.keys()`, never `d.keys`. EXCEPTION: a window's answer (the result of `SendDialogGump` / `GFSendGump`) is not a dictionary and lists its buttons ONLY through `data.keys` without parentheses; `data.keys()` is an error there and the loop runs zero times (tested 2026-12-22: the brackets had switched off skill training and `.ipban` Remove IP).** For real dictionaries: The compiler turns a bare `x.keys` into `get-member keys` (visible in any `.lst` listing), a member read: on a dictionary that looks up a KEY named "keys" (`bdict.cpp` `BDictionary::get_member`) and yields nothing, and a `foreach` over nothing runs zero times. The shard runs its own engine build (POL100.3.0 with local "AsYlum" changes, `core-changes.txt` at the repo root; source not on this machine), and the user reported the merchant training window working, so whether that build treats the bare form as the method is unverified; write the bracketed form regardless, it is correct on every engine. Bare sites deliberately left 2026-09-23: animaltrainer.src:718, textcmd/player/dropskills.src:103, textcmd/coun/privs.src:215 and :242, textcmd/admin/gcmds.src:159, items/mboard.src:134, include/reportmurder.inc:69.

**23. Never leave out the realm argument.** `uo.em` declares `const _DEFAULT_REALM := "britannia"` as the default for every List*/Create*/GetMapInfo call, and on this shard britannia is the unused old map (play is on britannia_alt, plus ilshenar, malas, termur, tokuno). A call without a realm silently searches or creates on the wrong map: `ListItemsAtLocation(x, y, z)` finds nothing, `CreateItemAtLocation(x, y, z, objtype, 1)` litters the old map, and nothing errors. Always pass `thing.realm` (found 2026-09-23 in .untile, .makemoongates, chaoskillpcsloop.inc and soulwhisperer.src).

**24. CProp names are case-sensitive.** The engine keeps custom properties in a std::map keyed on the exact string (proplist.h), so `"lockid"` and `"LockID"` are two different properties. Grep for the spelling every reader uses before writing a cprop (2026-09-23: .makekey wrote "lockid" while the key package, containers, planks and redeed read "LockID", so its keys never fit; scripts/include/chests.inc:29 and scripts/items/shipdeed.src:92-96 still write the lowercase name, left by pick).

**25. A file-scope `var X := SomeCall();` in an include runs at the start of EVERY script that includes it.** Top-level vars in an include become globals of each including program and their initialisers run before `program` is entered, used or not. The equip/unequip control scripts also run once per equipped item at world load (`loaddata.cpp equip_loaded_item` re-runs the itemdesc `equipscript` with startup=1 to rebuild temp mods), so anything they include is on the boot path. `guildconstants.inc` built the 1,291-hue guild colour table that way (2,000 hues x 15 exclusion bands, ~30k interpreted steps) and `skilladvancerequip.src` includes `guilds.inc` for one function, so every equipped item on every NPC paid it at boot and every equip, unequip, guild chat message, verse book use and house sign control script paid it at runtime (found 2026-09-25 by AsYlum, polserver). Rule: a top-level `var` in an include may hold a literal or a config handle (`ReadConfigFile` is engine-cached), never a computed value. Wrap the build in a `Get...()` that fills a `var X := 0;` global on first call and returns it afterwards (`GetGuildColours()`), and read the getter, not the global.

**26. NPC stats and vitals: edit the template fields, and know the attribute limits.** Since 2026-09-30 the `BaseStrmod`/`BaseIntmod`/`BaseDexmod` CProps are folded into each template's STR/INT/DEX, and every template sets `RunSpeed` (the engine takes step pacing from base DEX at spawn otherwise, `npc.cpp:409`). Max HP/Mana/Stam are the template's HITS/MANA/STAM; change one instance with `SetNpcVitalOverride` from `:attributes:npcvitals`, never by raising Str/Int/Dex. Limits (`attribute.h`): base 0-6000, temp mod ±3000, both stored in tenths. `SetAttributeTemporaryMod` (so `SetStrengthMod` etc.) REJECTS an out-of-range value and leaves the old mod in place, it does not clamp: `SetDexterityMod(me, 5000)` in humuc.src/warrior.src does nothing. The world save stores only base/cap/lock per attribute, never temp mods, so any mod a script puts on an NPC is gone after a restart unless something re-applies it.

**27. `foreach x in someDictionary` hands back the VALUES; the key is in `_x_iter`.** The engine's dictionary iterator returns each entry's value and puts the key in the hidden iteration variable (`bscript/bdict.cpp`, `BDictionaryIterator::step`). So a dictionary used as a set (`seen[key] := 1`) yields `1, 1, 1...` when looped over. Found 2026-10-01 in `pkg/systems/accounts/include/accounts.inc`: `foreach ip_discord in ( ip_discord_set )` passed `1` to the household membership test, so every account in a household was refused at login, alone or not, since the code was written. When you want the keys, take them first: `var ids := seen.keys(); foreach id in ids`. A loop that only counts entries is fine either way, which is how the same slip sat harmlessly two lines above the broken one.

**28. Packet hooks and logon scripts: what the engine really does with them.**
- A `ReceiveFunction` hook that returns 0 hands the packet on to the core's own handler; returning 1 means "handled, stop" (`pol/network/packethooks.cpp`). Sending a refusal packet and then `return 0` refuses nothing: the login hook did that for the password lockout from the first commit until 2026-10-01, so the core accepted the right password during a lockout. To refuse a login from the 0x80 hook: send the 0x82 packet, `DisconnectClient( connection )`, `return 1`. A hook script that throws falls through to the default handler.
- A fixed-length packet from `CreatePacket( id, len )` rejects a write past its end: `SetInt8( 2, x )` on a 2-byte packet returns an error and writes nothing. The login refusal packet 0x82 keeps its reason in byte 1; `DeniedMSG` wrote byte 2, so every refusal reached the client as reason 0, "Incorrect name/password".
- `scripts/misc/logon.ecl` runs first, then each package's `logon.ecl`, each one to completion before the engine does anything else (`call_chr_scripts` in `pol/pol.cpp`); the same goes for `reconnect.ecl` and `logoff.ecl`. Inside them `Sleep`/`SleepMS` do nothing and no two logins interleave, so login checks need no lock and no "login in progress" marker. Anything that must happen before a character is announced goes at the top of `scripts/misc/logon.src`, not in a package's `logon.src`.
- A character is already in `EnumerateOnlineCharacters()` when its logon script runs. A disconnected character waiting out its logout delay is not in that list, but is still in the world and still readable until `logoff.ecl` has run. Logging back into it during that delay runs `reconnect.ecl`, not `logon.ecl`.
- Truthiness: a mobile ref is true only while the character is logged in; an AccountRef, a datafile element and any array or dictionary (even an empty one) are always true; an empty string is false; `FindAccount` on a missing name is an error (false). `DFFindElement(..., DF_NO_CREATE)` on a missing element returns 0, not an error, so test `if( elem )` and not only `elem.errortext`.
- `account.defaultcmdlevel` (a number) is the account's DefaultCmdLevel; `account.GetProp( "DefaultCmdLevel" )` looks for a custom property of that name and finds nothing.

**29. "local variable 'X' was not used" on a parameter: `unused` keyword or delete it, and which.** Cleaned to 1 warning repo-wide on 2026-12-10, so keep new code at zero.
- Syntax: `program p(who, unused item)`, `function f(byref unused x, unused y := 0)` (byref first). Bytecode is unchanged; if the parameter is used anyway, the compiler warns "declared as unused but used".
- `unused` only, never delete: a middle-position `program` parameter (the engine passes arguments by position), any `exported function` (the engine pushes a fixed argument count), and same-name hooks defined in many AI includes (`prepare_for_fight`, `in_combat_event_loop`, `spellattack`, `CloseDistance`).
- Deleting a trailing `program` parameter is legal, but undeclared arguments stay on the value stack, and a run-to-completion script's result is the top of that stack: a canInsert/canRemove that reaches `endprogram` without `return` then "returns" the leftover item (true). Only trim when every path returns explicitly.
- Internal functions: delete freely; a missed call site is a compile error ("Too many arguments passed"). Watch knock-ons: if the caller received the value only to pass it on, its own parameter becomes unused next (cartography makemap, reags count_reags).
- The compiler drops `if (CONST_0)` blocks BEFORE counting uses, so a parameter read only inside `if( DEBUG_MODE )` shows as unused (versefunctions ApplyBardicHeal). Use `unused`; deleting it breaks the compile when debug is switched on.
- A `const` with the same name as a parameter wins inside the body, so that parameter really is unused (townsfolk.inc `RunFromOpponent(opponent, HALT_THRESHOLD)`, left as the one remaining warning).
- Commenting out debug calls can orphan locals that existed only for the message (declaration-only = warning; any assignment or `+=` counts as a use), and can leave an empty `case` branch, which falls through to the next label.

**30. `CheckSkill` always succeeds for an NPC.** The CheckSkill syshook (`ShilCheckSkill`, `pkg/systems/attributes/hooks/shilhook.src`) returns 1 at once when `who.IsA(POLCLASS_NPC)` for every skill except Detecting Hidden, and likewise for any character with a cmdlevel. So a guard like `if( !CheckSkill( cast_on, SKILLID_MAGICRESISTANCE, diff, 0 ) )` never takes its "failed" branch when `cast_on` is an NPC: Revive and Resurrection's "kill the undead unless it resists" always landed in the resisted half-HP branch for monsters, and only a Liche-form player could ever be killed outright. Before saying what a skill roll does to a monster, read the hook; the template's skill value is irrelevant. (Wrong review finding 2026-12-12: "Revive kills most undead outright because they have no Magic Resistance".) NPC-vs-player resist maths that matter live in `Resisted()` (`scripts/include/spelldata.inc`), which reads `GetEffectiveSkill` directly and does not call CheckSkill.

## New craftable/deed item checklist (abbreviated — see memory for full detail)

- Rotate-script items (`Script :itemutils:rotate/rotate`) never get a deed — craft them direct (`ApplyMaterialProperties` + `CreateItemInBackpack`), no `MakeDeed`.
- Before inventing Material/Skill/CoSkill numbers, grep POLMD's actual `pkg/skills/<skill>/config/<skill>.cfg` for the objtype — if it's not there, POLMD never made it craftable; don't invent a recipe.
- Every deeded item needs a `pkg/items/deed/built/<name>.cfg` — `deed/use.src` hard-requires a non-blank `BuildCFG`.
- `pkg/systems/crafting/previewart.cfg` (art bounds for centring gump item previews) covers every item graphic in the client art since 2026-12-11, so a new recipe or item needs no regen; re-run `python pythonscripts/_gen_craft_preview_art_cfg.py` once only when the client art changes. Never hand-edit the cfg. Exception since 2026-12-24: a new add-on built from SEVERAL pieces needs one regen (it also writes `previewpieces.cfg`, the piece sizes); without it the preview shows only the first piece. A graphic missing there still shows, just at a fixed top-left spot.
- `CoSkillid` only works via the Ingots/Cloth/Bones branch in `carpentry.src` — never the Logs branch, and never at all in `tinkering.src` (no second-resource mechanism exists there).

## Objtype relocation checklist (abbreviated)

- Verify the target range is free: check every `Item`/`Weapon`/`Armor`/etc. key across all `itemdesc.cfg` repo-wide, then grep hex AND decimal forms of the id, excluding known universal per-graphic catalogs (`config/tiles.cfg`, `landtiles.cfg`, `offset.cfg`, etc.).
- Graphic-ID ceiling is `0xB4E3` (real client graphics sit at/below it). When an old custom/server-only marker item collides with a newer real-graphic item, move the OLD item — unless the old item has its own separate `Graphic` field pointing elsewhere, in which case IT is squatting on a spare number and isn't the one that needs to move. Safe relocation targets: `0x303C8`-`0x3FFFF`.
- After renaming, fix every reference repo-wide (consts, inline equality/range checks, random-offset math) — case-insensitively. Never hand-edit `objtypes.txt` or anything under `data/`.

## Tools available for this repo specifically

- **Local shallow clones** at `D:\Zuluhotel2\_reference-repos\` — `engine\` (polserver/polserver), `pol25\` (zuluhotel_omega_2.5), `polmd\` (ModernDistro). Grep/Read/Glob these directly instead of WebFetch/WebSearch for engine-source questions or POL2.5/POLMD porting comparisons — much faster, works offline. They're stale snapshots from clone time; `git pull` (or `fetch --depth 1` + `reset --hard origin/<branch>`) inside the relevant subfolder first if the task needs current upstream state.
- **Engine behavior questions** (damage caps, vitals scaling, module function semantics) go to the `engine\` clone's `pol-core/pol/module/*.cpp`, not this repo's scripts.
- **POL3.0** = this repo. **POL2.5** = separate shard, don't assume a fix here applies there or vice versa without checking.

**31. `who.weapon` is never empty; unarmed means the one shared fists object.** The engine (`uoscrobj.cpp` MBR_WEAPON, `charactr.cpp` ctor) returns `gamestate.wrestling_weapon`, a single item for the whole server. `if( who.weapon )` is always true, and a CProp or `speed_mod` written to it changes every unarmed player and NPC until the restart. Before writing to a weapon, or to test for bare hands, read `GetEquipmentByLayer( who, 1 )` and `( who, 2 )` (found 2026-12-15 in egg.src, eggsmash.src, broodabilities.inc).

**32. `text["WORD"]` gives only the first letter of the match.** Fine as a yes/no test, but `CInt( text["WATER"] )` is 0. Use `Find( text, "WATER", 1 )` (`use basic;`, 1-based, 0 = not found) for a number (eggsmash.src, 2026-12-15).

**33. `Run_Script_To_Completion` can't ask for anything.** `Target()`, gumps and `Sleep` need a pause, which the engine refuses there: `Target()` returns an error at once, so the script thinks the player cancelled. Ask in the caller, or use `Run_Script`, which waits. The static house sign's lock and secure buttons had never worked because of this (2026-12-15).

**34. `Start_Script` starts the child only after the caller pauses.** Destroying the item you hand it in the same breath leaves the child with a dead reference. Wait for `GetProcess( proc.pid )` to end first (spawnpointmanager.src, 2026-12-15). `GetProcess( 0 )` is the calling script itself, so check `proc.errortext` before.

**35. A package's `start.src` must end.** The engine runs it to completion while the server starts; a `while( 1 )` or a long `Sleep` in it means nobody can ever log in, with no error shown. Let `start.src` only `Start_Script` a second script that holds the loop (pkg/opt/testbed start.src and keeper.src, 2026-12-15).

**36. Arrays have no `.join()`, and a missing cfg property is an error, not "".** `myArray.join( " " )` gives `<uninitialized object>` with no compile error, and two such results compare EQUAL (gotcha 20), so a box compare written with join always "matched" (.showregion, 2026-12-18). Build the string by hand (`CStr( b[1] )+" "+...`) and compare element by element. `GetConfigString( elem, "MIDI" )` on a block without that line returns an error that prints as `error{ errortext = "Property not found" }`; test `value == error` before showing it.

**37. `FindPath` gives up past 50 tiles.** `MaxPathFindRange=50` in `config/servspecopt.cfg` (engine `uomod.cpp`): any two points further apart fail at once, open floor or not. To test whether a spot is reachable across a big dungeon, chain it: start from a known spot and add each point that has a path to something already reached, both directions (a monster on a table can step down, nobody can step up). Found 2026-12-18 testing spawn plans: 60 of 133 'unreachable' monsters were only far away.

**38. A moongate pair only works if each gate stands at the real ground height.** `scripts/items/moongate.src` sets JustGated on the traveller and clears it when they land on the partner gate, which fires that gate's walk-on. A gate at z -19 on ground at -20 never fires: the flag stays and the NEXT gate the player steps on does nothing, once. Put every gate at the z a character stands at there (`GetStandingHeight`), and a pair's `To` on the other gate (spawn plans, 2026-12-18).

**39. A compiled script holds at most 64 KB of data.** Past it: "Data segment overflowed". Strings are shared, but every integer literal costs 4 bytes and every double 8 each time it is written, and constants are inlined, so they save nothing. The 57 AIs that include `scripts/ai/combat/orcabilities.inc` sit at 50-64 KB (2026-12-22): put new ability code in a `:orcs:` helper script, or in an include only one AI loads, handed over by function reference (`oa_dragon_timed := @DragonTimed;` in killpcs.src). After touching a shared AI include, compile ALL of scripts/ai on a test copy.

**40. A function reference is FALSE in an `if`.** `if( oa_dragon_timed )` never runs, although `oa_dragon_timed.call( ... )` works. Ask `TypeOf( x ) == "FunctionReference"` (2026-12-22).

**41. The AI script ends the moment its NPC dies.** Code after a `Sleep` in an ability never runs then, so anything it put on the ground needs its own end: a control script with a time limit, or a `:orcs:` helper that watches the NPC. And check the picture number of anything placed (`tiledata.mul`): a "hole" was a shovel (2026-12-22).

**42. Bracket every nested `?:`.** `a ? 1 : b ? 2 : 3` is read as `( a ? 1 : b ) ? 2 : 3`, the other way round from C, with no warning. Write `a ? 1 : ( b ? 2 : 3 )` (area spawner window, 2026-12-23).

**43. `GetWorldHeight` gives the LOWEST place to stand on a tile, and `GetStandingHeight( x, y, z )` the lowest one at or above z, however far above.** Something placed that way can land under a building, in a sealed slit beside a cave wall or on top of a cliff. When placing monsters, also check that several neighbouring tiles can be stood on within a step (`AreaSpawnerSpotHasRoom`, `:areaspawner:include/areaspawner`, 2026-12-23).

**44. `Run_Script` and `Start_Script` hand an array over as ONE parameter.** `Run_Script( ":cooking:cooking", { who, food } )` gives a `program cooking( character, food )` the whole array in `character` and nothing in `food`; here that looped without end and ate 12 GB (2026-12-24). A program that is also started by a double-click needs an unpack at its top: `if( TypeOf( character ) == "Array" )`, take `[2]` first, then `[1]`.

**45. A number plus a missing cfg value is an error since the September core, and the sum is lost.** `x + GetConfigInt( cfg, "Xmod3" )` with no `Xmod3` line gives an error, not `x`; it stopped every ritual (2026-12-24). Wrap optional numbers: `CInt( GetConfigInt( ... ) )`.

**46. `Damage` of a Weapon must be dice.** `Damage 1` stops the item from being created; write `1d1`. And a weapon hit script calls `RecalcDmg( attacker, defender, weapon, armor, basedamage )`: with the armour left out it compiles and every hit does 0 (Silver Bow, 2026-12-24). Copy `:combat:mainhit`.

**47. A blacksmith recipe with a second material** (`Material2 n`, `Material2Type Bone` + `Material2Objtype 0xf7e`, or `Material2Type Hide`) gets the undead ward only in the category "Bone Armor". The categories "Weapons - Elven" and "Armor - Elven" need a Soulforge. The recipe key is the item TYPE, never its picture (Tekagi 0x3043b, throwing weapons 0x7660-0x7668). A new category sorts itself, and in Carpentry and Tinkering it must read "Material: Name", or the material list disappears for that whole craft (2026-12-24).

**48. Read an NPC's template with `NpcDescElem( who.npctemplate )` (`include "include/npcdesc"`), never `ReadConfigFile( "::npcdesc" )[...]`.** A package can have its own npcdesc.cfg (townlife has); its NPCs go by `:package:name`, which is neither in the main file nor in `":*:npcdesc"` (that list drops the `:package:` part). For a list of every template: `NpcDescNames()` from `include/npcdescnames` (needs polsys and file, so only staff tools include it) (2026-12-25).
