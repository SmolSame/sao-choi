# python3 build-ngan-ha.py <độ nghiêng> <thư mục ra>: Bibata trắng viền xanh + dải ngân hà (theo hình nền Timeless Nascence) quay quanh chuột
import os,sys,re,math,glob,random
NGH=float(sys.argv[1]); _o=sys.argv[2]; sys.argv=['x','trang',_o]
import importlib.util
sp=importlib.util.spec_from_file_location('bs',os.path.join(os.path.dirname(os.path.abspath(__file__)),'build-same.py')); bs=importlib.util.module_from_spec(sp); sys.modules['bs']=bs; sp.loader.exec_module(bs)
ve,W,DEFS,SRC,tron=bs.ve,bs.W,bs.DEFS,bs.SRC,bs.tron
K=.66; N=72; NAVY,ROYAL,CYAN,TIM,VANG=bs.NAVY,'#1C4BE8','#19D3FF','#9A6BFF','#FFD23A'
ss=lambda a,b,x:(lambda t:t*t*(3-2*t))(min(1,max(0,(x-a)/(b-a))))
SOI=[(-1,.0),(-.62,.5),(-.2,.15),(.22,.7),(.62,.35),(1,.85)]
def dai(cx,cy,a,b,ng,f,rong,truoc,vong=1,thon=False,le_=True,net=1.):
    """dải lụa/khung dây xoắn quanh ellipse; truoc=True: nửa đi trước mặt. Chỗ lụa phình, chỗ khung dây thon, chạy theo vòng quay"""
    S=120; ca,sa=math.cos(math.radians(ng)),math.sin(math.radians(ng)); pi2=2*math.pi
    def day(u): return .40+.80*math.exp(-((u-.30)/.17)**2)+.30*math.exp(-((u-.74)/.10)**2)
    def diem(th,o,lech=0):
        u=(th/pi2-f*vong)%1; r=o*rong*day(u)*(max(0,math.sin(th))**.6 if thon else 1)+lech*math.sin(th*2-pi2*f*vong+o*3)
        x,y=(a+r)*math.cos(th),(b+r*.75)*math.sin(th); return cx+x*ca-y*sa,cy+x*sa+y*ca
    L=lambda P:'M'+'L'.join(f'{x:.1f} {y:.1f}' for x,y in P)
    vien=[];than=[];soi=[];le=[]
    for i in range(S):
        t0,t1=pi2*i/S,pi2*(i+1)/S; tm=(t0+t1)/2; s=math.sin(tm); tr=s>=0
        # viền tối: phần sát hai đầu luôn vẽ ở lớp sau để không lộ vết nối
        if thon and s<.03: continue
        q=L([diem(t0,-1),diem(t0,1),diem(t1,1),diem(t1,-1)])+'Z'
        if (s>=(0 if thon else .14))==truoc: vien.append(f'<path d="{q}" fill="{NAVY}" stroke="{NAVY}" stroke-width="{9*net:.1f}" stroke-linejoin="round"/>')
        if tr!=truoc: continue
        u=(tm/pi2-f*vong)%1; lua=ss(.02,.16,u)*(1-ss(.44,.58,u)); sang=min(1,math.exp(-((u-.58)/.06)**2)+math.exp(-((min(u,1-u))/.05)**2)); xa=0 if truoc else .22
        mau=tron(tron(tron('#2A5BF2','#F6F9FF',lua),CYAN,sang*.85),ROYAL,xa*(1-.4*lua))
        than.append(f'<path d="{q}" fill="{mau}" stroke="{mau}" stroke-width="1"/>')
        for j,o in enumerate((-.62,-.2,.24,.64)):
            if lua<.45 and j in(1,2): continue
            m=tron(tron(('#A9E9FF','#DDF8FF')[j%2],('#C3B4FF','#93AEF7')[j%2],lua),'#FFFFFF',sang*.8)
            soi.append(f'<path d="{L([diem(t0,o),diem(t1,o)])}" stroke="{m}" stroke-width="{(3 if truoc else 2.4) if lua>=.45 else 2.2}" stroke-linecap="round"/>')
        if lua<.3 and int(((tm/pi2-f*vong)%1)*40)!=int(((tm/pi2-f*vong+1/S)%1)*40) and int(u*40)%2: soi.append(f'<path d="{L([diem(tm,-1),diem(tm,1)])}" stroke="#E3FAFF" stroke-width="3"/>')
        for o,lc in ((2.1,3.5),(-2.0,3)) if le_ else ():   # sợi lẻ bay quanh dải
            v=math.sin(pi2*(u+.1*o))
            if v>.1: le.append(f'<path d="{L([diem(t0,o*.8,lc),diem(t1,o*.8,lc)])}" stroke="{tron(ROYAL,CYAN,min(1,v))}" stroke-width="{1.5+2.5*v:.1f}" stroke-linecap="round"/>')
    return ''.join(le)+''.join(vien)+''.join(than)+''.join(soi)
def sao(x,y,r,c,vien=NAVY,w=5):
    p=' '.join(f'{x+(r if i%2==0 else r*.3)*math.sin(i*math.pi/4):.1f},{y-(r if i%2==0 else r*.3)*math.cos(i*math.pi/4):.1f}' for i in range(8))
    return f'<polygon points="{p}" fill="{c}" stroke="{vien}" stroke-width="{w}" stroke-linejoin="round" paint-order="stroke"/>'
