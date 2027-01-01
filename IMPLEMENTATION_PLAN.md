# Kanto battle run · implementation plan

Build one playable FireRed-based GBA game on the existing expansion checkout. A run starts with three level-5 picks and ends on a whiteout or victory over Mewtwo. The player manages a party between fights but never walks a route. Use the ground rules in AGENTS.md throughout. This document specifies future work. No ROM implementation is included in this planning change.

## 1. Prove the battle interface first

Start from the Makefile's FireRed target (`make BUILD=firered`, output `pokefirered.gba`). Record a clean build and free ROM, EWRAM, IWRAM and save space. Use a separate emulator save from any existing game. Do this before changing maps or generating data.

**First playable test** — launch a single scripted singles match with three party members against two generated opponents, return to a menu, then replay via Continue. Include a fainted participant, an unused reserve, a potion and a badge. This tests the riskiest dependency before investing in content.

- Follow `DoTrainerTowerBattle` in `src/trainer_tower.c`. Use the existing `TrainerTower_1F_Frlg` as a locked staging map with story triggers bypassed. Its `MAPSEC_TRAINER_TOWER_2` matters because the engine otherwise selects Trainer Hill lookups. Load it directly with no movement or visible traversal.
- Adapt the Tower's **outside-battle data providers** for opponent name, class, picture, text, party construction and setup/cleanup. Supply a single opponent, clear trainer-use items, provide the intended AI and install a run return callback. Never index the stock Tower challenge with a run floor. Test all name and sprite lookups including battle end.
- Use the existing trainer + Tower flags. `BattleTypeAllowsExp` in `src/battle_script_commands.c` suppresses the normal XP/EV pathway for this mode. Check that XP, EVs, levels, money and party order remain unchanged by automatic rewards. Inspect item consumption, held-item restoration, ability pickups, prize modifiers and forfeit handling. Allow normal player battle items, prevent unsolicited post-fight loot and pay exactly once. Treat a confirmed forfeit as a loss if offered.
- Verify a real player item works, Set skips the free switch, a badge affects damage or speed, the AI cannot use medicine, and defeat returns to the run. Do not assume Frontier flags are interchangeable. `src/battle_util.c` excludes Frontier from badge boosts. If Tower fails, test supported launch modes against the same checklist. If none pass, record the precise incompatibility and obtain a design decision before changing any battle internals. Never award ordinary XP and subtract it later, since moves or evolution may already have triggered.

Keep combat resolution, battle scripts, controllers, AI algorithms, damage and turn flow intact. All run logic belongs in configuration, data, launch/return adapters, field menus and save handling.

## 2. Organize the implementation

Proposed files below are responsibility boundaries. Reuse existing helpers before adding any new ones. Register sources and data with the existing build rules.

| Location | Responsibility |
|---|---|
| `include/run.h`, `src/run.c` | State transitions, region selection, checkpoint lifecycle, schedule and random seeds |
| `src/run_encounter.c` | Resolve a floor to a trainer identity and party, populate Tower providers, handle battle result |
| `src/run_pokemon.c` | Shared legal species, moves, stats, shiny and offer generation |
| `src/run_progression.c` | XP table, EV bank, sequential move and evolution prompts, full recovery |
| `src/run_rewards.c` | Money, boss grants, choice resolution, shop prices and stock |
| `src/run_menu.c` | Draft, replacement, preparation, preview and end screens using existing windows and callbacks |
| `src/data/run/kanto/` | Region descriptor, indexed species and trainer pools, legal stages, bosses, rewards, tuning |
| `test/run/` | Deterministic fixtures and invariants for the new game |

A region descriptor supplies the allowed base forms, generation rules, available maps, trainer and boss records, ordered fixed encounters, shuffled slots, rewards, curve and shops. Each encounter references a presentation, roster policy, EV stat, payout tier and grant. Keep immutable data in ROM. Resolve by stable IDs, never save pointers. Implement only Kanto. A future region can supply a different descriptor and build-time rules profile. Do not promise runtime generation switching for compile-time options.

## 3. Flow and persistence

Integrate at `CB2_NewGame` and `CB2_ContinueSavedGame` in `src/overworld.c`, existing new-game initialization, options and save routines. Keep the title screen, save overwrite confirmation and player identity setup. Skip the story intro, quests, PC, storage, trades, link services and field navigation. Force fast text by default and Set on creation, load and launch. Remove the Shift choice from accessible options.

