# python3 ve-con-tro.py <thư mục ra> [màu...]: vẽ bộ con trỏ Sao Chổi cho Windows, mỗi màu một gói nén
# Hình con trỏ gốc: Bibata của ful1e5 (GPL-3.0). Các script vẽ gốc cho Linux nằm ở thư mục "goc".
import sys, os, re, struct, zlib, time, multiprocessing, importlib.util
from concurrent.futures import ProcessPoolExecutor
import numpy as np

DAY = os.path.dirname(os.path.abspath(__file__))
RA, CHON = sys.argv[1], sys.argv[2:]
sys.argv = ['x']
sp = importlib.util.spec_from_file_location('sc', f'{DAY}/goc/build-sao-choi.py')
sc = importlib.util.module_from_spec(sp); sys.modules['sc'] = sc; sp.loader.exec_module(sc)
m, bs = sc.m, sc.bs
C_GOC = sc.C

# Mỗi màu: N viền đậm, R màu chính, B sáng hơn, C sáng nhất, P gần trắng, T1 T2 màu cuối đuôi, S ngôi sao dẫn đầu
MAU = {
    'xanh': dict(N='#0A1F86', R='#1238C8', B='#2A63FF', C='#19C8FF', P='#C9F6FF', T1='#6A4DFF', T2='#A06BFF'),
    'hong': dict(N='#8E1150', R='#DB1F78', B='#FF5AA5', C='#FF9CCB', P='#FFE3F1', T1='#C763FF', T2='#8E86FF'),
    'tim':  dict(N='#2D0F80', R='#5B25D9', B='#8A50FF', C='#C391FF', P='#EFE2FF', T1='#FF5FCB', T2='#FF9BDD'),
    'ngoc': dict(N='#04504C', R='#078C78', B='#12BE97', C='#4FF2BC', P='#D6FFEE', T1='#2FA9FF', T2='#7582FF'),
    'lua':  dict(N='#7C1C08', R='#D93F0C', B='#FF6E22', C='#FFB23E', P='#FFEDC8', T1='#FF3D6E', T2='#B93CFF', S=('#FF8A00', '#FFF0B8', '#FFE066')),
    'dem':  dict(N='#0B0F22', R='#3A4668', B='#7F93C4', C='#C4D6FF', P='#F4F8FF', T1='#6C7FD0', T2='#8F78E0', than=('#39415F', '#1A2038', '#0A0D1C'), vien=('#FFFFFF', '#E9EFFF', '#B9C6EA')),
}

def dat_mau(k):
    q = MAU[k]; tr = bs.tron; N, R, B, C, P = (q[x] for x in 'NRBCP'); S = q.get('S', ('#F2A900', '#FFE27A', '#FFD23A'))
    bang = {'#FFFFFF': '#FFFFFF', '#C9F6FF': P, '#29CDFF': C, '#2563FF': B, '#6A4DFF': q['T1'], '#A06BFF': q['T2'],
            '#1236C9': R, '#1C4BE8': tr(R, B, .35), '#8FEBFF': tr(C, P, .55), '#2F7BFF': B, '#5FE0FF': tr(C, P, .3),
            '#F2A900': S[0], '#FFE27A': S[1], '#FFD23A': S[2], '#0A1F86': N}
    if k == 'xanh': bang = {a: a for a in bang}
    sc.C = lambda h: C_GOC(bang[h])
    than = q.get('than', ('#FFFFFF', '#FFFFFF', tr('#FFFFFF', C, .22) if k != 'xanh' else '#CFE4FF')); vien = q.get('vien', (B, R, N))
    bs.DEFS = '<defs>' + bs.grad('than', than) + bs.grad('vien', vien) + '</defs>'
    if k != 'xanh':
        bs.MAU = {a: (v if a in ('#FE0000', '#06B231') else R if a == '#606060' else q['T1'] if a == '#5F3BE4' else S[2] if a == '#F27400' else C) for a, v in bs.MAU.items()}
        m.CYAN = C
        for a, b in (('#16248A', tr(N, R, .3)), ('#050828', tr(N, '#000000', .75)), ('#0A1350', tr(N, '#000000', .4)), ('#2F6BFF', B), ('#C08BFF', q['T2'])):
            sc.HO = sc.HO.replace(a, b)

# vai trò của Windows -> hình gốc, số khung, thời lượng một khung (1/60 giây)
VAI = [('Arrow', 'left_ptr', 90, 2), ('Help', 'question_arrow', 1, 0), ('AppStarting', 'left_ptr_watch', 60, 1), ('Wait', 'wait', 90, 1),
       ('Crosshair', 'crosshair', 1, 0), ('IBeam', 'xterm', 1, 0), ('NWPen', 'pencil', 1, 0), ('No', 'crossed_circle', 1, 0),
       ('SizeNS', 'sb_v_double_arrow', 1, 0), ('SizeWE', 'sb_h_double_arrow', 1, 0), ('SizeNWSE', 'bd_double_arrow', 1, 0),
       ('SizeNESW', 'fd_double_arrow', 1, 0), ('SizeAll', 'move', 1, 0), ('UpArrow', 'sb_up_arrow', 1, 0), ('Hand', 'hand2', 90, 2)]
