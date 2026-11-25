/*
 * utf8_console.h —— 由编译参数 -include 强制包含（MinGW/GCC + Windows 专用）
 *
 * 作用：程序启动时（main 之前）把当前控制台的输入/输出代码页切到 UTF-8(65001)。
 * 这样即使程序被系统放进默认 936(GBK) 的新控制台窗口，printf/cout 输出的中文也不乱码。
 */
#ifndef UTF8_CONSOLE_H
#define UTF8_CONSOLE_H

#ifdef _WIN32

#ifdef __cplusplus
extern "C" {
#endif

__declspec(dllimport) int __stdcall SetConsoleOutputCP(unsigned int code_page);
__declspec(dllimport) int __stdcall SetConsoleCP(unsigned int code_page);

#ifdef __cplusplus
}
#endif

__attribute__((constructor))
static void __force_utf8_console(void) {
    SetConsoleOutputCP(65001u);
    SetConsoleCP(65001u);
}

#endif

#endif
