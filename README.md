# CIPHER — Unreal Engine project (Season 1: Dead Air)

This is the ground-up rebuild of CIPHER in **Unreal Engine 5.5** — the move we made
so the game can be what you actually described: photoreal rooms you *navigate*, with
real depth, walking the codebreaker from one clue to the next. Expo/React Native
couldn't do photoreal navigable 3D; Unreal is built for it and ships to the App Store
and Play Store.

## What's in this folder (and what isn't)

This is the **code + data skeleton** — the systems, wired and ready — authored as text
so it lives in version control and I can build it for you. The **art** (3D
environments, the MetaHuman codebreaker, animations, materials) is created inside the
Unreal Editor on your machine, following the roadmap below. Binary `.uasset`/`.umap`
files can't be authored as text, so they're not here yet — the editor Python helper
(`Content/Python/build_cipher.py`) scaffolds a playable greybox room for you on first
run.

```
CIPHER.uproject            project file (UE 5.5)
Config/                    engine/game/input settings (mobile, Lumen, Enhanced Input)
Source/CIPHER/             the C++ gameplay module:
  CipherTypes.h              clue/room data structs (DataTable rows)
  CipherProgress.*           breadcrumb reveal, fragments, anagram check, Decrypts, save
  InteractableInterface.h    "walk up and examine" contract
  ClueActor.*                a physical clue in the room
  DoorActor.*                the locked blast door + keypad submit
  CipherCharacter.*          third-person codebreaker, mobile controls, focus/interact
  CipherGameMode.*           wires it together, room-to-room travel
  CipherSaveGame.*           persisted progress
Data/                      CIPHER_Clues.csv, CIPHER_Rooms.csv (the authored content)
Content/Python/            build_cipher.py — greybox level scaffolder
```

## Honest heads-up before you start

I build and test the Expo web target inside my sandbox, but I **cannot run the Unreal
Editor here** — Unreal is a desktop engine. So treat this as a strong starting project,
not a pre-verified binary:

- You'll **Generate Project Files** and **Compile** on your machine (normal for handed-over
  UE source). If a class name or include needs a nudge for your exact 5.5.x, that's
  expected — tell me the compiler error and I'll fix it precisely.
- The gameplay logic (breadcrumb chain, non-consecutive fragments, anagram gate,
  Decrypts, save, room travel) is complete in C++. The presentation hooks
  (`OnExamined`, `OnOpenKeypad`, `OnRoomSolvedCinematic`, `OnFocusChanged`, …) are
  `BlueprintImplementableEvent`s you flesh out in Blueprint/UMG — that's where the clue
  reader, the keypad/anagram widget, and the corridor cutscene live.

## First run (≈15 minutes)

1. **Install UE 5.5** (Epic Games Launcher). On Windows install **Visual Studio 2022**
   with the "Game development with C++" workload; on macOS install **Xcode**.
2. Right-click `CIPHER.uproject` → **Generate Visual Studio project files**.
3. Open the generated solution and **Build** (Development Editor), or just double-click
   `CIPHER.uproject` and let it compile when prompted.
4. In the editor, import the data:
   - Drag `Data/CIPHER_Clues.csv` into the Content Browser → choose **DataTable** →
     row type **CipherClueRow** → name it `DT_Clues`.
   - Same for `Data/CIPHER_Rooms.csv` → row type **CipherRoomRow** → `DT_Rooms`.
5. Make a GameMode Blueprint: right-click → Blueprint Class → parent
   **CipherGameMode** → `BP_CipherGameMode`. Open it and assign **DT_Clues** and
   **DT_Rooms** to `ClueTable` / `RoomTable`.
6. Set it as the project GameMode: **Project Settings → Maps & Modes → Default GameMode
   = BP_CipherGameMode**.
7. Make a character Blueprint parented to **CipherCharacter** (`BP_Codebreaker`), then
   create Enhanced Input assets (`IMC_Default`, `IA_Move`, `IA_Look`, `IA_Interact`) and
   assign them on the BP. Set `BP_Codebreaker` as `DefaultPawnClass` on `BP_CipherGameMode`.
8. Open a new empty level, run **`Content/Python/build_cipher.py`** (Tools → Execute
   Python Script) to greybox the Airlock. Save it as `Content/CIPHER/Maps/L_Airlock`.
9. **Play.** You walk the codebreaker up to a glowing clue, press Interact, collect a
   fragment, breadcrumb to the next, then the door → arrange the letters → it opens.

At this point the *loop* is real and playable in greybox. Everything after is making it
beautiful.

## Roadmap to the photoreal, navigable game

**M1 — Playable greybox (this scaffold).** Navigate, examine, breadcrumb, anagram,
door, room-to-room travel, save. Ugly but true to the design.

**M2 — Photoreal environments (the thing you actually want).** Three real 3D rooms you
move through. Options, best first:
- **Quixel Megascans + kit-bash** (free with UE): assemble the bunker from photoreal
  scanned concrete, steel, pipes, props. Full real-time depth, walkable, mobile-viable.
- **Photogrammetry / Gaussian splatting** if you want a specific real space captured
  1:1 (RealityScan → mesh, or a splat plugin). Highest realism, heavier.
- The AI room images we already made become **reference/matte backdrops** and set-dressing
  targets, not the playable geometry.

**M3 — The codebreaker.** A **MetaHuman** (free, photoreal) as the character, retargeted
onto `BP_Codebreaker`. Locomotion + "wake on the floor / examine / try door" animations
(MetaHuman Animator, Mixamo retarget, or Lyra locomotion). This is where "see him stand
up, look around, walk to clues" becomes real, in engine, under player control.

**M4 — Cinematics.** Wake-up, the corridor walk between rooms, and the "IT WAS YOU"
reveal as **Level Sequences** (Sequencer) triggered from `OnRoomSolvedCinematic` — real
camera moves through the real space, not a video clip. Each corridor is its own sequence
so they're genuinely different and continuous, and the door opens on real hinges.

**M5 — UI & polish.** UMG for the clue reader, the keypad/anagram tray (tiles you drag),
the Decrypts HUD, findings tray. Localization pass (below). Audio, haptics, post.

**M6 — Ship.** iOS (Xcode, provisioning) and Android (Android Studio SDK/NDK) packaging,
store metadata, TestFlight/internal testing.

## Localization (EN / ES / FR)

Clue/room text are `FText` in the DataTables, so they flow through Unreal's localization
pipeline. In **Tools → Localization Dashboard**: add `es` and `fr` cultures, gather text,
translate (or import our existing strings — I can regenerate them as PO files), compile.
The CSVs here carry the English source.

## How the systems map to the design we built

- **Non-consecutive, scrambled fragments** → `FCipherClueRow.Fragment` (e.g. FALCON =
  CN, O, AL, F), gathered order never spells the answer.
- **Breadcrumb chain** → `PointsToId`; examining a clue surfaces the next.
- **Decoys** → `bIsDecoy` (nameplate TS, safe EK) — gathered but excluded from the tray.
- **Anagram gate** → `UCipherProgress::CheckPassword` (arranged == password).
- **Decrypts economy** → `SpendDecrypts` / `DecryptSweep`.
- **Three rooms, escalating** → `DT_Rooms` (FALCON → ORACLE → HALCYON), `crypto` is final
  → triggers the reveal instead of travel.

Tell me your next move — I'd suggest getting M1 compiling and playing on your machine
first (send me any build error verbatim), then I'll help you kit-bash the first photoreal
room in M2.
