# Fractured Worlds — Game Design & Development Brief

**Status:** Working design draft. Confirm scope and decisions with the developer before implementation.  
**Audience:** Solo developer and coding assistant working in VS Code  
**Working title:** Fractured Worlds (provisional; availability not checked)  
**Team:** One developer learning game development and modern C++ with coaching  
**Engine:** Godot 4 on an M1 MacBook Pro, with gameplay authored in C++ via GDExtension. See the [C++ project guide](CPP_PROJECT_GUIDE.md).  
**Target:** Mobile-first. The first shared build runs from a free browser link without a player account. iPhone and iPad are the first native app targets. Android is a later option.  
**Budget:** Free tooling and playtesting. A native App Store release is a later decision.

> Build a small, memorable adventure before building a large online world.

## 1. Vision

Create a stylized fantasy exploration action RPG that captures the childhood feeling of Lineage II and AVABEL Online: discovering unfamiliar places, developing a meaningful character identity, learning useful skills, finding memorable equipment and eventually sharing adventures with other players.

Unlike a conventional MMORPG, the world explores real human problems through fictional civilizations, environmental storytelling and gameplay consequences. It should be entertaining as an RPG even for players who do not engage deeply with its themes.

**Player fantasy:** I am an adventurer entering forgotten worlds, uncovering their histories, mastering my abilities and leaving a meaningful mark on the places I visit.

**Long-term format:** A persistent-character RPG with optional 1–4 player cooperative expeditions and a social settlement. The first deliverable is a self-contained single-player adventure with local progress. A shared browser build uses the internet to load the game. Gameplay and progress require no game server. A traditional massively multiplayer open world is not an initial requirement.

### Inspirations (not assets or IP to copy)

| Reference | Design lesson |
|---|---|
| Lineage II | Distinct races and class traditions, rare equipment, social identity, atmosphere |
| AVABEL Online | Mobile action combat, accessible controls, central town and segmented exploration |
| World of Warcraft | Environmental storytelling, exploration, complementary party roles |
| Order & Chaos Online | Mobile fantasy RPG accessibility |
| ATLYSS | Small-scale 3D RPG with optional cooperative play |
| Tunic / Death's Door | Controlled camera, compact handcrafted environments and visual discovery |
| Papers, Please / Frostpunk | Communicate difficult themes through choices and consequences |

All game names, characters, lore, assets, audio and UI used in production must be original or properly licensed. Do not extract assets from commercial games.

## 2. Non-negotiable design principles

1. Fun first: movement, combat and exploration must work independently of the story's message.
2. Every race/culture has a historical reason to exist; no culture is inherently good or evil.
3. Every class has a purpose, philosophy, strengths and trade-offs.
4. Every skill creates a meaningful tactical or exploration decision; avoid redundant damage buttons.
5. Every region contains a mystery, a recognizable landmark and a reason to return.
6. Reward curiosity, knowledge and experimentation as well as combat power.
7. Use consequences and believable characters rather than moral scores or lectures.
8. No pay-to-win: real money never buys combat power, XP, drop rates, paid upgrade protection or tradeable premium currency.
9. The game must be enjoyable with zero other players online.
10. Prefer reusable systems, modest content and finished experiences over feature count.

## 3. World and narrative

### Premise

Ancient civilizations discovered a magical energy called Essence. It powered medicine, industry, machinery and magic. Their competing uses of it ultimately fractured the world into separate realms. Forgotten gates are now reopening. Adventurers gather at a frontier settlement called Haven and travel through the gates to investigate lost civilizations.

The player is not a chosen savior. They are an explorer who becomes stronger and more knowledgeable through discoveries and decisions.

The origin of the fracture is deliberately unresolved. Reveal clues gradually rather than explaining everything in an opening cinematic.

### Long-term regions (not prototype commitments)

| Realm | Theme | Potential gameplay expression |
|---|---|---|
| The Dying Forest | Environmental damage, livelihoods and resource scarcity | Mining, corrupted wildlife, restoration, competing needs |
| City of Eternal Light | Inequality and access to essential services | Explore infrastructure, understand competing factions |
| Forgotten Kingdom | Grief, loneliness and memory | Recover objects and memories, help spirits |
| Perfect Civilization | Automation, consciousness and identity | Investigate autonomous magical constructs |
| Land Without Borders | War, displacement and belonging | Discover historical evidence, help communities rebuild |

