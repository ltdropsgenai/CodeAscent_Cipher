# MetaHuman codebreaker — setup & wiring

This is the "see him move through the space" piece: a photoreal human you drive as
`BP_Codebreaker`, who wakes on the floor, looks around, walks to clues, and works the door.

Target look (from our concept): a man, late 30s, short dark hair, unshaven, rumpled olive
military undershirt and dark trousers — worn, disoriented, real.

## 1. Create the MetaHuman

- Open **MetaHuman** (in-editor MetaHuman plugin / MetaHuman Creator, free). Start from a
  preset close to the concept and sculpt: mid-30s–40s, lean, short dark hair, stubble,
  tired eyes.
- Wardrobe: pick the closest default top/bottom, then re-tint the shirt olive and grime it
  up with a material overlay (sweat/dirt), or swap to a Fab "military t-shirt" asset later.
- Download to the project via **Quixel Bridge → MetaHumans** at your target quality
  (use **Medium/Low LODs** for mobile; the top cinematic LOD is desktop-only).

## 2. Make it the player pawn

- Create `BP_Codebreaker` **parented to `CipherCharacter`** (C++), or reparent your existing
  MetaHuman BP's skeletal mesh into a CipherCharacter-derived BP.
- Set the MetaHuman **Body** skeletal mesh as the Character's `Mesh`, aligned to the capsule
  (feet at capsule bottom, facing +X).
- Assign it as `DefaultPawnClass` on `BP_CipherGameMode`.
- Create the Enhanced Input assets and assign them on `BP_Codebreaker`:
  - `IMC_Default` (mapping context), `IA_Move` (Axis2D), `IA_Look` (Axis2D),
    `IA_Interact` (Digital). On mobile the virtual joysticks (already enabled in
    `DefaultInput.ini`) feed Move/Look; a tap button feeds Interact.

## 3. Animation

MetaHumans use the **UE5 Manny/Quinn skeleton**, so the huge library of free UE5 locomotion
retargets straight on.

- **Locomotion**: grab the free **Lyra** or **Game Animation Sample** locomotion set (Fab),
  retarget via **IK Retargeter** to the MetaHuman body. Wire an **Anim Blueprint**:
  idle ↔ walk blendspace driven by speed. `bOrientRotationToMovement` (already set in
  `CipherCharacter`) turns him to face travel.
- **Set-piece anims** for the beats you care about:
  - *Wake / get up from floor* → play on level start (the opening).
  - *Look around* → the "look" beat.
  - *Examine / crouch-inspect* → montage triggered from `AClueActor::Interact`
    (add a `BlueprintImplementableEvent` call or play a montage in `OnExamined`).
  - *Try door / enter code* → montage on door focus.
  Sources: Mixamo (retarget to Manny), MetaHuman Animator, or hand-key in Sequencer for the
  wake-up.

## 4. The wake-up, in engine (replaces the AI video)

Instead of a pre-rendered clip: on `L_Airlock` BeginPlay, run a short **Level Sequence** —
camera on the floor, the MetaHuman plays the get-up montage, stands, the camera settles into
gameplay third-person, then possess the pawn. Now the wake-up is *the actual character in
the actual room*, and it never desyncs from play.

## 5. Mobile budget (keep it shippable)

- Use MetaHuman **Medium/Low LODs**; disable strand hair (use cards/mesh hair) on mobile.
- One character on screen, so this is affordable — the room + Lumen is your bigger cost.
- Test on a real device early (M6) and dial LODs/scalability there.

Order: get locomotion retargeted and walking first (that alone is the thing you've been
asking to see), then layer the wake-up sequence, then the examine/door montages.
