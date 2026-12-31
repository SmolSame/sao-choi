# python3 build-sao-choi.py <thư mục ra> [hình cần dựng lại...]: Bibata trắng viền xanh + sao chổi bay quanh chuột (Bibata của ful1e5, GPL-3.0)
import sys,os,io,re,math,subprocess,importlib.util,multiprocessing,shutil
import numpy as np
from functools import lru_cache
from concurrent.futures import ProcessPoolExecutor
from PIL import Image,ImageFilter
OUT=sys.argv[1] if __name__=='__main__' else None; CHI=sys.argv[2:] if __name__=='__main__' else []; sys.argv=['x','-20','/x']
sp=importlib.util.spec_from_file_location('nh',os.path.join(os.path.dirname(os.path.abspath(__file__)),'build-ngan-ha.py')); m=importlib.util.module_from_spec(sp); sp.loader.exec_module(m)
bs=m.bs; m.K=.72; R=384; P2=2*math.pi
yy,xx=((np.mgrid[0:R,0:R]+.5)*256/R).astype('f4')
C=lambda h:(np.array(bs.hexa(h))/255.).astype('f4')
def anh(s):   # svg -> premultiplied float
    p=subprocess.run(['rsvg-convert','-w',str(R),'-h',str(R)],input=s.encode(),capture_output=True,check=True).stdout
    a=np.asarray(Image.open(io.BytesIO(p)).convert('RGBA'),float)/255; a=a.astype('f4'); a[...,:3]*=a[...,3:]; return a
def len_(d,c,al): al=np.clip(al,0,1)[...,None]; d[...,:3]=np.asarray(c,'f4')*al+d[...,:3]*(1-al); d[...,3:]=al+d[...,3:]*(1-al)
def chong(d,l): d[...]=l+d*(1-l[...,3:])
MOC=[(0,'#FFFFFF'),(.10,'#C9F6FF'),(.26,'#29CDFF'),(.52,'#2563FF'),(.78,'#6A4DFF'),(1,'#A06BFF')]
def mau(k): return np.stack([np.interp(k,[a for a,_ in MOC],[C(c)[i] for _,c in MOC]) for i in range(3)],-1).astype('f4')
rng=np.random.default_rng(7); BUI=[(rng.uniform(0,1),rng.normal(0,1),rng.uniform(1.3,2.9),rng.uniform(0,1),int(rng.integers(1,3))) for _ in range(34)]
class Quy:
    def __init__(s,cx,cy,a,b,ng):
        s.a,s.b,s.cx,s.cy=a,b,cx,cy; s.ca,s.sa=math.cos(math.radians(ng)),math.sin(math.radians(ng))
        X,Y=xx-cx,yy-cy; u=X*s.ca+Y*s.sa; v=-X*s.sa+Y*s.ca; s.th=np.arctan2(v/b,u/a); r=np.hypot(u/a,v/b); g=np.hypot(u/a**2,v/b**2)/np.maximum(r,1e-3)
        s.d=(r-1)/np.maximum(g,1e-4); s.truoc=np.sin(s.th)>=0
    def diem(s,t,o=0): x,y=(s.a+o)*math.cos(t),(s.b+o)*math.sin(t); return s.cx+x*s.ca-y*s.sa,s.cy+x*s.sa+y*s.ca