1. **New Game** initializes a fresh profile and starts Kanto. **Continue** loads the last successful checkpoint. A completed or lost run opens the region selector with Kanto as its sole entry. Starting again clears party, bag, cash, EVs, badges, flags, pending rewards and floor progress while retaining profile identity.
2. **Draft** uses `PalletTown_ProfessorOaksLab_Frlg` with its existing three balls, controlled by a menu cursor. Bypass the map's rival and starter scripts. Show species, level, moves, shiny status and stats before confirming. Selecting a ball triggers an automatic exit and re-entry with a new trio until three picks are made. The third exit confirms floor 1 and triggers its checkpoint. No voluntary skips during the opening draft.
3. **Prepare** displays the next floor, named upcoming boss and floor, cash, party, bag and Next Battle. Return from summary, reordering, TM/HM use, held items, stones and candy to the same menu. Disable field moves and routes out of the loop. For floors 1–95 preview the nearest multiple of five at or above the next floor. For 96–100 preview that exact opponent. Distinguish the three Giovanni fights and Blue variants.
4. **Confirm** resolves the opponent, writes a pre-battle checkpoint and waits for verified save success before launch. Cancel leaves the menu unchanged. On write failure offer retry without advancing or rerolling. Continue from this checkpoint rebuilds the identical match and starts it directly.
5. **Resolve** branches on outcome before healing. A whiteout ends the run immediately without rewards. A win runs the ordered pipeline below. After floors 2, 7, …, 92 and 97 present exactly one four-way choice, then open preparation. Other wins go straight to preparation. Floor 100 settles its final rewards and goes to results without a next fight.
6. **Finish** records win/loss, last floor and region and commits a terminal save before leaving results. Retry failed writes. Prevent the normal whiteout warp, Hall of Fame flow and any floor 101. Continue must never restart a successfully saved terminal battle.

**Checkpoint design.** Add a versioned, checksummed-by-engine run record inside an existing saved block. Check layout and sector limits with compile-time assertions and linker output. Review `include/config/save.h` for unused features if space is needed. Reuse native party, bag, money, identity, settings and badge flags. Store phase, region, floor, run seed, generation version, 19 shuffled boss IDs, six EV counters, draft index and outcome. Use deterministic sub-seeds for draft round, floor encounter, reward offers and each slot. Keep generation separate from live battle RNG. Rebuild from seeds only after verifying identical generated personalities, IVs, moves, items and teams across resets. Otherwise persist the compact rolled fields. Reject unsupported versions cleanly.

Save the initial draft and confirmed opening picks as well as each pre-battle and terminal state. Keep settlement and preparation in memory. A reset before the next successful checkpoint replays the preceding battle with the prior party and inventory. This prevents duplicated payouts without serializing half-finished evolution menus. Do not expose manual saves during settlement. Test interrupted writes using the engine's backup save recovery.

## 4. FireRed rules and Pokémon generation

