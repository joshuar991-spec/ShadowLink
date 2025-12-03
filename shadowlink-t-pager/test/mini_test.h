#pragma once
#include <vector>
#include <functional>
#include <iostream>
#include <cmath>
#include <string>
#include <sstream>

struct TestCaseEntry { std::string name; std::function<void()> fn; };
inline std::vector<TestCaseEntry>& _get_tests() { static std::vector<TestCaseEntry> t; return t; }

#define TEST_CASE(NAME) \
 static void NAME(); \
 static bool _reg_##NAME = (_get_tests().push_back({#NAME, NAME}), true); \
 static void NAME()

#define REQUIRE(expr) do { if (!(expr)) { std::cerr << "REQUIRE FAILED: " << #expr << " at " << __FILE__ << ":" << __LINE__ << std::endl; return; } } while(0)
#define ASSERT_EQ(a,b) do { if (!((a)==(b))) { std::cerr << "ASSERT_EQ FAILED: " << #a << " != " << #b << " at " << __FILE__ << ":" << __LINE__ << std::endl; return; } } while(0)
#define EXPECT_EQ(a,b) do { if (!((a)==(b))) { std::cerr << "EXPECT_EQ FAILED: " << #a << " != " << #b << " at " << __FILE__ << ":" << __LINE__ << std::endl; } } while(0)
#define ASSERT_NE(a,b) do { if (!((a)!=(b))) { std::cerr << "ASSERT_NE FAILED: " << #a << " == " << #b << " at " << __FILE__ << ":" << __LINE__ << std::endl; return; } } while(0)
#define EXPECT_NE(a,b) do { if (!((a)!=(b))) { std::cerr << "EXPECT_NE FAILED: " << #a << " == " << #b << " at " << __FILE__ << ":" << __LINE__ << std::endl; } } while(0)
#define EXPECT_FLOAT_EQ(a,b) do { if (std::abs((a)-(b)) > 1e-6f) { std::cerr << "EXPECT_FLOAT_EQ FAILED: " << #a << " != " << #b << " at " << __FILE__ << ":" << __LINE__ << std::endl; } } while(0)

static int run_all_tests() {
    int fails = 0;
    for (auto &t : _get_tests()) {
        std::cout << "Running test: " << t.name << std::endl;
        try {
            t.fn();
        } catch (...) {
            std::cerr << "Unhandled exception in test " << t.name << std::endl;
            fails++;
        }
    }
    return fails;
}