def choi(q,dau,dai,w0,f,co=1.):
    """trả (lớp sau, lớp trước): đuôi sáng + bụi + đầu sao"""
    sau,trc=np.zeros((R,R,4),'f4'),np.zeros((R,R,4),'f4'); k=((dau-q.th)%P2)/dai; c=k<=1; kk=np.clip(k,0,1)
    xa=.80+.20*np.sin(q.th)                                       # xa thì nhỏ và mờ hơn
    w=w0*xa*(.30+.95*np.clip(kk/.22,0,1)**.7)*(1-kk)**.62+.35      # nhọn ở đầu, phình ra rồi vuốt nhỏ
    v=q.d/w; tan=(1-kk)**.85*c*(.35+.65*xa)
    soi=.5+.5*np.sin(v*5.2+4*np.sin(kk*9)+kk*13); soi2=.5+.5*np.sin(v*9.5-kk*21)      # sợi khí trong đuôi
    than=np.exp(-np.abs(v*.92)**2.6); hal=np.exp(-(q.d/(w*1.25+2.4))**2); loi=np.exp(-(q.d/(w*.34+.5))**2)
    for L,mask in((sau,~q.truoc),(trc,q.truoc)):
        n=mask*c
        len_(L,C('#1236C9'),hal*tan**.8*.80*n); len_(L,mau(kk),than*tan**.75*(.78+.30*soi)*n)
        len_(L,mau(np.clip(kk*.55,0,1)),than*tan*soi2*.45*(kk>.03)*n); len_(L,(1,1,1),loi*np.clip(1-kk*1.5,0,1)*.95*n)
    def o_(x,y,r): e=R/256; a,b=int(max(0,(x-r)*e)),int(max(0,(y-r)*e)); return slice(b,int(max(b,min(R,(y+r)*e+1)))),slice(a,int(max(a,min(R,(x+r)*e+1))))
    def cham(L,x,y,r,cl,al): c_=o_(x,y,r*2.6); len_(L[c_],cl,np.exp(-((xx[c_]-x)**2+(yy[c_]-y)**2)/(r*r))*al)   # chỉ vẽ vùng quanh hạt
    for k0,o,r,ph,n in BUI:                                        # bụi rơi lại, trôi ra xa dần
        kb=(k0+f*n)%1; t=dau-dai*kb*.96; L=trc if math.sin(t)>=0 else sau; x,y=q.diem(t,o*w0*(.35+1.5*kb)); al=math.sin(math.pi*min(1,kb*1.02))**.7*(.55+.45*math.sin(P2*(f*3+ph)))
        cham(L,x,y,r*1.9*co,C('#1C4BE8'),al*.55); cham(L,x,y,r*co,(1,1,1) if ph<.6 else C('#8FEBFF'),al)
    L=trc if math.sin(dau)>=0 else sau; z=(.82+.18*math.sin(dau))*co; x,y=q.diem(dau)
    cham(L,x,y,21*z,C('#2F7BFF'),.50); cham(L,x,y,13*z,C('#5FE0FF'),.75)
    sang=1+.10*math.sin(P2*f*3); X,Y=(xx-x)/z,(yy-y)/z             # tia 4 cánh mềm + lõi vàng trắng
    def tia(l,b): return np.exp(-(np.abs(X)/l+(np.abs(Y)/b))**1.15*2.1)+np.exp(-(np.abs(Y)/l+(np.abs(X)/b))**1.15*2.1)
    len_(L,C('#F2A900'),tia(25*sang,4.6)*1.25); len_(L,C('#FFE27A'),tia(20*sang,3.2)*1.2); cham(L,x,y,9*z,C('#FFD23A'),1.); cham(L,x,y,5.6*z,(1,1,.96),1.)
    return sau,trc
HO='<defs><radialGradient id="ho"><stop offset="0" stop-color="#16248A"/><stop offset=".45" stop-color="#050828"/><stop offset=".72" stop-color="#0A1350"/><stop offset=".85" stop-color="#2F6BFF"/><stop offset="1" stop-color="#C08BFF"/></radialGradient></defs><circle cx="128" cy="128" r="56" fill="url(#ho)" stroke="#fff" stroke-width="5"/>'
@lru_cache(None)
def hinh(n): return anh(m.W(HO+''.join(f'<circle cx="{128+r*math.cos(t):.1f}" cy="{128+r*math.sin(t):.1f}" r="{z}" fill="#fff" opacity=".8"/>' for r,t,z in((22,1,1.8),(34,2.3,1.4),(30,4.1,2),(17,5.2,1.4),(37,.2,1.6),(38,3.3,1.3)))+m.sao(128,128,27,'#FFFFFF',m.CYAN,3) if n=='wait' else m.hinh('left_ptr' if n=='left_ptr_watch' else n)))
@lru_cache(None)
def quy(n):
    if n=='wait': return Quy(128,128,98,30,-46)
    if n in('hand1','hand2'): return Quy(132,150,86,25,-16)
    return Quy(128-.69*16,120-.72*16,80,22,-46)   # bay ngang giữa thân, chừa chỗ khuyết ở đuôi
