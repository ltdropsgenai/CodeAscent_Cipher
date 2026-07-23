# CIPHER — add four walls around the play area (no ceiling yet, so sky light still
# lights the room while we work). Run in the OPEN L_Airlock level:
#   Tools > Execute Python Script...  select this file.
# Then apply a Megascans material to the walls. Delete/re-run safe: it just adds actors.

import unreal

EAS = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
CUBE = unreal.load_asset("/Engine/BasicShapes/Cube")  # 100cm cube


def box(loc, scale, label):
    a = EAS.spawn_actor_from_object(CUBE, unreal.Vector(*loc))
    if a:
        a.set_actor_scale3d(unreal.Vector(*scale))
        a.set_actor_label(label)
    return a


# A 16m x 16m room, 3.5m tall, 20cm-thick walls, centered on the origin so it
# comfortably contains the clue cubes and the door.
box((0.0,  800.0, 175.0), (16.0, 0.2, 3.5), "Wall_Back")
box((0.0, -800.0, 175.0), (16.0, 0.2, 3.5), "Wall_Front")
box((-800.0, 0.0, 175.0), (0.2, 16.0, 3.5), "Wall_Left")
box((800.0,  0.0, 175.0), (0.2, 16.0, 3.5), "Wall_Right")

unreal.log("CIPHER: 4 walls added (no ceiling). Now apply a wall material.")
