#pragma once

#include "StudentList.h"

namespace StudentPoints {

using namespace System;
using namespace System::Windows::Forms;

// Asks for the data of one student and adds the student to the list.
public ref class AddStudentForm : public Form {
public:
    AddStudentForm(StudentList^ students) {
        this->students_ = students;
        this->SuspendLayout();

        this->AddLabel(L"Name:", 18);
        this->nameBox_ = gcnew TextBox();
        this->AddInput(this->nameBox_, 15);

        this->AddLabel(L"Surname:", 50);
        this->surnameBox_ = gcnew TextBox();
        this->AddInput(this->surnameBox_, 47);

        this->AddLabel(L"Homework (1-10):", 82);
        this->homeworkBox_ = gcnew TextBox();
        this->AddInput(this->homeworkBox_, 79);

        Label^ hint = gcnew Label();
        hint->Text = L"Separate results with spaces, for example: 8 9 10";
        hint->Location = System::Drawing::Point(127, 104);
        hint->Size = System::Drawing::Size(290, 18);
        hint->ForeColor = System::Drawing::SystemColors::GrayText;
        this->Controls->Add(hint);

        this->AddLabel(L"Exam (1-10):", 131);
        this->examBox_ = gcnew NumericUpDown();
        this->examBox_->Minimum = Decimal(1);
        this->examBox_->Maximum = Decimal(10);
        this->AddInput(this->examBox_, 128);
        this->examBox_->Width = 60;

        Button^ random = gcnew Button();
        random->Text = L"Random results";
        random->Location = System::Drawing::Point(15, 172);
        random->Size = System::Drawing::Size(120, 28);
        random->Click += gcnew EventHandler(this, &AddStudentForm::OnRandom);
        this->Controls->Add(random);

        Button^ add = gcnew Button();
        add->Text = L"Add";
        add->Location = System::Drawing::Point(235, 172);
        add->Size = System::Drawing::Size(88, 28);
        add->Click += gcnew EventHandler(this, &AddStudentForm::OnAdd);
        this->Controls->Add(add);

        Button^ cancel = gcnew Button();
        cancel->Text = L"Cancel";
        cancel->Location = System::Drawing::Point(331, 172);
        cancel->Size = System::Drawing::Size(88, 28);
        cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        this->Controls->Add(cancel);

        this->Text = L"Add student";
        this->AcceptButton = add;
        this->CancelButton = cancel;
        this->AutoScaleDimensions = System::Drawing::SizeF(96.0f, 96.0f);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
        this->ClientSize = System::Drawing::Size(434, 214);
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
        this->StartPosition = FormStartPosition::CenterParent;
        this->MaximizeBox = false;
        this->MinimizeBox = false;
        this->ShowInTaskbar = false;
        this->ResumeLayout(false);
        this->PerformLayout();
    }

private:
    StudentList^ students_;
    TextBox^ nameBox_;
    TextBox^ surnameBox_;
    TextBox^ homeworkBox_;
    NumericUpDown^ examBox_;

    void AddLabel(String^ text, int top) {
        Label^ label = gcnew Label();
        label->Text = text;
        label->Location = System::Drawing::Point(12, top);
        label->Size = System::Drawing::Size(112, 20);
        this->Controls->Add(label);
    }

    void AddInput(Control^ input, int top) {
        input->Location = System::Drawing::Point(130, top);
        input->Width = 289;
        this->Controls->Add(input);
    }

    void OnRandom(Object^ sender, EventArgs^ e) {
        String^ results = L"";
        for (int i = 0; i < 5; ++i)
            results = String::Concat(results, Convert::ToString(StudentList::RandomResult()), L" ");
        this->homeworkBox_->Text = results->Trim();
        this->examBox_->Value = Decimal(StudentList::RandomResult());
    }

    void OnAdd(Object^ sender, EventArgs^ e) {
        array<wchar_t>^ separators = {L' ', L',', L';'};
        array<String^>^ parts =
            this->homeworkBox_->Text->Split(separators, StringSplitOptions::RemoveEmptyEntries);
        array<int>^ homework = gcnew array<int>(parts->Length);
        for (int i = 0; i < parts->Length; ++i) {
            int result = 0;
            if (!Int32::TryParse(parts[i], result)) {
                this->ShowError(String::Format(L"\"{0}\" is not a number.", parts[i]));
                this->homeworkBox_->Focus();
                return;
            }
            homework[i] = result;
        }
        if (homework->Length == 0) {
            this->ShowError(L"Enter at least one homework result.");
            this->homeworkBox_->Focus();
            return;
        }
        try {
            this->students_->Add(this->nameBox_->Text->Trim(), this->surnameBox_->Text->Trim(),
                                 homework, Decimal::ToInt32(this->examBox_->Value));
            this->DialogResult = System::Windows::Forms::DialogResult::OK;
        } catch (Exception^ error) {
            this->ShowError(error->Message);
        }
    }

    void ShowError(String^ message) {
        MessageBox::Show(this, message, L"Add student", MessageBoxButtons::OK, MessageBoxIcon::Warning);
    }
};

}  // namespace StudentPoints
