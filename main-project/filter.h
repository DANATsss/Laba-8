#pragma once

#include "conference.h"
#include <cstddef>

using Predicate = bool (*)(const Talk*);

std::size_t filterTalks(Talk* const* source, std::size_t size, Talk** result, Predicate predicate);
bool isIvanov(const Talk* talk);
bool isLongerThan15(const Talk* talk);
