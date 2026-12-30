#pragma once

namespace StudentPoints {

using namespace System;
using namespace System::Windows::Forms;

// A window that shows read-only text, used for the speed report.
public ref class TextForm : public Form {
public:
    TextForm(String^ title, String^ text) {
        this->SuspendLayout();
        TextBox^ box = gcnew TextBox();
        box->Multiline = true;
        box->ReadOnly = true;
        box->WordWrap = false;
        box->ScrollBars = ScrollBars::Both;
        box->Font = gcnew System::Drawing::Font(L"Consolas", 10.0f);
        box->BackColor = System::Drawing::SystemColors::Window;
        box->Dock = DockStyle::Fill;
        box->Text = text;
        box->Select(0, 0);
        this->Controls->Add(box);

        this->Text = title;
        this->AutoScaleDimensions = System::Drawing::SizeF(96.0f, 96.0f);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
        this->ClientSize = System::Drawing::Size(560, 290);
        this->StartPosition = FormStartPosition::CenterParent;
        this->MinimizeBox = false;
        this->ShowInTaskbar = false;
        this->ResumeLayout(false);
        this->PerformLayout();
    }
};

}  // namespace StudentPoints