def saobay(cx,cy,a,b,ng,f,truoc,r=15,lech=.02,vong=1):
    th=2*math.pi*(f*vong+lech); s=math.sin(th)
    if (s>=0)!=truoc: return ''
    ca,sa=math.cos(math.radians(ng)),math.sin(math.radians(ng)); x,y=a*math.cos(th),b*math.sin(th)
    return sao(cx+x*ca-y*sa,cy+x*sa+y*ca,r*(.8+.25*s),VANG)
def ruot(n):
    s=bs.doi(open(sorted(glob.glob(f'{SRC}/{n}/*.svg'))[0]).read()); return re.sub(r'^.*?</defs>|</svg>\s*$','',s,flags=re.S)
# mỗi hình: phép đặt (tâm hình gốc -> tâm ô), góc xoay
def dat(n):
    if n=='left_ptr': return 112,136,NGH,128,120      # tâm thân mũi tên, nghiêng, chỗ đặt
    return 128,128,0,128,128
def bien(n,x,y):
    px,py,g,ox,oy=dat(n); r=math.radians(g); X,Y=(x-px)*K,(y-py)*K; return ox+X*math.cos(r)-Y*math.sin(r),oy+X*math.sin(r)+Y*math.cos(r)
def hinh(n):
    px,py,g,ox,oy=dat(n); return f'<g transform="translate({ox} {oy}) rotate({g}) scale({K}) translate({-px} {-py})">{ruot(n)}</g>'
E_=dict(cx=130,cy=146,a=101,b=35,ng=-22)
def khung(n,f):
    if n=='wait':
        a=dict(cx=128,cy=128,a=108,b=36,ng=-24); r=62; p=1+.05*math.sin(2*math.pi*f)
        d=f'<defs><radialGradient id="ho"><stop offset="0" stop-color="#1B2C9E"/><stop offset=".45" stop-color="#070B33"/><stop offset=".7" stop-color="#0B1552"/><stop offset=".84" stop-color="#2F6BFF"/><stop offset="1" stop-color="#B57BFF"/></radialGradient></defs>'
        rd=random.Random(5); st=''.join(f'<circle cx="{128+q*math.cos(t+2*math.pi*f):.1f}" cy="{128+q*math.sin(t+2*math.pi*f):.1f}" r="{z:.1f}" fill="#fff" opacity=".85"/>' for q,t,z in [(rd.uniform(16,40),rd.uniform(0,6.3),rd.uniform(1.6,3)) for _ in range(9)])
        lo=f'{d}<circle cx="128" cy="128" r="{r}" fill="url(#ho)" stroke="#fff" stroke-width="5"/>{st}{sao(128,128,30*p,"#FFFFFF","#19D3FF",3)}'
        return W(dai(f=f,rong=12,truoc=False,**a)+saobay(f=f,truoc=False,**a)+lo+dai(f=f,rong=12,truoc=True,**a)+saobay(f=f,truoc=True,**a))
    a=dict(E_); m='left_ptr' if n=='left_ptr_watch' else n; r=24 if n=='left_ptr_watch' else 15
    if n in('hand1','hand2'): a.update(cy=148,a=103,b=31)
    ll=''
    for x,y,z,ph in ((214,58,11,0),(34,96,8,.4),(204,212,9,.7)):
        k=max(0,math.sin(2*math.pi*(f+ph)))
        if k>.15: ll+=sao(x,y,z*(.5+.6*k),'#FFFFFF' if z>8 else CYAN,ROYAL,4)
    return W(ll+dai(f=f,rong=11,truoc=False,**a)+saobay(f=f,truoc=False,r=r,**a)+hinh(m)+dai(f=f,rong=11,truoc=True,**a)+saobay(f=f,truoc=True,r=r,**a))
DONG={'left_ptr':33,'hand1':33,'hand2':33,'left_ptr_watch':15,'wait':18}
def make(n):
    meta=open(f'{SRC}/{n}/meta.hl').read(); hx,hy=[float(re.search(k+r'\s*=\s*([\d.]+)',meta)[1])*256 for k in('hotspot_x','hotspot_y')]
    if n in('left_ptr','left_ptr_watch'): hx,hy=bien('left_ptr',54,17)
    elif n!='wait': hx,hy=bien(n,hx,hy)
    hx/=256;hy/=256
    if n in DONG:
        from concurrent.futures import ThreadPoolExecutor
        with ThreadPoolExecutor(4) as ex: return n,hx,hy,DONG[n],list(ex.map(lambda i:ve(khung(n,i/N)),range(N))),meta
    return n,hx,hy,0,[ve(W(hinh(n)))],meta
if __name__=='__main__':
    import shutil
    from concurrent.futures import ProcessPoolExecutor; import multiprocessing
    OUT=_o; ten=os.path.basename(OUT.rstrip('/')); shutil.copytree(f'{bs.BIB}/cursors',f'{OUT}/cursors',symlinks=True); os.makedirs(f'{OUT}/hyprcursors')
    with ProcessPoolExecutor(6,mp_context=multiprocessing.get_context('fork')) as ex:
        for q in ex.map(make,sorted(os.listdir(SRC))): bs.ghi(q)
    open(f'{OUT}/manifest.hl','w').write(f'name = {ten}\ndescription = Bibata + dai ngan ha (GPL-3.0)\nversion = 1.0\ncursors_directory = hyprcursors\n')
    open(f'{OUT}/index.theme','w').write(f'[Icon Theme]\nName={ten}\nComment=Bibata đổi màu + dải ngân hà (Bibata của ful1e5, GPL-3.0)\nInherits=Bibata-Modern-Ice\n')
