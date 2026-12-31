# python3 build-same.py <trang|xanh> <thư mục ra>: Bibata đổi màu theo theme + vòng xoay riêng (Bibata: GPL-3.0, ful1e5)
import os,sys,io,re,math,glob,struct,subprocess,shutil,zipfile
import numpy as np
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
H=os.path.dirname(os.path.abspath(__file__)); SRC=f'{H}/bibata-svg'; BIB=os.path.expanduser('~/.local/share/icons/Bibata-Modern-Ice')
KIEU,OUT=sys.argv[1:3]; SIZES=[16,20,24,28,32,36,40,48,64,72,96]; R=768; N=60; MS=20
ROYAL='#1238C8'; NAVY='#0A1F86'; CYAN='#19C8FF'; VANG='#FFC928'
if KIEU=='trang': THAN=('#FFFFFF','#FFFFFF','#CFE4FF'); VIEN=('#2A63FF',ROYAL,NAVY); NEN='#FFFFFF'; MEP=ROYAL; DAU,DUOI='#1546F0',CYAN; TRONG=ROYAL
else: THAN=('#22B8FF','#1F5CFF','#1233C4'); VIEN=('#FFFFFF','#FFFFFF','#E4EEFF'); NEN='#1238C8'; MEP='#FFFFFF'; DAU,DUOI='#FFFFFF','#28D0FF'; TRONG='#7FE3FF'
def grad(i,c): return f'<linearGradient id="{i}" gradientUnits="userSpaceOnUse" x1="40" y1="20" x2="200" y2="240"><stop offset="0" stop-color="{c[0]}"/><stop offset=".5" stop-color="{c[1]}"/><stop offset="1" stop-color="{c[2]}"/></linearGradient>'
DEFS='<defs>'+grad('than',THAN)+grad('vien',VIEN)+'</defs>'
MAU={'#FE0000':'#FF3557','#06B231':'#0FB8A6','#5F3BE4':'#5B57F5','#606060':'#1F7BFF','#179DD8':CYAN,'#F27400':VANG,'#96C865':CYAN,'#FDBE2A':CYAN,'#4FADDF':CYAN,'#F1613A':CYAN}
def doi(s):
    s=re.sub(r'\sfilter="url\([^"]*"','',s)
    for a,b in MAU.items(): s=re.sub(a,b,s,flags=re.I)
    s=re.sub('#FFFFFF','url(#than)',s,flags=re.I); s=re.sub('#000000','url(#vien)',s); s=s.replace('"black"','"url(#vien)"')
    return re.sub(r'(<svg[^>]*>)',lambda m:m[1]+DEFS,s,count=1)
def ve(s):
    p=subprocess.run(['rsvg-convert','-w',str(R),'-h',str(R)],input=s.encode(),capture_output=True,check=True).stdout
    im=Image.open(io.BytesIO(p)).convert('RGBa'); o={}
    for z in SIZES:
        a=np.asarray(Image.merge('RGBA',[c.resize((z,z),Image.LANCZOS) for c in im.split()])).copy(); a[...,:3]=np.minimum(a[...,:3],a[...,3:]); o[z]=a
    return o
hexa=lambda c:[int(c[i:i+2],16) for i in(1,3,5)]
def tron(a,b,t): return '#'+''.join(f'{round(x*(1-t)+y*t):02x}' for x,y in zip(hexa(a),hexa(b)))
def cung(cx,cy,r,a0,a1):   # độ, 0 = trên, theo chiều kim đồng hồ
    p=lambda a:(cx+r*math.sin(math.radians(a)),cy-r*math.cos(math.radians(a))); (x0,y0),(x1,y1)=p(a0),p(a1)
    return f'M{x0:.2f} {y0:.2f}A{r:.2f} {r:.2f} 0 {int(abs(a1-a0)>180)} 1 {x1:.2f} {y1:.2f}'
def xoay(cx,cy,ro,f,chitiet):
    """ro = bán kính ngoài; vệt sao chổi quay thuận, 3 đoạn trong quay ngược, chấm vàng dẫn đầu"""
    v=17; w=ro*(.30 if chitiet else .36); r=ro-v/2-w/2-1
    s=f'<circle cx="{cx}" cy="{cy}" r="{r:.2f}" fill="none" stroke="{MEP}" stroke-width="{w+2*v*.8:.2f}"/><circle cx="{cx}" cy="{cy}" r="{r:.2f}" fill="none" stroke="{NEN}" stroke-width="{w:.2f}"/>'
    dau=360*f+22*math.sin(2*math.pi*f); dai=215+55*math.sin(2*math.pi*f+1); K=72; b=w*.62
    for i in range(K):
        t=i/(K-1); a=dau-dai*(1-t)
        s+=f'<path d="{cung(cx,cy,r,a-.8,a+dai/K+.8)}" fill="none" stroke="{tron(NEN,tron(DUOI,DAU,t),min(1,t*1.6))}" stroke-width="{b*(.45+.55*t):.2f}"/>'
    q=math.radians(dau+dai/K); x,y=cx+r*math.sin(q),cy-r*math.cos(q)
    s+=f'<circle cx="{x:.2f}" cy="{y:.2f}" r="{w*.47:.2f}" fill="{VANG}" stroke="{MEP}" stroke-width="{5 if chitiet else 6}"/>'
    if chitiet:
        ri=r-w/2-v*.8-ro*.16; g=-180*f*2   # đối xứng 180 độ nên lặp liền mạch
        for mau,k in ((MEP,ro*.27),(CYAN if KIEU=='trang' else '#7FE3FF',ro*.13)):
            for j in range(2): s+=f'<path d="{cung(cx,cy,ri,g+j*180+25,g+j*180+125)}" fill="none" stroke="{mau if k<ro*.2 or KIEU=='trang' else NAVY}" stroke-width="{k:.2f}" stroke-linecap="round"/>'
    return s
