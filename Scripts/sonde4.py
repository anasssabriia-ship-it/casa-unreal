import unreal
o=[str(unreal.IKRetargetBatchOperation.duplicate_and_retarget.__doc__)[:1500]]
o.append(', '.join(x for x in dir(unreal.IKRetargeterController) if not x.startswith('_')))
open(r'C:\dev\Casa\Scripts\sonde_out.txt','w').write('\n'.join(o))
