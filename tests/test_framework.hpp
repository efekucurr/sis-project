#pragma once

#include <exception>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct TestCase {
    std::string name;
    std::function<void()> body;
};

struct TestFailure {
    std::string message;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(const std::string& name, std::function<void()> body) {
        registry().push_back({name, std::move(body)});
    }
};

#define TEST(name)                          \
    static void name();                     \
    static Registrar registrar_##name(#name, name); \
    static void name()

#define CHECK(condition)                                                              \
    do {                                                                              \
        if (!(condition)) {                                                           \
            throw TestFailure{std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                              " CHECK failed: " #condition};                          \
        }                                                                             \
    } while (false)

#define CHECK_THROWS(expression)                                                      \
    do {                                                                              \
        bool thrown = false;                                                          \
        try {                                                                         \
            expression;                                                               \
        } catch (const std::exception&) {                                             \
            thrown = true;                                                            \
        }                                                                             \
        if (!thrown) {                                                                \
            throw TestFailure{std::string(__FILE__) + ":" + std::to_string(__LINE__) + \
                              " expected an exception: " #expression};                \
        }                                                                             \
    } while (false)

inline int run_all_tests() {
    int failed = 0;
    for (const auto& test : registry()) {
        try {
            test.body();
            std::cout << "[ PASS ] " << test.name << std::endl;
        } catch (const TestFailure& failure) {
            ++failed;
            std::cout << "[ FAIL ] " << test.name << " - " << failure.message << std::endl;
        } catch (const std::exception& e) {
            ++failed;
            std::cout << "[ FAIL ] " << test.name << " - unexpected exception: " << e.what()
                      << std::endl;
        }
    }
    std::cout << registry().size() - failed << "/" << registry().size() << " tests passed"
              << std::endl;
    return failed == 0 ? 0 : 1;
}