W=lambda b:f'<svg xmlns="http://www.w3.org/2000/svg" width="256" height="256" viewBox="0 0 256 256" fill="none">{DEFS}{b}</svg>'
MUI='M141.269 109.497L162.13 110.056L147.596 95.0801L82.2756 27.7773C70.7037 15.8542 50.5001 24.0464 50.5001 40.6618L50.5 134.895L50.5 160.434L65.8046 139.989L89.6654 108.115L141.269 109.497Z'
def khung(n,f):
    if n=='wait': return W(xoay(128,128,118,f,True))
    return W(f'<path d="{MUI}" fill="url(#than)" stroke="url(#vien)" stroke-width="17"/>'+xoay(160,176,70,f,False))
def make(n):
    meta=open(f'{SRC}/{n}/meta.hl').read(); hx,hy=[float(re.search(k+r'\s*=\s*([\d.]+)',meta)[1]) for k in('hotspot_x','hotspot_y')]
    if n in('wait','left_ptr_watch'):
        with ThreadPoolExecutor(4) as ex: return n,hx,hy,MS,list(ex.map(lambda i:ve(khung(n,i/N)),range(N))),meta
    return n,hx,hy,0,[ve(doi(open(sorted(glob.glob(f'{SRC}/{n}/*.svg'))[0]).read()))],meta
def thang(a):
    f=a.astype(float); al=f[...,3:]; f[...,:3]=np.where(al>0,f[...,:3]*255/np.maximum(al,1),0); return Image.fromarray(f.clip(0,255).round().astype('uint8'),'RGBA')
def ghi(q):
    n,hx,hy,dl,fr,meta=q; ch=[]; m=f'resize_algorithm = bilinear\nhotspot_x = {hx:.4f}\nhotspot_y = {hy:.4f}\n\n'
    with zipfile.ZipFile(f'{OUT}/hyprcursors/{n}.hlc','w') as zf:
        for z in SIZES:
            for i,f in enumerate(fr):
                b=io.BytesIO(); thang(f[z]).save(b,'PNG'); fn=f'{n}-{z}-{i:02d}.png'; zf.writestr(fn,b.getvalue()); m+=f'define_size = {z}, {fn}'+(f', {dl}' if dl else '')+'\n'
                ch.append((z,struct.pack('<9I',36,0xfffd0002,z,1,z,z,min(z-1,round(hx*z)),min(z-1,round(hy*z)),dl)+f[z][...,[2,1,0,3]].tobytes()))
        zf.writestr('meta.hl',m+'\n'+'\n'.join(l for l in meta.splitlines() if l.startswith('define_override'))+'\n')
    toc=[];body=[];pos=16+12*len(ch)
    for z,c in ch: toc.append(struct.pack('<3I',0xfffd0002,z,pos)); body.append(c); pos+=len(c)
    p=f'{OUT}/cursors/{n}'; assert os.path.isfile(p) and not os.path.islink(p),n
    open(p,'wb').write(b'Xcur'+struct.pack('<3I',16,0x10000,len(ch))+b''.join(toc+body))
if __name__=='__main__':
    ten=os.path.basename(OUT.rstrip('/')); shutil.copytree(f'{BIB}/cursors',f'{OUT}/cursors',symlinks=True); os.makedirs(f'{OUT}/hyprcursors')
    from concurrent.futures import ProcessPoolExecutor
    with ProcessPoolExecutor(6) as ex:
        for q in ex.map(make,sorted(os.listdir(SRC))): ghi(q)
    open(f'{OUT}/manifest.hl','w').write(f'name = {ten}\ndescription = Bibata doi mau theo theme (GPL-3.0)\nversion = 1.0\ncursors_directory = hyprcursors\n')
    open(f'{OUT}/index.theme','w').write(f'[Icon Theme]\nName={ten}\nComment=Bibata đổi màu theo theme (Bibata của ful1e5, GPL-3.0)\nInherits=Bibata-Modern-Ice\n')