CD={'left_ptr':(90,33),'hand1':(90,33),'hand2':(90,33),'left_ptr_watch':(60,20),'wait':(90,18)}
def khung(n,f,g=1.):   # g: phóng sao chổi cho cỡ nhỏ dễ thấy
    q=quy(n); h=hinh(n); t=P2*(f+.02); D=np.zeros((R,R,4),'f4')
    cc=[choi(q,t,2.7,9*g,f,.88*g),choi(q,t+math.pi,2.7,9*g,f,.88*g)] if n=='left_ptr_watch' else [choi(q,t,4.4,10*g,f,g)]
    for s,_ in cc: chong(D,s)
    chong(D,h)
    for _,r in cc:    # bóng đổ mềm lên thân
        b=np.asarray(Image.fromarray((np.clip(np.roll(r[...,3],(9,4),(0,1)),0,1)*255).astype('uint8')).filter(ImageFilter.GaussianBlur(5)),float)/255; len_(D,C('#0A1F86'),b*h[...,3]*.24)
    for _,r in cc: chong(D,r)
    return D
def co(D,sizes):
    im=[Image.fromarray(np.clip(D[...,i],0,1).astype('float32')) for i in range(4)]; o={}
    for z in sizes:
        a=np.stack([np.asarray(c.resize((z,z),Image.LANCZOS)) for c in im],-1); a=np.clip(a*255,0,255).round().astype('uint8'); a[...,:3]=np.minimum(a[...,:3],a[...,3:]); o[z]=a
    return o
def mot(q):
    n,f,s=q; a=[z for z in s if z<=48]; b=[z for z in s if z>48]; o=co(khung(n,f,1.32),a) if a else {}
    if b: o.update(co(khung(n,f),b))
    return o
def tinh(n):
    meta=open(f'{m.SRC}/{n}/meta.hl').read(); hx,hy=[float(re.search(k+r'\s*=\s*([\d.]+)',meta)[1])*256 for k in('hotspot_x','hotspot_y')]
    if n in('left_ptr','left_ptr_watch'): hx,hy=m.bien('left_ptr',54,17)
    elif n!='wait': hx,hy=m.bien(n,hx,hy)
    return n,hx/256,hy/256,CD.get(n,(1,0))[1],None if n in CD else [co(hinh(n),bs.SIZES)],meta
if __name__=='__main__':
    ten=os.path.basename(OUT.rstrip('/')); bs.OUT=OUT
    if not CHI: shutil.copytree(f'{bs.BIB}/cursors',f'{OUT}/cursors',symlinks=True); os.makedirs(f'{OUT}/hyprcursors')
    with ProcessPoolExecutor(8,mp_context=multiprocessing.get_context('fork')) as ex:
        dong={n:ex.map(mot,[(n,i/N,bs.SIZES) for i in range(N)],chunksize=5) for n,(N,_) in CD.items() if not CHI or n in CHI}
        for q in ex.map(tinh,CHI or sorted(os.listdir(m.SRC))):
            q=list(q); q[4]=q[4] or list(dong[q[0]]); bs.ghi(q)
    open(f'{OUT}/manifest.hl','w').write(f'name = {ten}\ndescription = Bibata + sao choi (GPL-3.0)\nversion = 1.0\ncursors_directory = hyprcursors\n')
    open(f'{OUT}/index.theme','w').write(f'[Icon Theme]\nName={ten}\nComment=Bibata đổi màu + sao chổi (Bibata của ful1e5, GPL-3.0)\nInherits=Bibata-Modern-Ice\n')
