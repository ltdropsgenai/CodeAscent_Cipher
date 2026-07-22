# CIPHER — editor scaffolding helper.
# Run inside Unreal:  (menu) Tools > Execute Python Script...  select this file,
# OR in the Output Log's Cmd (set to "Python"):  exec(open(r"<path>/build_cipher.py").read())
#
# What it does in the CURRENTLY OPEN level:
#   - drops a PlayerStart, a directional light, a sky light and a floor if missing
#   - spawns AClueActor for each clue of the chosen room, with ClueId set
#   - spawns one ADoorActor
# It uses the C++ classes from the CIPHER module. Placeholders use engine cube/plane
# meshes so it runs before your photoreal art exists — you then swap the mesh on each
# actor for the real prop (or re-parent them under your environment).
#
# NOTE: DataTable import (the two CSVs in /Data) is a one-time manual step — see README.

import unreal

# ---- choose which room to lay out ----
ROOM = "airlock"  # "airlock" | "switchboard" | "crypto"

# clue id -> world location (cm). Tune to your environment; these are a sane spread.
LAYOUTS = {
    "airlock": {
        "clues": {
            "clipboard": (350, -120, 130),
            "recorder":  (420, 40, 95),
            "rack":      (500, 260, 130),
            "locker":    (500, 470, 130),
        },
        "door": (-40, -360, 110),
        "start": (0, 0, 90),
    },
    "switchboard": {
        "clues": {
            "log":       (-380, 120, 110),
            "jackfield": (0, 360, 140),
            "headset":   (300, 120, 95),
            "nameplate": (420, -140, 130),
        },
        "door": (500, 0, 110),
        "start": (0, -260, 90),
    },
    "crypto": {
        "clues": {
            "codebook":  (150, -160, 95),
            "wheel":     (60, -60, 100),
            "machine":   (240, 40, 100),
            "safe":      (520, 260, 120),
        },
        "door": (-40, 320, 110),
        "start": (0, -320, 90),
    },
}

EAS = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)


def _load(path):
    return unreal.load_class(None, path)


def spawn(cls_path, loc, label):
    cls = _load(cls_path)
    if not cls:
        unreal.log_error("Class not found: %s (compile the CIPHER C++ module first)" % cls_path)
        return None
    actor = EAS.spawn_actor_from_class(cls, unreal.Vector(*loc), unreal.Rotator(0, 0, 0))
    if actor:
        actor.set_actor_label(label)
    return actor


def ensure_basics():
    # floor
    floor = EAS.spawn_actor_from_object(
        unreal.load_asset("/Engine/BasicShapes/Plane"), unreal.Vector(0, 0, 0)
    )
    if floor:
        floor.set_actor_label("Floor")
        floor.set_actor_scale3d(unreal.Vector(30, 30, 1))
    # lights
    spawn("/Script/Engine.DirectionalLight", (0, 0, 600), "Sun")
    spawn("/Script/Engine.SkyLight", (0, 0, 400), "SkyLight")
    # player start
    ps = spawn("/Script/Engine.PlayerStart", LAYOUTS[ROOM]["start"], "PlayerStart")
    return ps


def build():
    unreal.log("CIPHER: building room '%s'..." % ROOM)
    ensure_basics()
    L = LAYOUTS[ROOM]
    for clue_id, loc in L["clues"].items():
        a = spawn("/Script/CIPHER.ClueActor", loc, "Clue_%s" % clue_id)
        if a:
            a.set_editor_property("ClueId", unreal.Name(clue_id))
    d = spawn("/Script/CIPHER.DoorActor", L["door"], "Door")
    unreal.log("CIPHER: done. Set the GameMode (BP_CipherGameMode) in World Settings, "
               "assign the DataTables on it, then Play.")


build()
