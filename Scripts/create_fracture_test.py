"""Run once with Unreal's PythonScript commandlet, with the interactive editor closed.
Only creates the named ROF assets; refuses to replace an existing map.
"""
import unreal

MAP = '/Game/RealOrFake/Maps/L_Fracture_Test'
assert not unreal.EditorAssetLibrary.does_asset_exist(MAP), 'Refusing to replace existing test map'
assets = unreal.AssetToolsHelpers.get_asset_tools()
actors = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
levels = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)

def blueprint(name, parent):
    path = '/Game/RealOrFake/Blueprints/' + name
    if unreal.EditorAssetLibrary.does_asset_exist(path):
        return unreal.load_asset(path)
    factory = unreal.BlueprintFactory()
    factory.set_editor_property('parent_class', unreal.load_class(None, parent))
    bp = assets.create_asset(name, '/Game/RealOrFake/Blueprints', unreal.Blueprint, factory)
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    unreal.EditorAssetLibrary.save_loaded_asset(bp)
    return bp

pawn_bp = blueprint('BP_ROFThirdPersonCharacter', '/Script/RealOrFake.ROFThirdPersonCharacter')
mode_bp = blueprint('BP_ROFFractureGameMode', '/Script/RealOrFake.ROFFractureGameMode')
mode_class = mode_bp.generated_class()
unreal.get_default_object(mode_class).set_editor_property('default_pawn_class', pawn_bp.generated_class())
unreal.BlueprintEditorLibrary.compile_blueprint(mode_bp)
unreal.EditorAssetLibrary.save_loaded_asset(mode_bp)

assert levels.new_level(MAP), 'Could not create new level'
cube = unreal.load_asset('/Engine/BasicShapes/Cube')

def box(name, location, scale):
    actor = actors.spawn_actor_from_class(unreal.StaticMeshActor, unreal.Vector(*location))
    actor.set_actor_label(name)
    actor.set_folder_path('Fracture/Geometry')
    actor.static_mesh_component.set_static_mesh(cube)
    actor.static_mesh_component.set_collision_profile_name('BlockAll')
    actor.set_actor_scale3d(unreal.Vector(*scale))
    return actor

box('ROF_ArenaFloor', (0,0,-25), (24,18,.5))
for name, loc, scale in [
    ('North',(0,925,200),(25,.5,4)), ('South',(0,-925,200),(25,.5,4)),
    ('East',(1225,0,200),(.5,18,4)), ('West',(-1225,0,200),(.5,18,4))]:
    box('ROF_Boundary_'+name,loc,scale)
for i, (x,y) in enumerate([(400,450),(800,-400),(-650,500),(150,-650)]):
    box('ROF_FracturePillar_'+str(i),(x,y,150),(1.2,1.2,3))
box('ROF_BackdropPlatform',(850,550,40),(4,3,.8))

start = actors.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(-550,0,100), unreal.Rotator(0,0,0))
start.set_actor_label('ROF_FracturePlayerStart')
return_device = actors.spawn_actor_from_class(unreal.load_class(None,'/Script/RealOrFake.ROFPortal'), unreal.Vector(-350,0,115))
return_device.set_actor_label('ROF_ReturnToOffice')
return_device.set_editor_property('return_to_office', True)
return_device.set_editor_property('destination', unreal.load_asset('/Game/RealOrFake/Maps/L_Office_Prototype'))

for i, (loc, color) in enumerate([((0,0,330),(110,90,170)),((750,0,300),(100,130,160)),((-750,0,300),(100,130,160))]):
    light = actors.spawn_actor_from_class(unreal.PointLight, unreal.Vector(*loc))
    light.set_actor_label('ROF_ArenaLight_'+str(i))
    comp = light.point_light_component
    comp.set_mobility(unreal.ComponentMobility.MOVABLE)
    comp.set_intensity(10000)
    comp.set_attenuation_radius(1900)
    comp.set_light_color(unreal.LinearColor(color[0]/255,color[1]/255,color[2]/255,1))

world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
world.get_world_settings().set_editor_property('default_game_mode', mode_bp.generated_class())
assert levels.save_current_level(), 'Map save failed'
unreal.log('ROF_FRACTURE_MAP_CREATED: ' + MAP)

