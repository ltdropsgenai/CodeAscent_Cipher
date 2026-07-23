# CIPHER — seal the room with a ceiling (blocks the sky so only the tubes light it).
# Run in the OPEN L_Airlock level:  Tools > Execute Python Script...  select this file.

import unreal

EAS = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
CUBE = unreal.load_asset("/Engine/BasicShapes/Cube")

c = EAS.spawn_actor_from_object(CUBE, unreal.Vector(0.0, 0.0, 350.0))
if c:
    c.set_actor_scale3d(unreal.Vector(16.0, 16.0, 0.2))  # 16m x 16m lid
    c.set_actor_label("Ceiling")

unreal.log("CIPHER: ceiling added. Only the tubes light the room now.")
