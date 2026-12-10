#include <fstream>
#include <iostream>
#include <string>

#include "conference.h"
#include "processing.h"

const int MaxTalks = 100;

// Типы указателей на функции, которые выбираются в меню.
using Filter = bool (*)(const Talk*);
using Compare = int (*)(const Talk*, const Talk*);
using Sort = void (*)(Talk**, int, Compare);

int readTime(std::ifstream& file) {
    int hours, minutes;
    char colon;
    if (!(file >> hours >> colon >> minutes) || colon != ':' ||
        hours < 0 || hours > 23 || minutes < 0 || minutes > 59) {
        return -1;
    }
    return hours * 60 + minutes;
}

int readTalks(const char* filename, Talk talks[]) {
    std::ifstream file(filename);
    if (!file) {
        std::cout << "Не удалось открыть файл " << filename << '\n';
        return -1;
    }
    // Некоторые редакторы записывают три служебных байта в начале UTF-8-файла.
    if (file.peek() == 239) {
        file.ignore(3);
    }

    int count = 0;
    file >> std::ws;
    while (!file.eof()) {
        if (count == MaxTalks) {
            return -1;
        }
        Talk& talk = talks[count];
        talk.start = readTime(file);
        talk.end = readTime(file);
        if (talk.start < 0 || talk.end < talk.start ||
            !(file >> talk.surname >> talk.name >> talk.patronymic) || file.get() != ' ') {
            return -1;
        }
        // Тему читаем до конца строки, потому что внутри неё могут быть пробелы.
        if (!std::getline(file, talk.topic) || talk.topic.empty()) {
            return -1;
        }
        if (talk.topic.back() == '\r') {
            talk.topic.pop_back();
        }
        if (talk.topic.empty()) {
            return -1;
        }
        ++count;
        file >> std::ws;
    }
    return count;
}

int duration(const Talk* talk) {
    return talk->end - talk->start;
}

void printTime(int time) {
    int hours = time / 60;
    int minutes = time % 60;
    if (hours < 10) {
        std::cout << '0';
    }
    std::cout << hours << ':';
    if (minutes < 10) {
        std::cout << '0';
    }
    std::cout << minutes;
}

void printTalks(Talk* talks[], int count) {
    if (count == 0) {
        std::cout << "Доклады не найдены.\n";
    }
    for (int i = 0; i < count; ++i) {
        Talk* talk = talks[i];
        printTime(talk->start);
        std::cout << " - ";
        printTime(talk->end);
        std::cout << " (" << duration(talk) << " мин)  "
                  << talk->surname << ' ' << talk->name << ' ' << talk->patronymic
                  << " — " << talk->topic << '\n';
    }
}

bool isIvanov(const Talk* talk) {
    return talk->surname == "Иванов" && talk->name == "Иван" && talk->patronymic == "Иванович";
}

bool longerThan15(const Talk* talk) {
    return duration(talk) > 15;
}

int filterTalks(Talk* talks[], int count, Talk* result[], Filter matches) {
    int found = 0;
    for (int i = 0; i < count; ++i) {
        if (matches(talks[i])) {
            result[found] = talks[i];
            ++found;
        }
    }
    return found;
}

// Отрицательное число означает, что первый доклад должен стоять раньше второго.
int compareDuration(const Talk* first, const Talk* second) {
    return duration(second) - duration(first);
}

int compareAuthor(const Talk* first, const Talk* second) {
    if (first->surname != second->surname) {
        return first->surname.compare(second->surname);
    }
    if (first->name != second->name) {
        return first->name.compare(second->name);
    }
    if (first->patronymic != second->patronymic) {
        return first->patronymic.compare(second->patronymic);
    }
    return first->topic.compare(second->topic);
}

void siftDown(Talk* talks[], int root, int count, Compare compare) {
    while (2 * root + 1 < count) {
        int child = 2 * root + 1;
        if (child + 1 < count && compare(talks[child], talks[child + 1]) < 0) {
            ++child;
        }
        if (compare(talks[root], talks[child]) >= 0) {
            return;
        }
        Talk* temp = talks[root];
        talks[root] = talks[child];
        talks[child] = temp;
        root = child;
    }
}

