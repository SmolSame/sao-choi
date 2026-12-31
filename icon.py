import numpy as np
from PIL import Image
a=np.load('../ra/xanh.npz')['arrow'][3].astype(float); al=a[...,3:]; a[...,:3]=np.where(al>0,a[...,:3]*255/np.maximum(al,1),0); i=Image.fromarray(a.clip(0,255).astype('uint8'),'RGBA'); i=i.crop((10,10,86,86)).resize((256,256),Image.LANCZOS)
i.save('sao-choi.ico',sizes=[(z,z) for z in(16,20,24,32,40,48,64,256)])
