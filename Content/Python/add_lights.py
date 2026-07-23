# CIPHER — add fluorescent tube lighting (cool white rect lights shining down).
# Run in the OPEN L_Airlock level:  Tools > Execute Python Script...  select this file.
# No ceiling yet, so the sky still fills the room while we dial the tubes in.

import unreal

EAS = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)


def tube(loc, label):
    rot = unreal.Rotator()
    rot.pitch = -90.0  # emit straight down onto the room
    a = EAS.spawn_actor_from_class(unreal.RectLight, unreal.Vector(*loc), rot)
    if not a:
        return None
    a.set_actor_label(label)
    comp = a.get_component_by_class(unreal.RectLightComponent)
    if comp:
        try:
            comp.set_editor_property("intensity_units", unreal.LightUnits.LUMENS)
        except Exception as e:
            unreal.log_warning("units: %s" % e)
        try:
            comp.set_intensity(6000.0)
        except Exception as e:
            unreal.log_warning("intensity: %s" % e)
        try:
            comp.set_light_color(unreal.LinearColor(0.78, 0.87, 1.0))  # cool white
        except Exception as e:
            unreal.log_warning("color: %s" % e)
        for prop, val in (("source_width", 260.0), ("source_height", 22.0), ("attenuation_radius", 1400.0)):
            try:
                comp.set_editor_property(prop, val)
            except Exception as e:
                unreal.log_warning("%s: %s" % (prop, e))
    return a


for i, y in enumerate((-400.0, 0.0, 400.0)):
    tube((0.0, y, 330.0), "Tube_%d" % (i + 1))

unreal.log("CIPHER: 3 fluorescent tube lights added.")
