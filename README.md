# Sao Chổi

Con trỏ chuột có sao chổi bay quanh và vệt sáng chạy theo lúc lia, cho Windows 10 và 11. Có 6 màu.

![Sáu màu của con trỏ](anh/sao-choi.gif)

**[Tải SaoChoi-Setup.exe](https://github.com/SmolSame/sao-choi/releases/latest/download/SaoChoi-Setup.exe)**, mở lên, chọn màu, bấm Cài đặt.

File chưa mua chữ ký số nên Windows có thể hiện "Windows protected your PC". Bấm **More info** rồi **Run anyway**.

## Dùng

- Bấm biểu tượng ở góc dưới bên phải để đổi màu, đổi cỡ, chỉnh độ dài vệt. Không thấy thì bấm mũi tên ^ ở đó.
- Bấm chuột phải vào biểu tượng rồi chọn Thoát: vệt tắt, con trỏ vẫn giữ.
- Gỡ: trong bảng chọn có dòng "Gỡ Sao Chổi và trả con trỏ cũ", hoặc gỡ trong Cài đặt của Windows như app khác.

Chuột đứng yên thì chương trình ngủ hẳn. Nó không cần quyền admin và không vào mạng. Game chạy fullscreen độc quyền sẽ không hiện vệt.

## English

An animated comet cursor with a light trail for Windows 10 and 11, in six colours. Run the setup, pick a colour, press "Cài đặt" (Install). It needs no admin rights and never goes online. Uninstalling puts your old cursor back.

## Tự dựng

`python3 ve-con-tro.py goi` vẽ các gói con trỏ (cần numpy, Pillow và `rsvg-convert`), sau đó `./dung.sh` dựng file cài bằng [llvm-mingw](https://github.com/mstorsjo/llvm-mingw).

## Nguồn

Hình con trỏ sửa từ [Bibata](https://github.com/ful1e5/Bibata_Cursor) của ful1e5. Mã nguồn và hình đều theo giấy phép GPL-3.0.
