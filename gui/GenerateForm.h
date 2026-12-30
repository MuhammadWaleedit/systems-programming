#pragma once

namespace StudentPoints {

using namespace System;
using namespace System::Windows::Forms;

// Asks how many random students to generate.
public ref class GenerateForm : public Form {
public:
    GenerateForm() {
        this->SuspendLayout();
        this->countBox_ = this->AddNumber(L"Number of students:", 15, 10000000, 1000);
        this->countBox_->ThousandsSeparator = true;
        this->homeworkBox_ = this->AddNumber(L"Homework results per student:", 49, 20, 7);

        Button^ next = gcnew Button();
        next->Text = L"Choose file...";
        next->Location = System::Drawing::Point(128, 92);
        next->Size = System::Drawing::Size(104, 28);
        next->DialogResult = System::Windows::Forms::DialogResult::OK;
        this->Controls->Add(next);

        Button^ cancel = gcnew Button();
        cancel->Text = L"Cancel";
        cancel->Location = System::Drawing::Point(240, 92);
        cancel->Size = System::Drawing::Size(88, 28);
        cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        this->Controls->Add(cancel);

        this->Text = L"Generate data file";
        this->AcceptButton = next;
        this->CancelButton = cancel;
        this->AutoScaleDimensions = System::Drawing::SizeF(96.0f, 96.0f);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
        this->ClientSize = System::Drawing::Size(343, 134);
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
        this->StartPosition = FormStartPosition::CenterParent;
        this->MaximizeBox = false;
        this->MinimizeBox = false;
        this->ShowInTaskbar = false;
        this->ResumeLayout(false);
        this->PerformLayout();
    }

    int GetCount() { return Decimal::ToInt32(this->countBox_->Value); }
    int GetHomeworkCount() { return Decimal::ToInt32(this->homeworkBox_->Value); }

private:
    NumericUpDown^ countBox_;
    NumericUpDown^ homeworkBox_;

    NumericUpDown^ AddNumber(String^ text, int top, int maximum, int value) {
        Label^ label = gcnew Label();
        label->Text = text;
        label->Location = System::Drawing::Point(12, top + 3);
        label->Size = System::Drawing::Size(200, 20);
        this->Controls->Add(label);

        NumericUpDown^ box = gcnew NumericUpDown();
        box->Minimum = Decimal(1);
        box->Maximum = Decimal(maximum);
        box->Value = Decimal(value);
        box->Location = System::Drawing::Point(218, top);
        box->Width = 110;
        this->Controls->Add(box);
        return box;
    }
};

}  // namespace StudentPoints
