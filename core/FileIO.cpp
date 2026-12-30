#include "FileIO.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>

namespace {
const size_t kBufferSize = 1 << 20;  // write in 1 MB chunks

// Adds text and spaces up to `width` characters, always at least one space.
// Counts UTF-8 characters, not bytes, so names with accented letters stay aligned.
void appendColumn(std::string& buffer, const std::string& text, size_t width) {
    size_t length = 0;
    for (char c : text)
        if ((static_cast<unsigned char>(c) & 0xC0) != 0x80) ++length;
    buffer += text;
    buffer.append(length < width ? width - length : 1, ' ');
}
}  // namespace

void parseLine(const std::string& line, std::string& firstName, std::string& lastName,
               std::vector<int>& results) {
    const char* p = line.c_str();
    auto skipSpaces = [&p]() {
        while (*p != '\0' && std::isspace(static_cast<unsigned char>(*p))) ++p;
    };
    auto readWord = [&p, &skipSpaces]() {
        skipSpaces();
        const char* start = p;
        while (*p != '\0' && !std::isspace(static_cast<unsigned char>(*p))) ++p;
        return std::string(start, p);
    };

    firstName = readWord();
    lastName = readWord();
    if (firstName.empty() || lastName.empty())
        throw std::invalid_argument("Missing name or surname");

    results.clear();
    while (true) {
        skipSpaces();
        if (*p == '\0') break;
        char* end = nullptr;
        long value = std::strtol(p, &end, 10);
        if (end == p) throw std::invalid_argument("Not a number in line: " + line);
        results.push_back(static_cast<int>(value));
        p = end;
    }
    if (results.size() < 2)
        throw std::invalid_argument("Line needs at least one homework result and an exam result");
}

void flushBuffer(std::ofstream& file, std::string& buffer, bool force) {
    if (force || buffer.size() >= kBufferSize) {
        file.write(buffer.data(), buffer.size());
        buffer.clear();
    }
}

void generateStudentFile(const std::filesystem::path& fileName, size_t count, int homeworkCount) {
    std::ofstream file(fileName, std::ios::binary);
    if (!file) throw std::runtime_error("Cannot create file " + fileName.u8string());

    std::string buffer;
    buffer.reserve(kBufferSize + 256);
    char text[64];

    std::snprintf(text, sizeof(text), "%-16s%-17s", "Name", "Surname");
    buffer += text;
    for (int i = 1; i <= homeworkCount; ++i) {
        std::snprintf(text, sizeof(text), "%5s", ("HW" + std::to_string(i)).c_str());
        buffer += text;
    }
    buffer += " Exam\n";

    for (size_t i = 1; i <= count; ++i) {
        int length = std::snprintf(text, sizeof(text), "Name%-12zuSurname%-10zu", i, i);
        buffer.append(text, length);
        for (int j = 0; j <= homeworkCount; ++j) {  // homework results + exam
            length = std::snprintf(text, sizeof(text), "%5d", randomResult());
            buffer.append(text, length);
        }
        buffer += '\n';
        flushBuffer(file, buffer, false);
    }
    flushBuffer(file, buffer, true);
    if (!file) throw std::runtime_error("Failed writing to file " + fileName.u8string());
}

std::string outputHeader(Method method) {
    std::string header;
    appendColumn(header, "Name", 16);
    appendColumn(header, "Surname", 17);
    header += method == Method::Average ? "Final (Avg.)" : "Final (Med.)";
    return header + "  Result\n";
}

void appendOutputLine(std::string& buffer, const Person& person, Method method) {
    appendColumn(buffer, person.firstName(), 16);
    appendColumn(buffer, person.lastName(), 17);
    char text[32];
    int length = std::snprintf(text, sizeof(text), "%12.2f", person.finalPoints(method));
    buffer.append(text, length);
    buffer += person.finalPoints(method) < kPassMark ? "  Failed\n" : "  Passed\n";
}
