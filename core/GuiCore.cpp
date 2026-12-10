#include "GuiCore.h"
#include "Benchmark.h"
#include <fstream>
#include <stdexcept>

namespace {
void appendFile(std::ostream& out, const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot read group output: " + file.u8string());
    out << in.rdbuf();
    if (in.bad() || !out) throw std::runtime_error("Could not write result report.");
}
}

ReportSummary createReport(const std::wstring& input, const std::wstring& report,
                           const std::string& container, int strategy, bool median) {
    const fs::path source(input), result(report);
    if (source.empty() || result.empty())
        throw std::invalid_argument("Input and result files are required.");
    if (fs::weakly_canonical(source) == fs::weakly_canonical(result))
        throw std::invalid_argument("Choose a result file different from the input file.");
    const auto method = median ? GradeMethod::Median : GradeMethod::Average;
    const auto selected = parseStrategy(std::to_string(strategy));
    fs::path groups = result;
    groups += ".groups";
    if (fs::weakly_canonical(source) == fs::weakly_canonical(groups / "failed.txt") ||
        fs::weakly_canonical(source) == fs::weakly_canonical(groups / "passed.txt"))
        throw std::invalid_argument("Result group files must not overwrite your source data.");
    const auto timing = runBenchmark(container, source, groups, method, selected);

    std::ofstream out(result, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot create report: " + result.u8string());
    out << "STUDENT GRADES - SD1 v1.0 GUI\r\n"
        << "Records: " << timing.count << " | Failed: " << timing.failed
        << " | Passed: " << timing.passed << "\r\n"
        << "Container: " << container << " | Strategy: " << strategyName(selected)
        << " | Grade: " << (median ? "Median" : "Average") << "\r\n\r\n";
    Timings::printHeader(out);
    timing.printCsv(container, selected, out);
    out << "\r\nFAILED (<5.0)\r\n";
    appendFile(out, groups / "failed.txt");
    out << "\r\nPASSED (>=5.0)\r\n";
    appendFile(out, groups / "passed.txt");
    out.close();
    if (!out) throw std::runtime_error("Could not finish saving the report.");
    return {timing.count, timing.failed, timing.passed, timing.read, timing.sort,
            timing.split, timing.write, timing.total, timing.peakTotal};
}

void generateInputFile(const std::wstring& path, std::size_t count, unsigned seed) {
    if (count < 1 || count > 10000000)
        throw std::invalid_argument("Choose a student count between 1 and 10,000,000.");
    generateDataset(fs::path(path), count, seed);
}
