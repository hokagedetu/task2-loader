// ============================================================================
//  loader.cpp  -  Local MessageBox shellcode loader  (Task 2)
//  Tac gia: Khiem
//
//  Muc tieu: nap mot doan shellcode (vi du shellcode bat MessageBox) vao bo nho
//  co quyen thuc thi roi chay no - NGAY TRONG tien trinh cua chuong trinh nay
//  (local, khong tiem vao tien trinh khac).
//
//  Y tuong 3 buoc:
//    (1) Xin mot vung nho co quyen THUC THI (X)              -> VirtualAlloc
//    (2) COPY shellcode vao vung do                          -> memcpy
//    (3) EP vung nho thanh con tro ham roi GOI               -> con tro ham
//
//  Bien dich (chon 1 trong 2):
//    - MSVC (Developer Command Prompt for VS, x64):
//          cl /EHsc loader.cpp
//    - MinGW-w64:
//          x86_64-w64-mingw32-g++ loader.cpp -o loader.exe
//
//  LUU Y: shellcode duoi day moi chi la placeholder (0xC3 = RET, khong lam gi).
//  Hay thay bang shellcode MessageBox that - xem huong dan o ngay tren mang.
// ============================================================================

#include <windows.h>
#include <cstdio>
#include <cstring>

// ----------------------------------------------------------------------------
//  SHELLCODE (payload) - MessageBox x64 (337 byte), LANH TINH: chi bat hop thoai
//
//  Duoc sinh bang msfvenom (de tai tao / kiem chung):
//     msfvenom -p windows/x64/messagebox TEXT="Task 2 loader OK" \
//              TITLE="Loader" EXITFUNC=thread -f c
//
//  Muon doi noi dung hop thoai thi sinh lai voi TEXT/TITLE khac roi thay day.
//  Luu y: la chuoi literal nen sizeof() co du 1 byte '\0' cuoi -> size tru 1.
// ----------------------------------------------------------------------------
unsigned char shellcode[] =
"\xfc\x48\x81\xe4\xf0\xff\xff\xff\xe8\xcc\x00\x00\x00\x41"
"\x51\x41\x50\x52\x51\x48\x31\xd2\x56\x65\x48\x8b\x52\x60"
"\x48\x8b\x52\x18\x48\x8b\x52\x20\x48\x8b\x72\x50\x41\xb9"
"\x10\xcf\xc3\x0b\x48\x0f\xb7\x4a\x48\x48\x31\xc0\xac\x3c"
"\x61\x7c\x02\x2c\x20\x41\xc1\xc9\x0d\x41\x01\xc1\xe2\xed"
"\x52\x41\x51\x48\x8b\x52\x20\x8b\x42\x3c\x48\x01\xd0\x66"
"\x81\x78\x18\x0b\x02\x0f\x85\x6f\x00\x00\x00\x8b\x80\x88"
"\x00\x00\x00\x48\x85\xc0\x74\x64\x48\x01\xd0\x50\x8b\x48"
"\x18\x44\x8b\x40\x20\x49\x01\xd0\xe3\x53\x44\x8b\x4c\x24"
"\x08\x48\xff\xc9\x41\x8b\x34\x88\x48\x01\xd6\x48\x31\xc0"
"\xac\x41\xc1\xc9\x0d\x41\x01\xc1\x38\xe0\x75\xf1\x45\x39"
"\xd1\x75\xdb\x58\x44\x8b\x40\x24\x49\x01\xd0\x66\x41\x8b"
"\x0c\x48\x44\x8b\x40\x1c\x49\x01\xd0\x41\x8b\x04\x88\x41"
"\x58\x48\x01\xd0\x41\x58\x5e\x59\x5a\x41\x58\x41\x59\x41"
"\x5a\x48\x83\xec\x20\x41\x52\xff\xe0\x58\x41\x59\x5a\x48"
"\x8b\x12\xe9\x4b\xff\xff\xff\x5d\xe8\x0b\x00\x00\x00\x75"
"\x73\x65\x72\x33\x32\x2e\x64\x6c\x6c\x00\x59\x41\xba\x58"
"\x6d\x0e\xa8\xff\xd5\x49\xc7\xc1\x00\x00\x00\x00\xe8\x11"
"\x00\x00\x00\x54\x61\x73\x6b\x20\x32\x20\x6c\x6f\x61\x64"
"\x65\x72\x20\x4f\x4b\x00\x5a\xe8\x07\x00\x00\x00\x4c\x6f"
"\x61\x64\x65\x72\x00\x41\x58\x48\x31\xc9\x41\xba\xb3\xd9"
"\x8d\x5d\xff\xd5\xbb\x3a\x63\x49\x10\x41\xba\xff\xda\xdc"
"\xa3\xff\xd5\x48\x83\xc4\x28\x3c\x06\x7c\x0a\x80\xfb\xe0"
"\x75\x05\xbb\x4e\x3b\x18\x85\x6a\x00\x59\x41\x89\xda\xff"
"\xd5";

