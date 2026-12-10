#include "../core/GuiCore.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>

std::string read(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    assert(in);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

int main() {
    namespace fs = std::filesystem;
    fs::create_directories("test-output");
    std::string expectedFailed, expectedPassed;
    for (const std::string container : {"vector", "list", "deque"}) {
        for (int strategy = 1; strategy <= 3; ++strategy) {
            const auto report = fs::path("test-output") /
                (container + "-" + std::to_string(strategy) + ".txt");
            const auto result = createReport(L"Students.txt", report.wstring(), container, strategy, false);
            assert(result.count == 5 && result.failed == 1 && result.passed == 4);
            auto group = report;
            group += ".groups";
            const auto failed = read(group / "failed.txt");
            const auto passed = read(group / "passed.txt");
            assert(failed.find("Name4") != std::string::npos);
            assert(passed.find("8.84") != std::string::npos);
            if (expectedFailed.empty()) { expectedFailed = failed; expectedPassed = passed; }
            assert(failed == expectedFailed && passed == expectedPassed);
            assert(read(report).find("PASSED (>=5.0)") != std::string::npos);
        }
    }
    const auto median = createReport(L"Students.txt", L"test-output/median.txt", "list", 2, true);
    assert(median.count == 5);
    assert(read("test-output/median.txt").find("9.00") != std::string::npos);
    generateInputFile(L"test-output/random.txt", 100, 42);
    const auto random = createReport(L"test-output/random.txt", L"test-output/random-result.txt", "deque", 2, false);
    assert(random.count == 100 && random.failed + random.passed == 100);
    bool error = false;
    try { createReport(L"Students.txt", L"Students.txt", "vector", 1, false); }
    catch (const std::invalid_argument&) { error = true; }
    assert(error);
    std::ofstream bom("test-output/bom.txt", std::ios::binary);
    bom << "\xEF\xBB\xBF" << "Name Surname HW1 Exam\nName Surname 5 5\n";
    bom.close();
    const auto boundary = createReport(L"test-output/bom.txt", L"test-output/boundary.txt", "list", 2, false);
    assert(boundary.count == 1 && boundary.passed == 1);
    std::cout << "All GUI core integration tests passed.\n";
}
