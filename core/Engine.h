#ifndef ENGINE_H
#define ENGINE_H

#include <memory>
#include <string>
#include <vector>

// Everything the user interface needs from the v1.0 code, in plain C++.
// The forms never use Person or the containers directly.
// All text is UTF-8. Functions throw std::exception when something goes wrong.
class Engine {
public:
    enum class View { All, Passed, Failed };
    enum class Order { Name, Surname, FinalPoints };

    Engine();
    ~Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    // Replaces the current students with the ones in the file and returns the
    // number of invalid lines that were skipped. If it throws, nothing changes.
    size_t load(const std::wstring& fileName);
    void add(const std::string& firstName, const std::string& lastName,
             const std::vector<int>& homework, int exam);

    void setMedian(bool median);
    void setOrder(Order order);

    size_t count(View view) const;

    // Table of at most `maxStudents` students.
    std::string table(View view, size_t maxStudents) const;
    void save(const std::wstring& fileName, View view) const;

    // Split time of the current students for every container and strategy.
    std::string speedReport() const;

    static void generateFile(const std::wstring& fileName, size_t count, int homeworkCount);
    static int randomResult();

private:
    struct Data;
    std::unique_ptr<Data> data_;
};

#endif