int main()
{
    SIZE_T size = sizeof(shellcode) - 1;   // -1: bo byte '\0' cuoi cua chuoi literal

    // ------------------------------------------------------------------------
    //  Buoc 1: Xin mot vung nho MOI co quyen Doc + Ghi + Thuc thi (R+W+X)
    //
    //  Vi sao can? Neu de shellcode trong mot bien/mang thong thuong, no nam o
    //  vung du lieu (.data) chi co R+W, KHONG co X. CPU se tu choi thuc thi
    //  (co che DEP/NX) -> chuong trinh crash. VirtualAlloc voi quyen
    //  PAGE_EXECUTE_READWRITE cho ta vung co san quyen X de chay shellcode.
    // ------------------------------------------------------------------------
    void* exec = VirtualAlloc(
        NULL,                       // lpAddress: de Windows tu chon dia chi
        size,                       // dwSize: kich thuoc vung nho can xin
        MEM_COMMIT | MEM_RESERVE,   // flAllocationType: dat cho + cap phat that
        PAGE_EXECUTE_READWRITE      // flProtect: R + W + X  (tranh DEP/NX)
    );

    if (exec == NULL) {
        printf("VirtualAlloc that bai. Ma loi: %lu\n", GetLastError());
        return 1;
    }

    // ------------------------------------------------------------------------
    //  Buoc 2: Copy shellcode tu mang (vung .data) sang vung vua cap (co X)
    // ------------------------------------------------------------------------
    memcpy(exec, shellcode, size);

    // ------------------------------------------------------------------------
    //  Buoc 3: Ep dia chi vung nho thanh CON TRO HAM roi GOI
    //
    //  'exec' dang la void* (chi la mot dia chi). Ta dinh nghia mot kieu con tro
    //  ham - ham khong tham so, khong tra ve - roi ep 'exec' ve kieu do. Goi
    //  run() chinh la "nhay" toi dia chi dau shellcode de CPU bat dau chay no.
    // ------------------------------------------------------------------------
    typedef void (*ShellcodeFunc)();            // kieu: ham void(), khong tham so
    ShellcodeFunc run = (ShellcodeFunc)exec;    // ep dia chi vung nho -> con tro ham
    run();                                       // chay shellcode

    // ------------------------------------------------------------------------
    //  (Tuy chon) Giai phong vung nho sau khi chay xong
    // ------------------------------------------------------------------------
    VirtualFree(exec, 0, MEM_RELEASE);
    return 0;
}

// ============================================================================
//  BIEN THE (tham khao): thay Buoc 3 bang CreateThread
//
//     DWORD tid;
//     HANDLE h = CreateThread(NULL, 0,
//                             (LPTHREAD_START_ROUTINE)exec,  // ham bat dau = shellcode
//                             NULL, 0, &tid);
//     WaitForSingleObject(h, INFINITE);   // doi shellcode chay xong
//     CloseHandle(h);
//
//  Cach con tro ham (o tren) la don gian nhat de hieu; CreateThread cho shellcode
//  chay tren mot thread rieng. Ca hai deu la "Buoc 3 - chay".
// ============================================================================
