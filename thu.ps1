# thử thật trên Windows: mở file cài, bấm nút, lia chuột, chụp hình, gỡ, xem con trỏ cũ có về không
$ErrorActionPreference = 'Stop'; New-Item -ItemType Directory -Force ra | Out-Null
Add-Type -AssemblyName System.Windows.Forms, System.Drawing
$thu = @('System.Drawing.Common', 'System.Drawing.Primitives', 'System.Windows.Forms', 'System.Runtime') + @(Get-ChildItem "$PSHOME\System.Private.Windows*.dll", "$PSHOME\System.ComponentModel.Primitives.dll" | ForEach-Object FullName)
Add-Type -ReferencedAssemblies $thu -TypeDefinition @'
using System; using System.Runtime.InteropServices; using System.Drawing;
public static class U {
 [StructLayout(LayoutKind.Sequential)] public struct R { public int l,t,r,b; }
 [StructLayout(LayoutKind.Sequential)] public struct P { public int x,y; }
 [StructLayout(LayoutKind.Sequential)] public struct CI { public int cb, flags; public IntPtr h; public int x,y; }
 [StructLayout(LayoutKind.Sequential)] public struct II { public int icon,xh,yh; public IntPtr mask,color; }
 [StructLayout(LayoutKind.Sequential)] public struct BM { public int type,w,h,wb; public short planes,bpp; public IntPtr bits; }
 [DllImport("user32", CharSet=CharSet.Unicode)] public static extern IntPtr FindWindowW(string c, string t);
 [DllImport("user32")] public static extern bool ClientToScreen(IntPtr h, ref P p);
 [DllImport("user32")] public static extern bool GetWindowRect(IntPtr h, out R r);
 [DllImport("user32")] public static extern bool IsWindowVisible(IntPtr h);
 [DllImport("user32")] public static extern int GetDpiForWindow(IntPtr h);
 [DllImport("user32")] public static extern bool SetProcessDpiAwarenessContext(IntPtr v);
 [DllImport("user32")] public static extern void mouse_event(int f, int x, int y, int d, IntPtr e);
 [DllImport("user32")] public static extern bool GetCursorInfo(ref CI c);
 [DllImport("user32")] public static extern bool GetIconInfo(IntPtr h, out II i);
 [DllImport("gdi32")] public static extern int GetObject(IntPtr h, int n, out BM b);
 [DllImport("user32")] public static extern bool DrawIconEx(IntPtr dc, int x, int y, IntPtr h, int w, int hh, int step, IntPtr br, int f);
 [DllImport("user32")] public static extern IntPtr LoadCursorW(IntPtr h, int id);
 [DllImport("user32")] public static extern bool SetWindowPos(IntPtr h, IntPtr s, int x, int y, int w, int hh, int f);
 [DllImport("kernel32")] public static extern void Sleep(int ms);
 public static void Move(int x, int y) { var s = System.Windows.Forms.SystemInformation.VirtualScreen; mouse_event(0xC001, (int)((x*65536L+s.Width/2)/s.Width), (int)((y*65536L+s.Height/2)/s.Height), 0, IntPtr.Zero); }
 [DllImport("user32")] public static extern IntPtr GetForegroundWindow();
 [DllImport("user32", CharSet=CharSet.Unicode)] public static extern int GetClassNameW(IntPtr h, System.Text.StringBuilder b, int n);
 public static string Truoc() { var b = new System.Text.StringBuilder(99); GetClassNameW(GetForegroundWindow(), b, 99); return b.ToString(); }
 public static IntPtr Tim(string c) { return FindWindowW(c, null); }   // PowerShell đổi $null thành chuỗi rỗng nên phải gọi từ C#
 public static void Click() { mouse_event(2,0,0,0,IntPtr.Zero); Sleep(40); mouse_event(4,0,0,0,IntPtr.Zero); }
 public static void Shot(string f) { var s = System.Windows.Forms.SystemInformation.VirtualScreen; using var b = new Bitmap(s.Width, s.Height); using (var g = Graphics.FromImage(b)) { g.CopyFromScreen(0,0,0,0,b.Size); var c = new CI(); c.cb = Marshal.SizeOf(c); GetCursorInfo(ref c); if ((c.flags & 1) != 0) { GetIconInfo(c.h, out var i); var dc = g.GetHdc(); DrawIconEx(dc, c.x-i.xh, c.y-i.yh, c.h, 0,0, 20, IntPtr.Zero, 3); g.ReleaseHdc(dc); } } b.Save(f); }
 public static string Size(int id) { var h = LoadCursorW(IntPtr.Zero, id); GetIconInfo(h, out var i); GetObject(i.color != IntPtr.Zero ? i.color : i.mask, Marshal.SizeOf<BM>(), out var b); return $"{b.w}x{b.h} {b.bpp} bit, điểm bấm {i.xh},{i.yh}"; }
 public static void Sweep(string f) { for (int k=0;k<90;k++) { double e=(double)k/89; Move((int)(120+800*e*e),(int)(620-430*Math.Sin(e*2.6))); Sleep(7); if (k==82) Shot(f); } }
}
'@
[U]::SetProcessDpiAwarenessContext([IntPtr]::new(-4)) | Out-Null
$loi = 0; function Xem($ten, $dung) { if ($dung) { "OK   $ten" } else { "SAI  $ten"; $script:loi++ } }
function Doi($k) { for ($i = 0; $i -lt 80; $i++) { if (& $k) { return $true }; Start-Sleep -Milliseconds 100 }; $false }
function Bam($h, $x, $y) { [U]::SetWindowPos($h, [IntPtr](-1), 0, 0, 0, 0, 0x13) | Out-Null   # ghim lên trên, máy ảo Windows 11 hay tự bật Notepad đè lên
  $p = New-Object U+P; [U]::ClientToScreen($h, [ref]$p) | Out-Null; $t = [U]::GetDpiForWindow($h) / 96; [U]::Move([int]($p.x + $x * $t), [int]($p.y + $y * $t)); Start-Sleep -Milliseconds 150; [U]::Click(); Start-Sleep -Milliseconds 350 }