Only The Dying Forest is in scope now. Real-world analogies are fictional, not scientific or economic simulations. Avoid caricatures, false choices and equating fantasy species with real ethnic groups.

## 4. First adventure: The Dying Forest

A small settlement relies on mining Essence crystals, which are useful for medicine and income. The forest around it is deteriorating, creatures are becoming corrupted and ancient guardians are attacking travelers. Miners need livelihoods; guardians need the forest to survive. Neither group is uniformly malicious.

### Prototype storyline (proposed)

1. Arrive near a forest camp and meet a miner and a forest keeper.
2. Follow a trail, fight a corrupted enemy and discover an abandoned shrine.
3. Recover a clue showing that crystal extraction is connected to corruption.
4. Explore a short side path or use a skill to reveal a hidden cache.
5. Confront a corrupted guardian (one boss encounter).
6. Choose whether to redirect a small extraction channel toward restoration or keep it supplying the settlement's medicine stock.
7. See an immediate, local consequence: changed shrine effects, vegetation, NPC dialogue and/or enemy placement. Return to camp and receive an adventure summary.

Neither choice should be described as the universal right answer. The restoration route can reveal a spirit cache but temporarily reduce crystal supplies; the supply route can provide an equivalent-value resource reward while leaving visible corruption. A more nuanced alternative can be added only after the initial two outcomes work.

### Map design

One compact handcrafted map, approximately 2–5 minutes to traverse, with a camp, forest trail, shrine, hidden cache and boss clearing. Use modular dungeon pieces for ruins; the first boss clearing can be outdoors. No separate dungeon is required for the prototype.

### World Echoes (signature mechanic)

Revisit the same geography in different conditions. For the prototype, implement two authored presets: `CORRUPTED` and `RECOVERING`. A quest decision selects a preset; the preset controls designated visuals, encounter spawn sets and NPC dialogue. Do not build a full ecosystem simulator, dynamic economy or procedural terrain generator. Future chapters may use the same mechanism for memories, weather and other world states.

## 5. Gameplay

### Core loop

Prepare at camp → Explore → Fight or investigate → Discover loot/knowledge → Make a decision → Witness a world change → Return / upgrade / explore again.

### Controls and combat

- Landscape mobile layout: left virtual joystick, right basic attack, skill buttons, dodge and contextual interaction. Start with keyboard/mouse actions for development, then validate touch early.
- Fixed elevated perspective camera (approximately 45° downward); fixed yaw; no free camera rotation, jumping or platforming initially.
- Ground-plane movement, manual attacks, clear enemy telegraphs, readable hit feedback, simple soft targeting if needed.
- One player weapon, one basic attack, one dodge and two active skills in the first playable slice.
- Enemy attacks must have a readable windup and a recovery window. Damage, cooldowns, range and dodge timing should be tunable data, not scattered constants.
- Avoid mandatory grinding, autoplay and excessive UI currencies.

### First class: Warden

An order formed to protect travelers and displaced communities. Strength creates responsibility.

| Action | Combat function | Additional purpose |
|---|---|---|
| Basic sword attack | Reliable close-range damage | Core feedback loop |
| Shield Bash | Interrupt a telegraphed interruptible attack | Break a designated cracked barrier |
| Oathfire | Short-range magical attack or activation (choose a simple implementation) | Activate an ancestral shrine |
| Dodge | Avoid attacks with a timed movement window | Reposition around hazards |

The player should encounter a situation where each action is useful. All required objectives must remain reachable. Add more skills only when they serve distinct functions.

### Future class and ancestry design

Three proposed cultures: Dawnkeepers (gate protectors), Wildkin (nature-linked communities), Veilborn (survivors of a magical collapse). Three future disciplines: Warden (protection), Pathfinder (tracking/mobility), Mystic (magic/support). Ancestry should influence stories, appearance and situational techniques, not create mandatory statistical advantages. Start with one humanoid model and Warden; the other cultures and classes remain lore/design backlog.

### Progression

- Physical: a small amount of XP, equipment and skill mastery.
- Intellectual: discoveries, clues and knowledge recorded in a simple journal.
- Social: NPC trust/reputation in later versions.