void heapSort(Talk* talks[], int count, Compare compare) {
    // Строим кучу, потом ставим её вершину в конец необработанной части.
    for (int i = count / 2 - 1; i >= 0; --i) {
        siftDown(talks, i, count, compare);
    }
    for (int i = count - 1; i > 0; --i) {
        Talk* temp = talks[0];
        talks[0] = talks[i];
        talks[i] = temp;
        siftDown(talks, 0, i, compare);
    }
}

void mergeParts(Talk* talks[], Talk* buffer[], int begin, int end, Compare compare) {
    if (end - begin < 2) {
        return;
    }
    int middle = (begin + end) / 2;
    mergeParts(talks, buffer, begin, middle, compare);
    mergeParts(talks, buffer, middle, end, compare);

    // Берём следующий элемент из той половины, где он должен идти раньше.
    int left = begin, right = middle, index = begin;
    while (left < middle && right < end) {
        if (compare(talks[left], talks[right]) <= 0) {
            buffer[index++] = talks[left++];
        } else {
            buffer[index++] = talks[right++];
        }
    }
    while (left < middle) {
        buffer[index++] = talks[left++];
    }
    while (right < end) {
        buffer[index++] = talks[right++];
    }
    for (int i = begin; i < end; ++i) {
        talks[i] = buffer[i];
    }
}

void mergeSort(Talk* talks[], int count, Compare compare) {
    Talk* buffer[MaxTalks];
    mergeParts(talks, buffer, 0, count, compare);
}

int choose(const char* menu, int maximum) {
    while (true) {
        std::cout << menu;
        int number;
        if (std::cin >> number) {
            std::string rest;
            std::getline(std::cin, rest);
            if (rest.find_first_not_of(" \t\r") == std::string::npos &&
                number >= 0 && number <= maximum) {
                return number;
            }
        } else {
            if (std::cin.eof()) {
                return 0;
            }
            std::cin.clear();
            std::string rest;
            std::getline(std::cin, rest);
        }
        std::cout << "Введите номер пункта меню.\n";
    }
}

int main(int argc, char* argv[]) {
    std::cout << "Лабораторная работа № 9. Модульное тестирование\n"
              << "Вариант 2. Программа конференции\n"
              << "Автор: Ярослав Варламов\nГруппа: 26ПИнж\n";

    const char* filename = "data.txt";
    if (argc > 1) {
        filename = argv[1];
    }
    Talk talks[MaxTalks];
    int count = readTalks(filename, talks);
    if (count < 0) {
        std::cout << "Не удалось прочитать данные. Проверьте формат и число строк.\n";
        return 1;
    }

    Talk* order[MaxTalks];
    for (int i = 0; i < count; ++i) {
        order[i] = &talks[i];
    }
    Filter filters[] = {isIvanov, longerThan15};
    Sort sorts[] = {heapSort, mergeSort};
    Compare comparisons[] = {compareDuration, compareAuthor};

    while (true) {
        int action = choose("\n1. Показать все доклады\n2. Фильтровать доклады\n"
                            "3. Сортировать доклады\n4. Самый длинный доклад\n"
                            "0. Выход\nВыбор: ", 4);
        if (action == 0) {
            return 0;
        }
        if (action == 1) {
            printTalks(order, count);
        } else if (action == 2) {
            int filter = choose("1. Иванов Иван Иванович\n2. Длительность больше 15 минут\n"
                                "0. Назад\nКритерий: ", 2);
            if (filter != 0) {
                Talk* selected[MaxTalks];
                int found = filterTalks(order, count, selected, filters[filter - 1]);
                printTalks(selected, found);
            }
        } else if (action == 3) {
            int method = choose("1. Пирамидальная сортировка\n2. Сортировка слиянием\n"
                                "0. Назад\nМетод: ", 2);
            if (method != 0) {
                int criterion = choose("1. По убыванию длительности\n2. По возрастанию фамилии автора и темы\n"
                                       "0. Назад\nКритерий: ", 2);
                if (criterion != 0) {
                    sorts[method - 1](order, count, comparisons[criterion - 1]);
                    printTalks(order, count);
                }
            }
        } else {
            std::cout << "Длительность самого длинного доклада: "
                      << process(talks, count) << '\n';
        }
    }
}