- Audit `include/config/{pokemon,battle,item}.h` and move/species data. Set `P_UPDATED_TYPES`, `P_LVL_UP_LEARNSETS`, `B_PHYSICAL_SPECIAL_SPLIT`, `B_BADGE_BOOST` and `B_OBEDIENCE_MECHANICS` to Gen 3 where supported. Select historical stats, abilities, move attributes, type chart and evolution rules. Disable later mechanics and hidden abilities. Create every recruit with the player's own OT and ID. Test overleveled recruits before any badge. No badge-based obedience limits.
- In `src/pokemon.c` the Gen 3 level table is labeled Ruby/Sapphire/Emerald. Use the repository's `tools/learnset_helpers/porymoves_files/frlg.json` LevelMoves and TMMoves as the FireRed reference. Compare all 151 entries, generate only necessary corrections through the existing data pipeline and map TM01–50 and HM01–07 to FireRed moves. Use the same tables for generation, level prompts, compatibility and summary. Exclude tutors, eggs, later moves and cross-version compatibility unions. Verify Normal Clefable, type-based physical Shadow Ball and special Bite.
- Whitelist the 151 original Kanto species by explicit IDs and forms. Enforce this in offers, opponents, evolutions, item use and any move or ability that can introduce outside content. Suppress later branches such as Crobat and Steelix. Never rely on a numeric species cutoff alone.
- Build a reviewed minimum-level table shared by all generators. Use level prerequisites through the entire chain, including pre-trade stages, and explicit minimums for stones, trades and special cases. Treat a base form as available from 5, including Snorlax. Use the earliest legal precursor plus the required method for non-level evolutions. This models the run's acquisition rules independently of wild route levels. Charmeleon starts at 16, Charizard at 36, and Charmander remains possible at 30. Validate **after** applying level offsets. Filter first and sample from nonempty pools with bounded fallbacks.
- Exclude Mewtwo, the three birds and Mew from ordinary rosters. Only the scripted finale can use the birds and Mewtwo. Only player offers can include Mew. Draw three distinct eligible species per offer. On a Mew draw flip one fair coin. On rejection redraw that slot excluding Mew and earlier picks. Keep offers stable while inspecting them. Repeat species across visits are allowed.
- For each recruit sample up to four distinct level moves learned by its current level, weighting recent moves more heavily. Include a damaging move when available. Preserve legitimate limited pools such as Magikarp's. Never fill gaps with TMs. Use the same level legality for opponents, prioritizing reliable damage, matching types and coverage for stronger teams. Allow compatible FireRed machines for competitive finale sets. Validate stone evolutions with sparse learnsets against legal pre-evolution history before using inherited moves.
- Use native creation and random nature/IV generation. Make one unbiased 1-in-1024 decision per generated Pokémon on both sides, including bosses. Force the resulting shiny state through native fields so normal rolls cannot independently become shiny. Disable extra rerolls. For shinies set six 31 IVs, choose a compatible nature from a reviewed species role table using Gen 3 damage types, preserve OT and recalculate stats. Test the displayed sprite and saved state.
- At six members, allow leaving the lab with no change. Otherwise preview and confirm a permanent replacement before touching the party. Return the old held item to the bag first, abort safely if it cannot fit. Replace the slot directly, never send anything to storage. Initialize the recruit with the current EV bank and full HP.

## 5. Progression contract

**Proposed curve.** Target level 70 on entry to fight 100 for a Medium Fast starter without optional levels. Before that fight there are 76 standard wins and 23 major wins, counting 96–99 as major. Each major win advances the reference by one level. Each standard win advances it by 42/76 of a level. This distributes 65 levels across 99 wins.

For entry to floor f let b = min(19, floor((f−1)/5)) + max(0, f−96), and s = f−1−b. Use the following integer table generated offline. Interpolate between native Medium Fast thresholds to retain fractional progress across a full-level award.

```text
units = 76 × (5 + b) + 42 × s
L, r = divmod(units, 76)
X(f) = XP[L] + floor(r × (XP[L+1] − XP[L]) / 76)
award(f) = X(f+1) − X(f)
```

Use a terminal threshold of XP[71] for the final payout only. Entry levels for floors 1, 5, 25, 50, 75, 95, 96, 97, 98, 99 and 100 are 5, 7, 20, 36, 52, 65, 66, 67, 68, 69 and 70. The total through 99 is 343,000 − 125 = **342,875 XP**. Recruits after f start at L for f+1 using their own growth table. Give every member identical raw XP up to the native cap. A boss awards one **reference** level, so individual growth rates still matter. Bonus levels never accelerate enemy scaling.

**Victory pipeline**, one callback at a time:

1. Fully restore the whole party using the Pokémon Center routine, including fainted members, status and PP. Verify recovery before any progression.
2. Credit the encounter EV stat to a shared bank, initially +4 for a standard victory and +8 for a major victory. Clamp to configured Gen 3 per-stat and total limits. Copy the absolute bank to every member and recalculate stats. Block independent EV sources including EV-changing rewards.
3. Apply the XP delta to all members in party order. Step through every crossed threshold, reuse the native move-learning, replacement, cancellation and evolution UI, and resume from the correct slot and level. Recheck evolved species before later prompts. Preserve full health through stat changes. Reuse the out-of-battle Rare Candy pathway for optional +2 levels, processing two single gains without consuming inventory. Cap at 100 and show the actual gain.
4. Pay once, set any badge flag and deliver guaranteed drops. Resolve inventory overflow with a make-room prompt before advancing. Then process any scheduled choice and enter preparation or results. Guard deferred callbacks against repeat grants.

## 6. Encounter director

