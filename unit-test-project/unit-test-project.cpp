#include "../main-project/processing.h"

std::string oneTalk() {
    Talk talks[] = {{540, 547, "", "", "", ""}};
    return process(talks, 1);
}

std::string longestInMiddle() {
    Talk talks[] = {
        {540, 555, "", "", "", ""},
        {555, 585, "", "", "", ""},
        {585, 605, "", "", "", ""}
    };
    return process(talks, 3);
}

std::string moreThanAnHour() {
    Talk talks[] = {{595, 660, "", "", "", ""}};
    return process(talks, 1);
}

#ifdef VISUAL_STUDIO_TESTS
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(ProcessingTests) {
public:
    TEST_METHOD(OneTalk) {
        Assert::IsTrue(oneTalk() == "00:07");
    }

    TEST_METHOD(LongestInMiddle) {
        Assert::IsTrue(longestInMiddle() == "00:30");
    }

    TEST_METHOD(MoreThanAnHour) {
        Assert::IsTrue(moreThanAnHour() == "01:05");
    }
};
#else
#include <iostream>

bool check(const char* name, const char* expected, const std::string& actual) {
    bool passed = actual == expected;
    std::cout << (passed ? "PASS " : "FAIL ") << name
              << " | expected " << expected << ", got " << actual << '\n';
    return passed;
}

int main() {
    bool first = check("OneTalk", "00:07", oneTalk());
    bool second = check("LongestInMiddle", "00:30", longestInMiddle());
    bool third = check("MoreThanAnHour", "01:05", moreThanAnHour());
    return first && second && third ? 0 : 1;
}
#endif
