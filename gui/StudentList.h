#pragma once

#include <exception>
#include <string>
#include <vector>
#include <vcclr.h>

#include "../core/Engine.h"

namespace StudentPoints {

using namespace System;

// The values are the same as in Engine::View and Engine::Order.
public enum class ShowMode { All, Passed, Failed };
public enum class SortMode { Name, Surname, FinalPoints };

// Connects the forms with the C++ code in Engine: converts text and numbers, and
// turns C++ exceptions into .NET exceptions with the same message.
public ref class StudentList {
public:
    StudentList() : engine_(new Engine()) {}
    ~StudentList() { this->!StudentList(); }
    !StudentList() {
        delete engine_;
        engine_ = nullptr;
    }

    int Load(String^ fileName) {
        try {
            return static_cast<int>(engine_->load(ToWide(fileName)));
        } catch (const std::exception& e) {
            throw gcnew ApplicationException(FromUtf8(e.what()));
        }
    }

    void Add(String^ firstName, String^ lastName, array<int>^ homework, int exam) {
        try {
            std::vector<int> results;
            for (int i = 0; i < homework->Length; ++i) results.push_back(homework[i]);
            engine_->add(ToUtf8(firstName), ToUtf8(lastName), results, exam);
        } catch (const std::exception& e) {
            throw gcnew ApplicationException(FromUtf8(e.what()));
        }
    }

    void SetMedian(bool median) { engine_->setMedian(median); }

    void SetSort(SortMode mode) {
        engine_->setOrder(static_cast<Engine::Order>(static_cast<int>(mode)));
    }

    int Count(ShowMode mode) { return static_cast<int>(engine_->count(ToView(mode))); }

    String^ Table(ShowMode mode, int maxStudents) {
        return FromUtf8(engine_->table(ToView(mode), static_cast<size_t>(maxStudents)));
    }

    void Save(String^ fileName, ShowMode mode) {
        try {
            engine_->save(ToWide(fileName), ToView(mode));
        } catch (const std::exception& e) {
            throw gcnew ApplicationException(FromUtf8(e.what()));
        }
    }

    String^ SpeedReport() {
        try {
            return FromUtf8(engine_->speedReport());
        } catch (const std::exception& e) {
            throw gcnew ApplicationException(FromUtf8(e.what()));
        }
    }

    static void GenerateFile(String^ fileName, int count, int homeworkCount) {
        try {
            Engine::generateFile(ToWide(fileName), static_cast<size_t>(count), homeworkCount);
        } catch (const std::exception& e) {
            throw gcnew ApplicationException(FromUtf8(e.what()));
        }
    }

    static int RandomResult() { return Engine::randomResult(); }

private:
    Engine* engine_;

    static Engine::View ToView(ShowMode mode) {
        return static_cast<Engine::View>(static_cast<int>(mode));
    }

    static std::wstring ToWide(String^ text) {
        pin_ptr<const wchar_t> characters = PtrToStringChars(text);
        return std::wstring(characters, text->Length);
    }

    static std::string ToUtf8(String^ text) {
        array<Byte>^ bytes = System::Text::Encoding::UTF8->GetBytes(text);
        std::string result;
        for (int i = 0; i < bytes->Length; ++i) result += static_cast<char>(bytes[i]);
        return result;
    }

    // The text box needs Windows line endings.
    static String^ FromUtf8(const std::string& text) {
        array<Byte>^ bytes = gcnew array<Byte>(static_cast<int>(text.size()));
        for (int i = 0; i < bytes->Length; ++i) bytes[i] = static_cast<Byte>(text[i]);
        return System::Text::Encoding::UTF8->GetString(bytes)->Replace(L"\n", L"\r\n");
    }
};

}  // namespace StudentPoints
