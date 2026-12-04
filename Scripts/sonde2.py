import unreal
o=[]
o.append('MatOpt '+str([x for x in dir(unreal.InterchangeMaterialImportOption) if x.isupper()]))
p=unreal.load_asset('/Interchange/Pipelines/DefaultAssetsPipeline')
mp=p.get_editor_property('mesh_pipeline')
v=mp.get_editor_property('combine_static_meshes_behavior'); o.append('combine '+str(type(v))+' '+str(v)+' '+str([x for x in dir(type(v)) if x.isupper()]))
o.append('matimport cur '+str(p.get_editor_property('material_pipeline').get_editor_property('material_import')))
o.append('import_lods? '+str(p.get_editor_property('common_meshes_properties').get_editor_property('import_lods')))
o.append('ovp type '+str(type(unreal.ImportAssetParameters().override_pipelines)))
o.append('import_asset doc '+str(unreal.InterchangeManager.import_asset.__doc__)[:800])
open(r'C:\dev\Casa\Scripts\sonde_out.txt','w').write('\n'.join(o))