Prototype: one meaningful equipment reward (e.g. Oathkeeper, whose timed defensive action grants a benefit), one simple upgrade or XP milestone, and a clue/quest record. No randomized affix system, crafting, skill tree or large inventory yet. A basic equipment slot and reward UI are sufficient.

## 6. Visual direction and assets

**Decision:** Real 3D models and environments, designed with 2D-like simplicity. Stylized low-poly fantasy, controlled perspective, atmospheric lighting, readable silhouettes and modest effects. No photorealism or huge world. Shared humanoid rigs and reusable animations where actually compatible.

### Asset packs already downloaded by the developer

Five KayKit 1.0 packs are present in `assets/`. Their bundled licenses identify the content as [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/), permit commercial use, and list crediting Kay Lousberg as optional.

| Local pack | Verified examples and proposed use |
|---|---|
| Adventurers | `Knight.glb` is a Warden candidate with a skin and 76 embedded clips, including `Idle`, `Running_A`, sword attacks, `Block`, and directional dodges. The pack includes `sword_1handed.gltf`, `shield_badge.gltf`, and Mage and Rogue models for NPCs. |
| Skeletons | `Skeleton_Minion.glb` and `Skeleton_Warrior.glb` are rigged and include idle, locomotion, and attack clips. They are candidates for the normal enemy and corrupted guardian. |
| Dungeon Remastered | `wall_cracked.gltf.glb` and `wall_broken.gltf.glb` can represent the Shield Bash barrier before and after it breaks. Modular floors, walls, torches, and `chest.glb` can furnish the shrine and cache. |
| Furniture Bits | `table_small.gltf`, chairs, stools, and bedding can furnish the camp. |
| Medieval Hexagon | `tree_single_A.gltf`, `tree_single_A_cut.gltf`, `rock_single_A.gltf`, `hex_grass.gltf`, and `tent.gltf` can supply a rough forest trail and camp. |

The local packs cover the first test room and provide placeholders for the forest without a purchase. The representative models checked have Godot import cache entries. Visual scale, animation playback, and weapon attachment still need an in-editor check.

Other optional sources: https://kenney.nl/assets (UI/props/audio), https://game-icons.net/ (icons, attribution typically required), https://freesound.org/ (check individual licenses). Prefer CC0 assets. Record each used pack's actual license and attribution in `THIRD_PARTY_ASSETS.md` and retain license files. Do not assume every download is commercially usable.

### Import rules

- Inspect project settings and the exact assets selected for a scene before moving anything. Keep the bundled licenses with the packs.
- Prefer GLB/glTF models where available. Import only relevant assets, not every source format or demo project.
- Keep imported assets separate from authored gameplay scenes. Wrap imported models in reusable scenes; avoid editing generated import data.
- Check scale, orientation, rig and animation names in the editor. Do not assume compatibility across packs.
- Use primitive collision shapes where appropriate; visuals do not define gameplay collision by default.
- Maintain consistent character proportions, colors, lighting and materials. Use custom effects/props sparingly to establish identity.

## 7. Technical architecture

### Engine and performance

Use Godot 4.8 as the starting editor version. Write movement, combat, and world-state behavior in C++ through GDExtension. Use Godot scenes, Resources, and controls for content, presentation, and tuning. Typed GDScript is optional for small presentation tasks. Start with the Compatibility renderer for mobile Safari and the shared demo. Verify the same scene on the iPhone 15 and iPad mini. Aim for stable 30 FPS as an initial target, with 60 FPS desirable. Measure on the actual devices before claiming either target. Avoid excessive dynamic shadows, transparent particles, and large numbers of active actors.

### Repository structure

Use the [C++ project guide](CPP_PROJECT_GUIDE.md) for the proposed structure and the [development walkthrough](DEVELOPMENT_WALKTHROUGH.md) for the steps you’ll follow. Keep imported assets separate from authored features. Add directories when a feature needs them.

### Godot building blocks

