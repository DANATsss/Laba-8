#pragma once

#include "conference.h"
#include <cstddef>

using CompareTalks = int (*)(const Talk*, const Talk*);
using SortTalks = void (*)(Talk**, std::size_t, CompareTalks);

void heapSort(Talk** data, std::size_t size, CompareTalks compare);
void mergeSort(Talk** data, std::size_t size, CompareTalks compare);
int byDurationDescending(const Talk* first, const Talk* second);
int bySurnameAndTopic(const Talk* first, const Talk* second);
