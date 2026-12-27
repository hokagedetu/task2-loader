# Task 2 — Local MessageBox Shellcode Loader

Bộ nộp gồm:

| File | Nội dung |
|------|----------|
| `loader.cpp` | Mã nguồn loader (C++), local, **đã nhúng sẵn shellcode MessageBox** |
| `Task2_Loader_MoTa.docx` | Bản mô tả & giải thích để nộp mentor |
| `README.md` | File này — hướng dẫn build, chạy, xử lý sự cố |

Loader làm đúng 3 bước: **① `VirtualAlloc` (xin vùng nhớ có quyền thực thi) → ② `memcpy` (copy shellcode) → ③ ép con trỏ hàm & gọi (chạy)**. Phạm vi: **local** (chạy shellcode trong tiến trình của chính mình), payload **MessageBox** (lành tính, chỉ bật hộp thoại).

> ✅ Shellcode MessageBox (337 byte, sinh bằng msfvenom) **đã nhúng sẵn** trong `loader.cpp`. Chỉ cần build + chạy.

---

## Bước 1 — Biên dịch (build) ở x64

> ⚠️ Shellcode là **x64** → **phải build x64**, nếu build x86 sẽ crash.

**Cách A — MSVC (Visual Studio):**
Mở **"x64 Native Tools Command Prompt for VS"** (quan trọng: bản **x64**), `cd` tới thư mục chứa file, rồi:

```bat
cl /EHsc loader.cpp
```

Ra `loader.exe`.

**Cách B — MinGW-w64:**

```bash
x86_64-w64-mingw32-g++ loader.cpp -o loader.exe
```

---

## Bước 2 — Chạy và kiểm tra

```bat
loader.exe
```

Nếu đúng, **hộp thoại MessageBox** hiện ra với tiêu đề "Loader" và nội dung "Task 2 loader OK".

---

## Xử lý sự cố (troubleshooting)

| Hiện tượng | Nguyên nhân thường gặp |
|---|---|
| Crash ngay khi chạy | **Sai kiến trúc**: shellcode x64 nhưng build x86 — build lại ở x64 |
| Chạy xong không hiện gì | Build sai, hoặc shellcode bị sửa/hỏng khi dán |
| `VirtualAlloc` trả về lỗi | Hiếm; kiểm tra lại quyền |
| **Antivirus/Windows Defender xóa `loader.exe`** | Bình thường với loader shellcode — nên **test trong máy ảo (VM)** hoặc thêm ngoại lệ (exclusion) cho thư mục. Nêu rõ với mentor là đã test trong môi trường an toàn. |