**Standard fights.** From `src/data/trainers_frlg.party` curate single-battle identities with exact name, class, gender, music and picture. Exclude bosses, paired trainers and placeholders. Derive each archetype's families from its original teams, then explicitly expand to matching Kanto families. Roll uniformly over archetypes on every standard floor, then uniformly over identities in that group. Never weight by class population or progress. Keep trainer identity independent of the generated party.

| Initial archetype | Eligible themes or families | EV |
|---|---|---|
| Bug Catcher | Bug types only | Speed |
| Hiker (miner) | Rock, Ground, Fighting including Golem, Rhydon and Machamp | Defense |
| Lass | Clefairy, Jigglypuff, Oddish, Nidoran, Pidgey | HP |
| Scientist | Magnemite, Voltorb, Grimer, Koffing | Sp. Atk |
| Team Rocket | Rattata, Ekans, Zubat, Koffing, Sandshrew | Attack |
| Cooltrainer | Balanced Kanto families with coverage | Sp. Def |
| Biker | Poison specialists including Grimer and Koffing | Attack |
| Swimmer | Water types | Speed |
| Psychic | Abra, Drowzee, Slowpoke, Exeggcute | Sp. Atk |
| Bird Keeper | Flying types | Speed |
| Black Belt | Fighting types | Attack |
| Fisherman | Water families including Magikarp and Goldeen | HP |

Require a nonempty pool and one EV stat for each enabled archetype at every level. Use family diversity first, allow repeats in narrow pools. Use these initial tuning values, then adjust from playtests.

| Entry level | Standard count | Shuffled boss count |
|---|---|---|
| 5–12 | 2 | 3 |
| 13–25 | 2–3 | 3–4 |
| 26–40 | 3–4 | 4–5 |
| 41–54 | 3–5 | 5 |
| 55–70 | 4–6 | 5–6 |

Roll count uniformly. At the minimum of a variable range use L, the strongest legal stages and highest-scored legal moves. For each extra slot allow one more level of downward variance, capped at L−2 and floored at 5. Otherwise weight the highest legal stage at 80%, with lower stages sharing the balance. Choose level before stage. Bosses favor their strongest legal team at L to L+2 with the ace at the upper end. No opposing trainer gets usable items. Standard held slots are empty. Roll a useful berry on 15% of eligible boss slots. Keep player healing and held effects functional.

**Shuffled bosses.** Fisher–Yates shuffle the following 19 distinct IDs once per run. Store the permutation. Use index f/5−1 on multiples of five through 95. Names in the pool column identify families or themes, with the strongest legal form used for signature slots. When a specialty lacks early options, use listed precursors or repeat a legal family. Never force an underlevel evolution. Use the existing Ghost graphic for the Marowak introduction only. Present fixed creature bosses with existing species graphics and text, without adding a trainer portrait or permitting capture.

| Boss | Roster direction | EV | Guaranteed grant |
|---|---|---|---|
| Brock | Onix, Geodude, Vulpix, Zubat | Defense | TM39 Rock Tomb |
| Misty | Staryu, Psyduck, Goldeen | Speed | TM03 Water Pulse |
| Lt. Surge | Pikachu, Voltorb, Magnemite | Attack | TM34 Shock Wave |
| Erika | Oddish, Bellsprout, Tangela | Sp. Def | TM19 Giga Drain |
| Koga | Koffing, Grimer, Venonat, Zubat | Speed | TM06 Toxic |
| Sabrina | Abra, Drowzee, Mr. Mime, Slowpoke | Sp. Atk | TM04 Calm Mind |
| Blaine | Growlithe, Ponyta, Vulpix, Magmar | Sp. Atk | TM38 Fire Blast |
| Giovanni · Hideout | Onix, Rhyhorn, Kangaskhan, Meowth/Persian | HP | Scaled heal |
| Giovanni · Silph Co. | Nidoran lines, Rhyhorn, Koffing, Persian | Attack | Scaled heal |
| Giovanni · Viridian | Rhyhorn, Diglett, Nidoqueen and Nidoking lines | Defense | TM26 Earthquake |
| Blue · S.S. Anne | Pidgey, Rattata, Abra, starter | Speed | Scaled heal |
| Blue · Silph Co. | Pidgey, Growlithe, Exeggcute, Gyarados line, Abra, starter | Sp. Atk | Scaled heal |
| Lorelei | Seel, Shellder, Slowpoke, Jynx, Lapras | Sp. Def | HM03 Surf |
| Bruno | Onix, Hitmonlee, Hitmonchan, Machop | Attack | HM04 Strength |
| Agatha | Gastly, Zubat, Ekans, Koffing | Sp. Def | HM05 Flash |
| Lance | Dratini, Magikarp line, Aerodactyl, Charmander | Attack | HM02 Fly |
| Karate Master Koichi | Hitmonlee, Hitmonchan, Machop, Mankey | Attack | TM31 Brick Break |
| Snorlax | Only Snorlax, including repeats | HP | Leftovers and Poké Flute |
| Marowak Ghost | Cubone and Gastly early, Marowak with Gastly, Haunter and Gengar late | Defense | Max Revive |

