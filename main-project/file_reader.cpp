#include "file_reader.h"
#include "constants.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
int parseTime(const std::string& value) {
    int hours = 0;
    int minutes = 0;
    char separator = '\0';
    std::istringstream input(value);
    if (!(input >> hours >> separator >> minutes) ||
        separator != ':' || hours < 0 || hours > 23 ||
        minutes < 0 || minutes > 59 || input.peek() != std::char_traits<char>::eof()) {
        throw std::runtime_error("некорректное время");
    }
    return hours * 60 + minutes;
}
}

std::vector<Talk> readTalks(const char* filename) {
    std::ifstream input(filename);
    if (!input) {
        throw std::runtime_error(std::string("не удалось открыть файл ") + filename);
    }

    std::vector<Talk> talks;
    for (std::string line; std::getline(input, line);) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (talks.empty() && line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);
        }
        if (line.empty()) {
            continue;
        }
        if (talks.size() == MaxTalks) {
            throw std::runtime_error("в файле больше 100 записей");
        }
        std::size_t characterCount = 0;
        for (const unsigned char byte : line) {
            characterCount += (byte & 0xC0) != 0x80;
        }
        if (characterCount > MaxLineLength) {
            throw std::runtime_error("строка длиннее 200 символов");
        }

        std::istringstream fields(line);
        std::string start;
        std::string end;
        Talk talk;
        if (!(fields >> start >> end >> talk.surname >> talk.firstName >> talk.patronymic) ||
            fields.get() != ' ' || !std::getline(fields, talk.topic) || talk.topic.empty()) {
            throw std::runtime_error("некорректная запись о докладе");
        }
        talk.start = parseTime(start);
        talk.end = parseTime(end);
        if (talk.end < talk.start) {
            throw std::runtime_error("окончание доклада раньше начала");
        }
        talks.push_back(std::move(talk));
    }
    if (input.bad()) {
        throw std::runtime_error("ошибка чтения файла");
    }
    return talks;
}
