#pragma once

#include <string>

struct Talk {
    int start{};
    int end{};
    std::string surname;
    std::string firstName;
    std::string patronymic;
    std::string topic;

    int duration() const { return end - start; }
};
