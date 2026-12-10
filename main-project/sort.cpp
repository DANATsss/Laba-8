#include "sort.h"

#include <tuple>
#include <utility>
#include <vector>

namespace {
void siftDown(Talk** data, std::size_t size, std::size_t root, CompareTalks compare) {
    while (root < size / 2) {
        std::size_t child = 2 * root + 1;
        if (child + 1 < size && compare(data[child], data[child + 1]) < 0) {
            ++child;
        }
        if (compare(data[root], data[child]) >= 0) {
            return;
        }
        std::swap(data[root], data[child]);
        root = child;
    }
}

void mergeRange(Talk** data, Talk** buffer, std::size_t start, std::size_t end, CompareTalks compare) {
    if (end - start < 2) {
        return;
    }
    const std::size_t middle = start + (end - start) / 2;
    mergeRange(data, buffer, start, middle, compare);
    mergeRange(data, buffer, middle, end, compare);

    std::size_t left = start;
    std::size_t right = middle;
    for (std::size_t index = start; index < end; ++index) {
        if (right == end || (left < middle && compare(data[left], data[right]) <= 0)) {
            buffer[index] = data[left++];
        } else {
            buffer[index] = data[right++];
        }
    }
    for (std::size_t index = start; index < end; ++index) {
        data[index] = buffer[index];
    }
}
}

void heapSort(Talk** data, std::size_t size, CompareTalks compare) {
    for (std::size_t index = size / 2; index > 0; --index) {
        siftDown(data, size, index - 1, compare);
    }
    for (std::size_t end = size; end > 1; --end) {
        std::swap(data[0], data[end - 1]);
        siftDown(data, end - 1, 0, compare);
    }
}

void mergeSort(Talk** data, std::size_t size, CompareTalks compare) {
    std::vector<Talk*> buffer(size);
    mergeRange(data, buffer.data(), 0, size, compare);
}

int byDurationDescending(const Talk* first, const Talk* second) {
    return (second->duration() > first->duration()) - (second->duration() < first->duration());
}

int bySurnameAndTopic(const Talk* first, const Talk* second) {
    const auto firstKey = std::tie(first->surname, first->firstName, first->patronymic, first->topic);
    const auto secondKey = std::tie(second->surname, second->firstName, second->patronymic, second->topic);
    return (firstKey > secondKey) - (firstKey < secondKey);
}