Get-Process WWAHost, UserOOBEBroker, CloudExperienceHostBroker -ErrorAction SilentlyContinue | Stop-Process -Force   # màn hình chào của Windows mới che mất cửa sổ
$K = 'HKCU:\Control Panel\Cursors'; $cu = Get-ItemProperty $K; $nha = "$env:LOCALAPPDATA\SaoChoi"; "Windows $([Environment]::OSVersion.Version), con trỏ cũ: $($cu.Arrow), cỡ $([U]::Size(32512))"
Start-Sleep 6; (New-Object -ComObject Shell.Application).MinimizeAll(); Start-Sleep 1   # cửa sổ lạ tự nhảy ra sẽ đè lên nút
Start-Process .\SaoChoi-Setup.exe; Xem 'cửa sổ cài mở ra' (Doi { [U]::IsWindowVisible([U]::Tim('SaoChoiBang')) }); Start-Sleep 1
$h = [U]::Tim('SaoChoiBang'); [U]::SetWindowPos($h, [IntPtr](-1), 0, 0, 0, 0, 0x13) | Out-Null; Start-Sleep 3
[U]::Move(980, 420); Start-Sleep -Milliseconds 200; [U]::Click(); Start-Sleep 1; "     sau cú bấm ra nền: cửa sổ đang chọn là $([U]::Truoc())"   # cú bấm đầu tiên trên máy ảo Windows 11 bị hệ thống nuốt, và cửa sổ cài phải nhận được cú bấm lúc chưa được chọn
Bam $h 110 280; "     sau cú bấm vào ô màu: $([U]::Truoc())"; [U]::Shot("$pwd\ra\1-cai.png"); Bam $h 284 576
Xem 'đã chép vào máy' (Doi { Test-Path "$nha\SaoChoi.exe" }); Xem 'chạy bản đã cài' (Doi { Get-Process SaoChoi -ErrorAction SilentlyContinue }); Xem 'bảng hiện lại' (Doi { [U]::IsWindowVisible([U]::Tim('SaoChoiBang')) }); Start-Sleep 1
$n = Get-ItemProperty $K; Xem 'con trỏ là màu ngọc' ($n.Arrow -like '*SaoChoi\ngoc\Arrow.ani'); Xem 'mọi file con trỏ đều có' (-not ('Arrow','Help','AppStarting','Wait','Crosshair','IBeam','NWPen','No','SizeNS','SizeWE','SizeNWSE','SizeNESW','SizeAll','UpArrow','Hand','Pin','Person' | Where-Object { -not (Test-Path $n.$_) }))
foreach ($c in @{mui=32512;tay=32649;chu=32513;cho=32514}.GetEnumerator()) { "     $($c.Key): $([U]::Size($c.Value))" }; Xem 'Windows nhận cỡ 48' ($n.CursorBaseSize -eq 48)
[U]::Move(700, 300); Start-Sleep -Milliseconds 300; [U]::Shot("$pwd\ra\2-xong.png"); $h = [U]::Tim('SaoChoiBang'); Bam $h 284 576; Xem 'bấm Xong thì bảng ẩn' (Doi { -not [U]::IsWindowVisible([U]::Tim('SaoChoiBang')) })
[U]::Sweep("$pwd\ra\3-vet.png"); $v = [U]::Tim('SaoChoiVet'); Xem 'vệt hiện lúc lia' ([U]::IsWindowVisible($v)); Xem 'đứng yên thì vệt tắt' (Doi { -not [U]::IsWindowVisible($v) })
$p = Get-Process SaoChoi; $a = $p.TotalProcessorTime.TotalMilliseconds; Start-Sleep 8; $p.Refresh(); $b = $p.TotalProcessorTime.TotalMilliseconds; "     đứng yên: $([math]::Round(($b-$a)/80,2))% một nhân, RAM riêng $([math]::Round($p.PrivateMemorySize64/1MB)) MB"
$a = $b; for ($i = 0; $i -lt 6; $i++) { [U]::Sweep("$pwd\ra\bo.png") }; $p.Refresh(); "     lia liên tục: $([math]::Round($p.TotalProcessorTime.TotalMilliseconds - $a)) ms CPU cho 6 lượt"; Remove-Item ra\bo.png
Start-Process "$nha\SaoChoi.exe"; Xem 'mở lần nữa thì bảng hiện' (Doi { [U]::IsWindowVisible([U]::Tim('SaoChoiBang')) }); $h = [U]::Tim('SaoChoiBang'); Bam $h 460 280; Bam $h 480 436; Start-Sleep 1; [U]::Shot("$pwd\ra\4-dem.png")
$n = Get-ItemProperty $K; Xem 'đổi sang Đêm trăng' ($n.Arrow -like '*SaoChoi\dem\Arrow.ani'); Xem 'Windows nhận cỡ 64' ($n.CursorBaseSize -eq 64); Xem 'màu cũ đã dọn' (-not (Test-Path "$nha\ngoc")); Xem 'chỉ một bản đang chạy' (@(Get-Process SaoChoi).Count -eq 1)
Xem 'có trong danh sách gỡ' (Test-Path 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\SaoChoi'); Xem 'mở cùng Windows' ((Get-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Run').SaoChoi -like '*--khay'); Xem 'có trong menu Start' ([bool](Get-ChildItem "$env:APPDATA\Microsoft\Windows\Start Menu\Programs\Sao*.lnk"))
Start-Process "$nha\SaoChoi.exe" '--go --im' -Wait; Xem 'gỡ: file sạch' (Doi { -not (Test-Path $nha) }); $n = Get-ItemProperty $K; Xem 'gỡ: con trỏ cũ về' ("$($n.Arrow)" -eq "$($cu.Arrow)" -and "$($n.'(default)')" -eq "$($cu.'(default)')"); Xem 'gỡ: cỡ cũ về' ($n.CursorBaseSize -eq 32); Xem 'gỡ: registry sạch' (-not (Test-Path 'HKCU:\Software\SaoChoi') -and -not (Get-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Run').SaoChoi); Xem 'gỡ: không còn chạy' (-not (Get-Process SaoChoi -ErrorAction SilentlyContinue)); [U]::Shot("$pwd\ra\5-go.png")
"$loi lỗi"; exit $loi