Use one seeded rival starter branch across all Blue variants. Check against the corresponding FireRed party records and avoid duplicate starter coverage. Scale heals by entry level, Hyper Potion below 30, Max Potion at 30–49, Full Restore at 50+. Grant the eight gym badges by leader identity in any order. Use native Gen 3 flag mapping for stat effects (Brock Attack, Surge Speed, Koga Defense, Blaine both special stats). The other four badges grant their TMs and badge credit without inventing extra boosts.

| Floor | Fixed opponent and roster | EV | Grant |
|---|---|---|---|
| 96 | Male Cooltrainer, five fully evolved, physical offense with coverage | Attack | Revive |
| 97 | Female Cooltrainer, five fully evolved, special offense with defensive coverage | Sp. Def | Revive, then normal four-way choice |
| 98 | Articuno, Zapdos and Moltres exactly once each | Sp. Atk | Full Restore |
| 99 | Champion Blue, six from the matching original champion party, rescaled | Speed | Full Restore |
| 100 | Mewtwo alone, initially L+2 | Sp. Atk | Master Ball, then victory |

Treat the finale as consecutive bosses with the normal healing, preparation, preview and save between them. Measure solo Mewtwo's difficulty against a healed party of six. Tune legal moves, level within the boss band and existing AI settings before considering any change in design.

## 7. Choices and economy

After each scheduled choice, consume the opportunity once. Preview before confirming a branch. Exiting a confirmed Mart visit or skipping a full-party lab offer consumes that visit. Backing out of an unconfirmed selection does not.

- **Pokémon** returns to the lab for one trio at the upcoming floor's L. Apply the bank including the just-finished encounter.
- **Item** shows three distinct, useful FireRed held items or berries. Build an explicit allowlist including Leftovers, type boosters, Quick Claw, Lum, Sitrus and status cures. Exclude mail, EV modifiers, progression multipliers, key items and unusable effects. Grant one.
- **Level up** targets one eligible member for two level gains. Disable if all are capped.
- **Poké Mart** opens the existing `CeruleanCity_Mart_Frlg` shop automatically. Use existing buy and quantity UI, categorized stock and Exit to preparation. Expose all 50 FireRed TMs, single-use, plus reusable awarded HMs through the TM Case. Supply any required case or pouch flags at run start. Stock Fire, Water, Thunder, Leaf, Moon and Sun Stones, Rare Candy and the existing `ITEM_LINKING_CORD` as the explicit trade exception. Verify Kadabra, Machoke, Graveler and Haunter in `src/data/pokemon/species_info/gen_1_families.h`. Restrict resulting forms to Kanto. Ensure HM users can manage their four moves without overworld services.

**Initial balance proposal.** Start at zero. Pay 200 + 10 × floor, doubled for major fights. No duplicate stock payout. Price in Pokédollars using a single table for display and debit.

| Stock | Price |
|---|---:|
| Full Heal / Hyper Potion / Max Potion | 400 / 800 / 1,200 |
| Full Restore / Revive / Max Revive | 1,800 / 1,500 / 3,000 |
| Stone / Linking Cord / Rare Candy | 2,500 / 2,500 / 4,000 |
| Utility / regular / premium TM | 2,000 / 3,500 / 6,000 |

Only the six listed medicines are purchasable. No sale or buyback loop. With no spending, floor 2 yields 430, floor 7 yields 1,930 and floor 97 yields 82,560. The first visit can fund a Full Heal. Later visits permit substantial investment while 24 regular TMs alone cost 84,000. Test mixed purchases and free boss drops before locking prices.