| Responsibility | Suggested implementation |
|---|---|
| Player/enemy movement | CharacterBody3D, CollisionShape3D |
| Visuals | Node3D wrapping imported model; AnimationPlayer, AnimationTree if needed |
| Camera | Camera3D following player using a stable fixed offset; SpringArm3D only if useful |
| Hit detection | Area3D hitboxes/hurtboxes, collision layers/masks, explicit attack windows |
| Enemy logic | Small state machine (idle, chase, windup, attack, recovery, dead); NavigationAgent3D only when needed |
| Skills/items | Typed custom Resource definitions where useful |
| Interactions | Area3D or ray-based selection with a contextual action |
| World state | Small explicit enum/preset and scene controller |
| UI | Control, CanvasLayer, touch controls; scale for landscape screens |
| Save | Versioned local state in `user://`, stable IDs, safe defaults |
| Repeated geometry | MultiMeshInstance3D if profiling warrants it |

### Separation of responsibilities

Keep player input, combat rules, visual animation, inventory/quest state and persistence distinguishable. Prefer straightforward composition and signals over a universal event bus, giant singleton or custom ECS. Use animation to communicate attack timing, but define gameplay damage windows explicitly and avoid duplicate hits. If networking is added, server-authoritative damage, loot and progression will be required; separation helps but does not eliminate future networking work.

### Save data (when needed)

Save a schema version, character progress, equipped item ID, quest stage, selected world-state preset and collected discovery IDs. Save at safe checkpoints; handle missing or invalid save files gracefully. No accounts, databases, cloud sync or multiplayer persistence for the prototype.

## 8. Scope contract

### First adventure: a 10–15 minute single-player vertical slice

| Feature | Maximum scope |
|---|---|
| Platform | Develop on macOS. Share by browser link and validate mobile Safari first. Test native builds on iPhone 15 and iPad mini using free Xcode signing. |
| Maps | 1 compact forest/camp/ruin scene |
| Player | 1 humanoid, 1 class, 1 weapon type |
| Actions | Basic attack, dodge, 2 active skills, interact |
| Enemies | 1 normal enemy archetype and 1 boss variant |
| NPCs | 2 short dialogue characters |
| Discoveries | 1 hidden cache and 1 story clue |
| Progression | 1 meaningful reward and simple milestone |
| World states | 2 presets with visible consequences |
| Story | 1 short quest, 1 decision, 2 outcomes |
| Multiplayer | None |
| Monetization | None |

### Later offline demo (only after validating the slice)

Expand to a small settlement, one region and one dungeon, 2–3 cultures/disciplines, roughly 8–12 active skills total, several enemy types and more equipment. These are aspirations, not required commitments. Test whether players voluntarily explore, return, experiment and care about the story before expanding.

### Explicitly out of scope

Online accounts, persistent public servers, guilds, auction houses, trading, PvP, castle sieges, mounts, housing, extensive crafting, procedural continents, full ecosystem simulation, voice acting, cinematic cutscenes, cosmetic storefronts, ads, subscriptions and live events. Do not scaffold these prematurely.

## 9. Implementation roadmap

Work in small independently testable changes. Dates are intentionally not promised; the developer decides pace.

| Milestone | Deliverable | Acceptance criteria |
|---|---|---|
| M0 — Audit and export proof | Inspect existing project and assets. Build the smallest possible C++ scene when authorized. | Confirm the extension method runs in the Mac editor and in mobile Safari. Check native iPhone signing and export as a separate milestone check. |
| M1 — Movement | Warden test room, camera, keyboard and touch input | Character moves relative to camera, stops correctly, and collides with an obstacle. The test room can be the first shared playable build once the developer approves publishing it. Add idle/run visuals when a usable rig is available. |
| M2 — Combat | Basic attack, dodge, enemy | Enemy telegraphs and attacks; hits apply once; cooldowns work; player can die/restart; no stuck states |
| M3 — Exploration | Compact map, interaction, clue/cache | Player navigates landmarks; finds optional cache; two skills have distinct uses; no required path softlocks |
| M4 — Story & Echoes | NPCs, quest, boss, two presets | Quest can finish via both decisions; visible consequence and reward; boss can be defeated; state persists if save is implemented |
| M5 — Mobile polish | Touch HUD, browser and native Apple builds, audio and feedback | Test on the physical iPhone and iPad. Check landscape layout, comfortable controls, readable UI, recorded performance, and a complete playthrough. |
| M6 — Playtest | A free browser link for a small external test group | Confirm the link plays without sign-in. Observe without coaching and prioritize fixes before expanding. |

