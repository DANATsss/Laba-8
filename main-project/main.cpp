#include <iomanip>
#include "file_reader.h"
#include <exception>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

#include "filter.h"
#include "sort.h"
#include <sstream>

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
void showTalks(Talk* const* data, std::size_t size) {
    if (size == 0) {
        std::cout << "Доклады не найдены.\n";
        return;
    }
    for (std::size_t index = 0; index < size; ++index) {
        printTalk(*data[index]);
    }
}

int readChoice(const char* prompt, int maximum) {
    for (std::string line;;) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return 0;
        }
        std::istringstream input(line);
        int command = -1;
        char extra = '\0';
        if (input >> command && !(input >> extra) && command >= 0 && command <= maximum) {
            return command;
        }
        std::cout << "Введите номер пункта меню.\n";
    }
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
        std::vector<Talk*> order;
        order.reserve(talks.size());
        for (Talk& talk : talks) {
            order.push_back(&talk);
        }
        std::vector<Talk*> selected(order.size());
        const Predicate predicates[] = {isIvanov, isLongerThan15};
        const SortTalks methods[] = {heapSort, mergeSort};
        const CompareTalks comparisons[] = {byDurationDescending, bySurnameAndTopic};
        for (;;) {
            switch (readChoice(
                "\n1. Показать все доклады\n"
                "2. Фильтровать доклады\n"
                "3. Сортировать доклады\n"
                "0. Выход\nВыбор: ", 3)) {
            case 0:
                return 0;
            case 1:
                showTalks(order.data(), order.size());
                break;
            case 2: {
                const int criterion = readChoice(
                    "1. Иванов Иван Иванович\n"
                    "2. Длительность больше 15 минут\n"
                    "0. Назад\nКритерий: ", 2);
                if (criterion != 0) {
                    const auto count = filterTalks(order.data(), order.size(),
                                                   selected.data(), predicates[criterion - 1]);
                    showTalks(selected.data(), count);
                }
                break;
            }
            case 3: {
                const int method = readChoice(
                    "1. Пирамидальная сортировка\n"
                    "2. Сортировка слиянием\n"
                    "0. Назад\nМетод: ", 2);
                if (method == 0) {
                    break;
                }
                const int criterion = readChoice(
                    "1. По убыванию длительности\n"
                    "2. По возрастанию фамилии автора и темы\n"
                    "0. Назад\nКритерий: ", 2);
                if (criterion != 0) {
                    methods[method - 1](order.data(), order.size(), comparisons[criterion - 1]);
                    showTalks(order.data(), order.size());
                }
                break;
            }
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
