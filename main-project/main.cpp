#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "Лабораторная работа № 8. Система контроля версий Git\n"
              << "Вариант 2. Программа конференции\n"
              << "Автор: Ярослав Варламов\n"
              << "Группа: 26ПИнж\n";
    return 0;
}