The solo developer owns the implementation. Start with a test room and expand into The Dying Forest after movement and export are working. Reuse the available assets and tune one small encounter before adding more content.

## 10. Long-term online strategy

A shared settlement (eventually) and private 1–4 player adventure instances preserve social identity without needing a seamless MMO. Start with offline play, then test two-player synchronization in a small separate scene. If it works, extend to cooperative expeditions and authoritative online saves. Keep offline and online progression separate unless there is a secure migration policy. Never trust client-submitted currency, items or damage in an online economy.

Later evaluate Godot's high-level multiplayer APIs and hosting options against latency, mobile connectivity, reconnect behavior, operating cost, cheating and moderation. No networking framework or backend is selected yet. A social hub is optional, not a launch dependency. Local/online co-op design must avoid contradictory quest state: the host's world can determine the expedition state while guests retain appropriate rewards.

## 11. Business model

No pay-to-win, ever. Paid appearance-only armor, weapons, accessories and emotes are possible later; the most prestigious appearances should also be earnable through play. Do not make the best-looking armor exclusively purchasable. Premium game access or a free introductory chapter with paid full-game access are alternative models, not final decisions. Avoid ongoing live-service costs until player demand and operational capacity are demonstrated. No payment integration in the prototype.

## 12. Instructions for Codex / coding agents

Treat this document as a working draft. Confirm proposed features before implementation. The developer knows Python, JavaScript, and TypeScript and is new to C++. Use Python as the default comparison and JavaScript or TypeScript when either gives a clearer analogy. For each step, explain where to work, what to write, why the approach fits, its trade-offs, and how to verify it. The developer writes the code and asks for review, debugging, examples, or edits as needed.

- First inspect the repository, `project.godot`, existing scenes/scripts, local asset folders and engine version. Respect existing conventions and developer changes.
- If no project exists, propose/initiate a minimal Godot project only when working in the intended repository; do not overwrite an existing project or unrelated files.
- Read actual model and animation metadata before choosing file paths. Never invent imported resource names. If local assets are outside the workspace, ask for their location or use clearly labeled placeholders.
- Work only on the requested milestone, in small reviewable steps. Prefer Godot-native features and minimal dependencies. No paid services, external packages, downloads or destructive commands without approval.
- Before editing, explain the short plan and files affected. After editing, summarize files changed, how to run/test, results actually verified, and remaining blockers.
- Run available Godot headless/editor checks and relevant tests if the executable is accessible. Do not claim an editor, device or visual test was performed unless it was. Report manual checks the developer must perform.
- Keep gameplay tunables accessible through exported variables or Resources. Add comments for non-obvious behavior, not every line.
- Maintain `DEVELOPMENT_STATUS.md` with completed milestones, known issues, decisions and next small task. Update this design brief only with approved design changes.
- Avoid implementing features from the future backlog. Ask before changing major design decisions, adding dependencies, restructuring the project or expanding scope.
- Prioritize a running game over elaborate architecture. If a real asset is missing, a capsule or cube is acceptable until replaced.

## 13. First coached task

When the developer asks to start, follow M0 in the [development walkthrough](DEVELOPMENT_WALKTHROUGH.md). Begin with a workspace audit and a tiny scene that proves the same C++ method can run in Godot on the Mac and in Safari on the iPhone. A native on-device build can follow once free Apple signing is set up.

## 14. Open decisions and assumptions

- Working title, story names, cultures, abilities and exact chapter outcomes are proposals; developer may rename or revise.
- The Dying Forest, Warden, and World Echoes are the working concept. Plot, dialogue, and scope can evolve at a pace suitable for one developer.
- Select a free host after checking a Web export’s file sizes and Safari behavior. Determine the minimum iOS and iPadOS versions after checking the iPad mini generation and testing both devices. The timing of any native public release is open.
- Representative assets and bundled licenses have been checked locally. Confirm imported scale, rig compatibility where clips are reused, animation playback, and attachments in the editor.
- Commercial success, timeline, mobile performance and multiplayer scalability are unvalidated. Test each before committing further resources.

**Definition of success:** A player enjoys moving through a small fantasy world, discovers something they were not told to find, uses a meaningful ability, earns a memorable reward and sees a consequence of their choice. If that is fun, expand the world—not before.
