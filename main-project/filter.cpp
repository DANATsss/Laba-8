#include "filter.h"
#include "constants.h"

std::size_t filterTalks(Talk* const* source, std::size_t size, Talk** result, Predicate predicate) {
    std::size_t count = 0;
    for (std::size_t index = 0; index < size; ++index) {
        if (predicate(source[index])) {
            result[count++] = source[index];
        }
    }
    return count;
}

bool isIvanov(const Talk* talk) {
    return talk->surname == "Иванов" && talk->firstName == "Иван" && talk->patronymic == "Иванович";
}

bool isLongerThan15(const Talk* talk) {
    return talk->duration() > DurationThreshold;
}
