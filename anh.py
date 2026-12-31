# anh.py: ảnh động cho README, lấy khung từ các file .npz mà ve-con-tro.py tạo ra
import sys, numpy as np
from PIL import Image
D = sys.argv[1]; K = ['xanh', 'hong', 'tim', 'ngoc', 'lua', 'dem']; Q = [np.load(f'{D}/{k}.npz') for k in K]; z = 130; ra = []
def dan(bg, a, x, y):
    f = a.astype(float); al = f[..., 3:]; f[..., :3] = np.where(al > 0, f[..., :3] * 255 / np.maximum(al, 1), 0); im = Image.fromarray(f.clip(0, 255).astype('uint8'), 'RGBA').resize((z, z), Image.LANCZOS); bg.alpha_composite(im, (x, y))
for i in range(30):
    W = Image.new('RGBA', (z * 6, z * 2), (18, 23, 52, 255))
    for j, q in enumerate(Q): dan(W, q['arrow'][(i + j * 5) % 30], j * z, 0); dan(W, q['hand'][(i + j * 5) % 30], j * z, z)
    ra.append(W.convert('RGB').quantize(160, dither=Image.Dither.NONE))
ra[0].save('anh/sao-choi.gif', save_all=True, append_images=ra[1:], duration=100, loop=0, optimize=True)