CO_DONG, CO_TINH, CO_XEM = [32, 48, 64, 96], [32, 48, 64, 96], 96

def thang(a):   # nhân sẵn alpha -> màu thẳng, kiểu Windows cần
    f = a.astype(float); al = f[..., 3:]
    f[..., :3] = np.where(al > 0, f[..., :3] * 255 / np.maximum(al, 1), 0)
    f = f.clip(0, 255).round().astype('uint8'); f[a[..., 3] == 0] = 0
    return f

def cur(o, hx, hy):   # một khung nhiều cỡ thành nội dung file .cur
    dau, than, vt = b'', b'', 6 + 16 * len(o)
    for z in sorted(o):
        a = thang(o[z]); bgra = a[::-1, :, [2, 1, 0, 3]].tobytes()
        st = (z + 31) // 32 * 4; bit = np.packbits(a[::-1, :, 3] == 0, axis=1); mn = np.zeros((z, st), 'uint8'); mn[:, :bit.shape[1]] = bit
        b = struct.pack('<IiiHHIIiiII', 40, z, z * 2, 1, 32, 0, len(bgra) + mn.size, 0, 0, 0, 0) + bgra + mn.tobytes()
        dau += struct.pack('<4B2H2I', z, z, 0, 0, min(z - 1, round(hx * z)), min(z - 1, round(hy * z)), len(b), vt + len(than)); than += b
    return struct.pack('<3H', 0, 2, len(o)) + dau + than

def mot(q): return sc.mot((q[0], q[1], CO_DONG))
def tinh(n): return sc.tinh(n)[:3], sc.co(sc.hinh(n), CO_TINH)
def diem_bam(n):
    meta = open(f'{m.SRC}/{n}/meta.hl').read(); hx, hy = [float(re.search(k + r'\s*=\s*([\d.]+)', meta)[1]) * 256 for k in ('hotspot_x', 'hotspot_y')]
    if n in ('left_ptr', 'left_ptr_watch'): hx, hy = m.bien('left_ptr', 54, 17)
    elif n != 'wait': hx, hy = m.bien(n, hx, hy)
    return hx / 256, hy / 256

def goi(manh):   # các khung cùng cỡ: chỉ ghi phần khác khung trước, nén rất tốt
    o = b''
    for ds in manh:
        t = None
        for f in ds:
            a = np.frombuffer(f, 'uint8'); o += (a if t is None else a ^ t).tobytes(); t = a
    return o
def nen(b): c = zlib.compressobj(9, zlib.DEFLATED, -15, 9); return struct.pack('<I', len(b)) + c.compress(b) + c.flush()

def lam(k):
    t = time.time(); dat_mau(k)
    with ProcessPoolExecutor(6, mp_context=multiprocessing.get_context('fork')) as ex:
        dong = {n: list(ex.map(mot, [(n, i / N) for i in range(N)], chunksize=4)) for _, n, N, _ in VAI if N > 1}
        dung = dict(zip([n for _, n, N, _ in VAI if N == 1], ex.map(tinh, [n for _, n, N, _ in VAI if N == 1])))
    dau, manh = struct.pack('<I', len(VAI)), []
    for v, n, N, j in VAI:
        hx, hy = diem_bam(n); fr = [cur(o, hx, hy) for o in (dong[n] if N > 1 else [dung[n][1]])]
        dau += struct.pack('<12s3I', v.encode(), N, j, len(fr[0])); manh.append(fr)
    b = nen(dau + goi(manh)); open(f'{RA}/{k}.goi', 'wb').write(b)
    xem = [dong['left_ptr'][i][CO_XEM][..., [2, 1, 0, 3]].tobytes() for i in range(0, 90, 2)]   # cho bảng chọn màu
    x = nen(goi([xem])); open(f'{RA}/{k}.xem', 'wb').write(x)
    np.savez_compressed(f'{RA}/{k}.npz', arrow=np.stack([d[96] for d in dong['left_ptr'][::3]]), hand=np.stack([d[96] for d in dong['hand2'][::3]]), watch=np.stack([d[96] for d in dong['left_ptr_watch'][::2]]), wait=np.stack([d[96] for d in dong['wait'][::3]]), a48=np.stack([d[48] for d in dong['left_ptr'][::3]]), **{'s_' + n: q[1][96] for n, q in dung.items()})
    print(f'{k}: gói {len(b)/1e6:.1f} MB, xem trước {len(x)/1e6:.2f} MB, {time.time()-t:.0f} giây', flush=True)

if __name__ == '__main__':
    os.makedirs(RA, exist_ok=True)
    for k in CHON or MAU:
        p = multiprocessing.get_context('fork').Process(target=lam, args=(k,)); p.start(); p.join()
        if p.exitcode: sys.exit(f'{k}: hỏng')
