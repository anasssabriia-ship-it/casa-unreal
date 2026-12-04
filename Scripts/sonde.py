import unreal
out=[]
out.append('version '+unreal.SystemLibrary.get_engine_version())
p=unreal.load_asset('/Interchange/Pipelines/DefaultAssetsPipeline')
out.append('pipeline '+str(p))
for nom in ['mesh_pipeline','material_pipeline','texture_pipeline','common_meshes_properties','common_skeletal_meshes_and_animations_properties']:
    try:
        sp=p.get_editor_property(nom); out.append(nom+' '+str(type(sp)))
        out.append('   '+', '.join(x for x in dir(sp) if not x.startswith('_'))[:3000])
    except Exception as e: out.append(nom+' ERR '+str(e))
out.append('enum mat '+str([x for x in dir(unreal) if 'MaterialImport' in x]))
out.append('ImportAssetParameters '+', '.join(x for x in dir(unreal.ImportAssetParameters()) if not x.startswith('_')))
out.append('LES '+str([x for x in dir(unreal.LevelEditorSubsystem) if 'level' in x.lower()]))
open(r'C:\dev\Casa\Scripts\sonde_out.txt','w').write('\n'.join(out))
