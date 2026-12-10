#include <iomanip>
#include "file_reader.h"
#include <exception>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

namespace {
void printTime(int time) {
    std::cout << std::setfill('0') << std::setw(2) << time / 60 << ':'
              << std::setw(2) << time % 60 << std::setfill(' ');
}

void printTalk(const Talk& talk) {
    printTime(talk.start);
    std::cout << " - ";
    printTime(talk.end);
    std::cout << " (" << talk.duration() << " мин)  "
              << talk.surname << ' ' << talk.firstName << ' ' << talk.patronymic
              << " — " << talk.topic << '\n';
}
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "Лабораторная работа № 8. Система контроля версий Git\n"
              << "Вариант 2. Программа конференции\n"
              << "Автор: Ярослав Варламов\n"
              << "Группа: 26ПИнж\n";
    try {
        auto talks = readTalks(argc > 1 ? argv[1] : "data.txt");
        for (const Talk& talk : talks) {
            printTalk(talk);
        }
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