## 8. Delivery sequence and release gates

| Order | Implement and demonstrate | Exit criterion |
|---|---|---|
| 1 | FireRed build, rules profile and Tower proof from §1 | One real battle passes every interface check including loss |
| 2 | State machine, native saves, fixed draft, preparation, victory and terminal flow | Reset before and after battle, resume exactly once, lose and start fresh |
| 3 | FireRed data, legal generator, opening picks, six-slot replacement, XP and EV pipeline | A five-fight run exercises a fainted member, move choice, evolution, boss grant and checkpoint |
| 4 | Choice menus, Mart, equipment, badges, trainer pools and tuning | Play ten floors and exercise each choice through deterministic fixtures |
| 5 | All shuffled and fixed bosses, variant identities, ending | Complete a seeded 100-floor run and verify the next run resets |
| 6 | Balance, hardware limits, reproducible build and player guide | Clean checkout builds, test suite and emulator checks pass, artifacts reviewed |

**Automated checks.** Use the repository's test harness with `make BUILD=firered check` and focused host-side table checks. Run only the new game's acceptance suite for sign-off. Exercise every archetype and boss at every reachable tier, including each shuffled boss at floors 5 and 95. Validate 76 standard fights, 24 major fights, 20 choices, 19 unique shuffled IDs, correct previews and no post-100 launch. Sweep seeded offers and boundary RNG values for Mew, shinies, evolution thresholds and duplicates. Validate every species, move, item, trainer reference and boss grant against local data. Assert exact XP sums, monotonically increasing entries, faster and slower growth, capped stats, late recruit EV equality, all six party slots and no double awards.

**Emulator checks.** Test power loss during save, reset from every menu and a battle, interrupted reward prompts, full bag, held-item replacement, cancelled evolution, duplicate TM/HM grants, a loss on 100 and a win on 100. Verify no field control or storage escape. Check long names, screen clipping, sprite palettes, party order, PP, held item consumption, sound transitions, memory usage and repeated menu entry across a full run. Play several seeds for early Snorlax, Dragon specialists, low-damage drafts, shop scarcity and the finale. Adjust tables within the stated rules. Record actual results in the change summary.

**Deliverables at implementation time.** Add a fail-fast `build_kanto.sh` using the repo toolchain and FireRed build, with a clean-build option and an explicit check for a newly produced, nonempty `pokefirered.gba`. Keep saves and generated binaries out of Git. Provide the playable local ROM and `GAMEPLAY.md` covering the loop, controls, saves, calculations, examples, encounter and reward tables, and the region descriptor blueprint. Review the diff for accidental generated assets or engine edits, then commit and push to `origin/battle_frontier_regions`. Do not add unrelated development guides.

## Hoenn implementation sequence

Use this numbering for Hoenn. Preserve Kanto and Johto, build the ROM, test all three regions, and push a resumable checkpoint after each step. Phases 5.1 through 5.6 are complete.

| Phase | Scope |
|---|---|
| 5.1 | Region selection and save architecture, seeded bosses and double slots |
| 5.2 | Emerald Pokédex, recruitment eligibility, power curves, natures and encounter thresholds |
| 5.3 | Generation III abilities and level-up, machine, egg and tutor move pools |
| 5.4 | Player evolutions, evolution items, boss wins and Nincada's faint branch |
| 5.5 | Native double battles, previews, party checks and singles fallback |
| 5.6 | Regular trainers, family weights, paired leads, identities and payouts |
| 5.7 | Twenty randomized bosses, scaled teams, signature moves, rewards and exact post-boss recruits |
| 5.8 | Six-fight finale, including the four Deoxys forms, weather doubles, level 100 Rayquaza and Hall of Fame |
| 5.9 | Wild encounters and roaming Latios or Latias, including repeat sightings, final recruitment and save replay |
| 5.10 | Regional presentation and economy integration. Apply the approved maps, battle backgrounds, portraits and music. Verify shop, TM and tutor access. |
| 5.11 | Full seeded runs, save and reload tests, region isolation, balance checks and playable Hoenn launch |
| 6 | Design and implement Hoenn special encounters in tested batches, then finish balance and presentation |

Use the local Hoenn Assets Phase 3 and Phase 4 inventories for the approved assignments. For Courtney, request the supplied portrait when implementing the admin pair and use the existing female Magma Grunt portrait if unavailable.
