# UMG widget specs — turning the loop into a game

The C++ already fires the right events at the right moments; these widgets are the visible
side of them. Build each as a `WidgetBlueprint`, then create/add-to-viewport from the BP
event noted. Colors: bg `#0B0F11`, panel `#12181B`, amber `#E8A23D`, bright amber
`#FFC15A`, green `#4CC38A`, text `#E6ECEA`.

## 1. WBP_ClueReader — the examine panel

Fired by: `AClueActor::OnExamined(FCipherClueRow Clue)` → create this widget, pass the row.

Layout: a centered dark card (max width ~640) over a dimmed backdrop.
- **Title** (`Clue.Title`) — amber, bold, ~24pt.
- Thin divider rule.
- **Body** (`Clue.Body`) — text block, 16pt, generous line height.
- **Fragment reveal**: a small labelled row "RECOVERED" + one tile per character of
  `Clue.Fragment` (amber-bordered squares). This is the payoff beat — animate the tiles
  in with a quick scale/fade.
- **Close** button → remove widget.

## 2. WBP_Keypad — the anagram lock (the heart of it)

Fired by: `ADoorActor::OnOpenKeypad(FString AvailableLetters, FText Hint)`.

Two rows:
- **Answer slots** — N empty boxes (N = password length; you can pass it or infer from the
  hint). Tapping a filled tile in the tray moves it here; tapping a slot returns it.
- **Letter tray** — one draggable/tappable tile per character in `AvailableLetters`
  (these are the fragments you've gathered). Shuffle button to re-randomize the tray.

Buttons:
- **Release / Submit** → call `DoorActor->SubmitPassword(ArrangedString)`.
  - returns true → the door's `OnOpened` fires (play the mechanical open + corridor); close
    the widget.
  - returns false → `OnWrong` fires; shake the slots, play the "bolts don't move" line.
- **Hint** line shows `Hint` (the lock hint).

Notes:
- Empty is fine: opening it with zero letters is the intended "you need a passcode" beat —
  the slots show empty, the hint teaches the goal, you close and go find clues.
- Enforce nothing about *which* letters — the challenge is the arrangement. `SubmitPassword`
  already checks `arranged == password`.

## 3. WBP_HUD — persistent overlay

Add to viewport on BeginPlay (PlayerController or Character BP).
- **Objective** (top-left): the room's lock hint, e.g. "Find the station's callsign — 6
  letters." Bind to `UCipherProgress::GetRoomRow().LockHint`.
- **Interaction prompt** (center-bottom): driven by
  `ACipherCharacter::OnFocusChanged(Actor, Prompt, FocusType)` — show `Prompt` ("Examine" /
  "Try the door") when Focused is valid, hide when None. Style clue vs door differently
  using `FocusType`.
- **Decrypts** (top-right): a ◆ count. Bind to `UCipherProgress::OnDecryptsChanged`. A
  "Signal sweep" button → `UCipherProgress::DecryptSweep()`.
- **Findings** (optional): a tray listing solved clue titles + their fragments. Populate
  from `UCipherProgress::OnClueSolved`.

## 4. WBP_GuidedIntro — the opening beats (Airlock only)

You wanted: on your feet → look around → try the door → learn it needs a passcode → then
clues surface. Recreate it here:
- On room start (Airlock), suppress clue prompts and show a banner sequence:
  "You drag yourself upright…" → (after a beat, or on first move) → "Get out. Try the
  door." with the door outlined.
- First door examine opens `WBP_Keypad` empty (the passcode beat) → on close, un-suppress
  clues and flash "Something on the wall catches your eye."
- Implement the suppression by only calling `RevealClue(anchor)` after that first door
  interaction (or gate prompts in the HUD on a `bIntroComplete` bool on the GameMode).

The strings for all of the above are in `Docs/Localization_Guide.md` in EN/ES/FR.

## 5. WBP_Cinematic host (later, M4)

`ACipherGameMode::OnRoomSolvedCinematic(NextLevel, bIsFinal)` → play the corridor Level
Sequence (or the reveal Sequence if `bIsFinal`), then call
`GameMode->TravelToNextRoom(NextLevel)` (or show the reveal UI). Keep it a thin host; the
motion lives in Sequencer, not the widget.

Build order that feels good fastest: **HUD prompt → ClueReader → Keypad → GuidedIntro**.
After those four, the greybox already plays like a game.
