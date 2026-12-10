#include "file_reader.h"
#include <exception>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "Лабораторная работа № 8. Система контроля версий Git\n"
              << "Вариант 2. Программа конференции\n"
              << "Автор: Ярослав Варламов\n";
    try {
        auto talks = readTalks(argc > 1 ? argv[1] : "data.txt");
        for (const Talk& talk : talks) {
            std::cout << talk.topic << '\n';
        }
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
