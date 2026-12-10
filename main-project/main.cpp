#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

constexpr int MaxTalks = 100;
constexpr int MaxLineLength = 200;

struct Talk {
    int start, end;
    std::string surname, name, patronymic, topic;

    int duration() const { return end - start; }
};

using Filter = bool (*)(const Talk*);
using Compare = int (*)(const Talk*, const Talk*);
using Sort = void (*)(Talk**, int, Compare);

int minutes(const std::string& time) {
    std::istringstream input(time);
    int hours, minutes;
    char colon;
    if (!(input >> hours >> colon >> minutes) || colon != ':' ||
        hours < 0 || hours > 23 || minutes < 0 || minutes > 59 ||
        input.peek() != std::char_traits<char>::eof()) {
        return -1;
    }
    return hours * 60 + minutes;
}

int readTalks(const char* filename, Talk talks[]) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Не удалось открыть файл " << filename << '\n';
        return -1;
    }

    int count = 0;
    for (std::string line; std::getline(file, line);) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (count == 0 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);
        }
        if (line.empty()) {
            continue;
        }

        int length = 0;
        for (unsigned char byte : line) {
            // В UTF-8 продолжение символа не увеличивает число символов.
            if ((byte & 0xC0) != 0x80) {
                ++length;
            }
        }
        if (count == MaxTalks || length > MaxLineLength) {
            std::cerr << "Допустимо до 100 записей по 200 символов.\n";
            return -1;
        }

        Talk& talk = talks[count];
        std::istringstream fields(line);
        std::string start, end;
        if (!(fields >> start >> end >> talk.surname >> talk.name >> talk.patronymic) ||
            fields.get() != ' ' || !std::getline(fields, talk.topic) || talk.topic.empty()) {
            std::cerr << "Некорректная запись о докладе.\n";
            return -1;
        }
        talk.start = minutes(start);
        talk.end = minutes(end);
        if (talk.start < 0 || talk.end < talk.start) {
            std::cerr << "Некорректное время доклада.\n";
            return -1;
        }
        ++count;
    }
    if (file.bad()) {
        std::cerr << "Ошибка чтения файла.\n";
        return -1;
    }
    return count;
}

void printTime(int time) {
    std::cout << std::setfill('0') << std::setw(2) << time / 60 << ':'
              << std::setw(2) << time % 60 << std::setfill(' ');
}

void printTalks(Talk* const talks[], int count) {
    if (count == 0) {
        std::cout << "Доклады не найдены.\n";
    }
    for (int i = 0; i < count; ++i) {
        const Talk& talk = *talks[i];
        printTime(talk.start);
        std::cout << " - ";
        printTime(talk.end);
        std::cout << " (" << talk.duration() << " мин)  "
                  << talk.surname << ' ' << talk.name << ' ' << talk.patronymic
                  << " — " << talk.topic << '\n';
    }
}

bool isIvanov(const Talk* talk) {
    return talk->surname == "Иванов" && talk->name == "Иван" && talk->patronymic == "Иванович";
}

bool longerThan15(const Talk* talk) {
    return talk->duration() > 15;
}

int filterTalks(Talk* const talks[], int count, Talk* result[], Filter matches) {
    int found = 0;
    for (int i = 0; i < count; ++i) {
        if (matches(talks[i])) {
            result[found++] = talks[i];
        }
    }
    return found;
}

int compareDuration(const Talk* first, const Talk* second) {
    return second->duration() - first->duration();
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
        std::swap(talks[root], talks[child]);
        root = child;
    }
}

void heapSort(Talk* talks[], int count, Compare compare) {
    for (int root = count / 2 - 1; root >= 0; --root) {
        siftDown(talks, root, count, compare);
    }
    for (int last = count - 1; last > 0; --last) {
        std::swap(talks[0], talks[last]);
        siftDown(talks, 0, last, compare);
    }
}

void mergeRange(Talk* talks[], Talk* buffer[], int begin, int end, Compare compare) {
    if (end - begin < 2) {
        return;
    }
    const int middle = (begin + end) / 2;
    mergeRange(talks, buffer, begin, middle, compare);
    mergeRange(talks, buffer, middle, end, compare);

    int left = begin, right = middle;
    for (int i = begin; i < end; ++i) {
        if (right == end || (left < middle && compare(talks[left], talks[right]) <= 0)) {
            buffer[i] = talks[left++];
        } else {
            buffer[i] = talks[right++];
        }
    }
    for (int i = begin; i < end; ++i) {
        talks[i] = buffer[i];
    }
}

void mergeSort(Talk* talks[], int count, Compare compare) {
    Talk* buffer[MaxTalks];
    mergeRange(talks, buffer, 0, count, compare);
}

int choose(const char* menu, int maximum) {
    while (true) {
        std::cout << menu;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 0;
        }
        int choice;
        char extra;
        std::istringstream input(line);
        if (input >> choice && !(input >> extra) && choice >= 0 && choice <= maximum) {
            return choice;
        }
        std::cout << "Введите номер пункта меню.\n";
    }
}

int main(int argc, char* argv[]) {
    std::cout << "Лабораторная работа № 8. Система контроля версий Git\n"
              << "Вариант 2. Программа конференции\n"
              << "Автор: Ярослав Варламов\n"
              << "Группа: 26ПИнж\n";

    Talk talks[MaxTalks];
    const int count = readTalks(argc > 1 ? argv[1] : "data.txt", talks);
    if (count < 0) {
        return 1;
    }

    Talk* order[MaxTalks];
    for (int i = 0; i < count; ++i) {
        order[i] = &talks[i];
    }

    const Filter filters[] = {isIvanov, longerThan15};
    const Sort sorts[] = {heapSort, mergeSort};
    const Compare comparisons[] = {compareDuration, compareAuthor};

    while (true) {
        const int action = choose("\n1. Показать все доклады\n2. Фильтровать доклады\n"
                                  "3. Сортировать доклады\n0. Выход\nВыбор: ", 3);
        switch (action) {
        case 0:
            return 0;
        case 1:
            printTalks(order, count);
            break;
        case 2: {
            const int filter = choose("1. Иванов Иван Иванович\n2. Длительность больше 15 минут\n"
                                      "0. Назад\nКритерий: ", 2);
            if (filter != 0) {
                Talk* selected[MaxTalks];
                const int found = filterTalks(order, count, selected, filters[filter - 1]);
                printTalks(selected, found);
            }
            break;
        }
        case 3: {
            const int method = choose("1. Пирамидальная сортировка\n2. Сортировка слиянием\n"
                                      "0. Назад\nМетод: ", 2);
            if (method == 0) {
                break;
            }
            const int criterion = choose("1. По убыванию длительности\n2. По возрастанию фамилии автора и темы\n"
                                         "0. Назад\nКритерий: ", 2);
            if (criterion != 0) {
                sorts[method - 1](order, count, comparisons[criterion - 1]);
                printTalks(order, count);
            }
            break;
        }
        }
    }
}
