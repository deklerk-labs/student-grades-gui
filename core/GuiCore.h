#ifndef GUI_CORE_H
#define GUI_CORE_H
#include <string>
#include <cstddef>

// Native C++ interface between the Windows Forms UI and SD1 v1.0.
struct ReportSummary {
    std::size_t count, failed, passed;
    double read, sort, split, write, total, peakMiB;
};

ReportSummary createReport(const std::wstring& input, const std::wstring& report,
                           const std::string& container, int strategy, bool median);
void generateInputFile(const std::wstring& path, std::size_t count, unsigned seed);

#endif
