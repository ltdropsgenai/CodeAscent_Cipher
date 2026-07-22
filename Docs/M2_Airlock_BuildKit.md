# M2 — Photoreal Airlock build kit

Goal: turn the greybox Airlock into a real, navigable, photoreal room you walk through —
the thing Expo could never do. Visual target: the AI concept we made (`airlock.png`) —
Cold War signals bunker, riveted steel, concrete, fluorescent light, a duty-roster board,
reel-to-reel deck on a metal desk, a transmitter rack, gray lockers, a blast door with a
glowing amber keypad. Use that image as your reference board; you're matching its mood and
props, not tracing it.

Everything below is free with Unreal (Fab / Quixel Megascans, all under the Unreal EULA).

## 0. Before you place anything

- Enable **Bridge** (Fab plugin) in the editor. Sign in; Megascans downloads land in
  `Content/Megascans`.
- Turn on **Lumen** (already set in `DefaultEngine.ini`) so you get GI + reflections for
  free — that's 80% of the "photoreal" read on these materials.
- Work in a level saved as `Content/CIPHER/Maps/L_Airlock`. Keep the `build_cipher.py`
  greybox as a placement guide, then delete the placeholder cubes as you replace them.

## 1. Shell (walls / floor / ceiling)

The room is a box ≈ 6m × 5m × 3.2m. Build it from modular pieces or BSP+Megascans
materials:

| Element | Megascans / Fab search | Notes |
|---|---|---|
| Floor | "Concrete Floor" surface (e.g. Damaged Concrete) | Tile a plane; add a puddle decal or two |
| Walls | "Painted Metal Wall Panel" + "Riveted Steel" surfaces | Mix a concrete lower half + steel upper, like the ref |
| Ceiling | "Industrial Concrete" surface | Low, oppressive |
| Trim / rivets | "Industrial Rivet" / "Bolt" decals | Sell the seams |
| Pipes | Megascans "Industrial Pipe" meshes | Run them along the ceiling |

Tip: a **Master Material** with parameters (base color tint, roughness, wetness) reused
across surfaces keeps it cohesive and mobile-cheap.

## 2. Hero props (these ARE the clues — match the greybox transforms)

`build_cipher.py` placed the clue actors at these locations. Replace each `Clue_*`
actor's placeholder mesh with the matching prop (select the ClueActor → set its Mesh),
or park the prop at the same transform and keep the ClueActor as an invisible trigger.

| ClueId | Prop | Where to find it | World loc (cm) from the script |
|---|---|---|---|
| `clipboard` | Duty-roster board + hanging clipboards | Fab "clipboard" / "notice board"; roster = a decal/texture you author | (350, -120, 130) on the back wall |
| `recorder` | Reel-to-reel tape deck on a metal desk | Fab "reel to reel" / "vintage tape recorder"; desk = Megascans "metal desk" | (420, 40, 95) |
| `rack` | Tall transmitter/equipment rack | Fab "server rack" / "radio rack", retextured; add emissive dials | (500, 260, 130) |
| `locker` | Gray steel lockers w/ falcon patch decal | Fab "metal locker"; patch = decal | (500, 470, 130) |
| door (`DoorActor`) | Riveted blast door + amber keypad | Fab "vault door" / "blast door"; keypad = small mesh + emissive | (-40, -360, 110) |

Add a subtle **emissive amber** to the keypad and a couple of rack dials — that warm
accent against the cold blue is the whole palette.

## 3. Lighting (the photoreal multiplier)

- **1 Rect Light** per fluorescent tube (cool white ~6500K), low intensity, long thin
  shape. Two tubes, like the ref.
- **1 warm Point/Spot** near the desk lamp / keypad (~2700K) for the amber pop.
- A **Sky Light** set to a dim interior ambient (or a captured cubemap) so Lumen has
  something to bounce.
- **Exponential Height Fog** at low density = the damp, volumetric haze.
- Post Process Volume: slight blue-teal tint, film grain, vignette, a touch of bloom on
  the emissives. This is where it starts to look like the concept image.

## 4. Navigation

- Drop a **NavMeshBoundsVolume** over the floor (you don't strictly need it for player
  movement, but you will for any future AI/pathing).
- Make sure the walls/props have collision so the codebreaker can't walk through them.
- Set the `PlayerStart` where the wake-up ends (near the floor center), facing the room.

## 5. Sanity pass

- Play. Walk to each clue — the prompt should appear when you're close and facing it
  (tune `InteractRange` / `FacingDotMin` on `BP_Codebreaker` if it feels off).
- Frame it in a few spots and compare to `airlock.png`. Adjust light temperature/intensity
  until the *mood* matches; you don't need pixel parity.

## 6. Then repeat, faster

Switchboard and Crypto reuse the same shell/material/lighting kit — only the hero props
change (jackfield + operator desk; cipher machine + wheel + safe). Once the Airlock kit
exists, each new room is an afternoon, not a rebuild.

When you've got the Airlock standing, send me a screenshot — I'll help you push the
lighting and post toward the concept, and we'll move to the MetaHuman (see
`MetaHuman_Setup.md`) so you actually see him walk it.
