#include "processing.h"

std::string process(const Talk talks[], int count) {
    int longest = 0;
    for (int i = 0; i < count; ++i) {
        int duration = talks[i].end - talks[i].start;
        if (duration > longest) {
            longest = duration;
        }
    }

    int hours = longest / 60;
    int minutes = longest % 60;
    std::string result;
    if (hours < 10) {
        result += '0';
    }
    result += std::to_string(hours);
    result += ':';
    if (minutes < 10) {
        result += '0';
    }
    result += std::to_string(minutes);
    return result;
}
