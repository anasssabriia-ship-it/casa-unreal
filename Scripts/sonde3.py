import unreal
o=[]
sm=unreal.load_asset('/Game/Casa/ReperesTraites/SM_000_mosquee_hassan2')
o.append(str(sm))
if sm:
    for i,s in enumerate(sm.get_editor_property('static_materials')[:6]):
        o.append('%d %s %s'%(i,s.get_editor_property('material_slot_name'),s.get_editor_property('material_interface')))
mi=unreal.load_asset('/Game/Casa/Materiaux/M_s0vz3x'); o.append('mi '+str(mi)+' parent '+str(mi and mi.get_editor_property('parent')))
for nom in ['M_sm8yfe']:
    m=unreal.load_asset('/Game/Casa/Materiaux/'+nom)
    if m: o.append(nom+' tex '+str(unreal.MaterialEditingLibrary.get_material_instance_texture_parameter_value(m,'BaseColorTex')))
open(r'C:\dev\Casa\Scripts\sonde_out.txt','w').write('\n'.join(o))
