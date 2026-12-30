#pragma once

#include "../author.h"
#include "AddStudentForm.h"
#include "GenerateForm.h"
#include "StudentList.h"
#include "TextForm.h"

namespace StudentPoints {

using namespace System;
using namespace System::Windows::Forms;

public ref class MainForm : public Form {
public:
    MainForm() {
        this->students_ = gcnew StudentList();
        this->show_ = ShowMode::All;
        this->resultFile_ = L"";
        this->dataFile_ = L"";
        this->unsaved_ = false;
        this->CreateControls();
        this->UpdateMenus();
        this->UpdateTable();
    }

private:
    // A TextBox gets slow with very long text, so only the first students are
    // shown. Saved files always contain all of them.
    literal int MaxShown = 10000;
    literal String^ ProgramName = PROGRAM_NAME;

    StudentList^ students_;
    ShowMode show_;
    String^ dataFile_;
    String^ resultFile_;
    bool unsaved_;  // students were added by hand and not saved yet

    TextBox^ table_;
    ToolStripStatusLabel^ countLabel_;
    ToolStripStatusLabel^ resultLabel_;
    ToolStripMenuItem^ saveItem_;
    ToolStripMenuItem^ saveGroupsItem_;
    ToolStripMenuItem^ speedItem_;
    ToolStripMenuItem^ averageItem_;
    ToolStripMenuItem^ medianItem_;
    ToolStripMenuItem^ sortNameItem_;
    ToolStripMenuItem^ sortSurnameItem_;
    ToolStripMenuItem^ sortFinalItem_;
    ToolStripMenuItem^ showAllItem_;
    ToolStripMenuItem^ showPassedItem_;
    ToolStripMenuItem^ showFailedItem_;

    // ---------- Window ----------

    void CreateControls() {
        this->SuspendLayout();
        this->table_ = gcnew TextBox();
        this->table_->Multiline = true;
        this->table_->ReadOnly = true;
        this->table_->WordWrap = false;
        this->table_->ScrollBars = ScrollBars::Both;
        this->table_->Font = gcnew System::Drawing::Font(L"Consolas", 10.0f);
        this->table_->BackColor = System::Drawing::SystemColors::Window;
        this->table_->Dock = DockStyle::Fill;
        this->table_->MaxLength = 0;

        MenuStrip^ menu = gcnew MenuStrip();
        ToolStripMenuItem^ file = this->AddMenu(menu, L"&File");
        this->AddItem(file, L"&Open data file...", gcnew EventHandler(this, &MainForm::OnOpen))
            ->ShortcutKeys = static_cast<Keys>(Keys::Control | Keys::O);
        this->AddItem(file, L"&Choose result file...", gcnew EventHandler(this, &MainForm::OnChooseResult));
        file->DropDownItems->Add(gcnew ToolStripSeparator());
        this->saveItem_ = this->AddItem(file, L"&Save results", gcnew EventHandler(this, &MainForm::OnSave));
        this->saveItem_->ShortcutKeys = static_cast<Keys>(Keys::Control | Keys::S);
        this->saveGroupsItem_ = this->AddItem(file, L"Save &passed and failed to separate files",
                                              gcnew EventHandler(this, &MainForm::OnSaveGroups));

        ToolStripMenuItem^ view = this->AddMenu(menu, L"&View");
        this->averageItem_ = this->AddItem(view, L"Final points by &average", gcnew EventHandler(this, &MainForm::OnMethod));
        this->medianItem_ = this->AddItem(view, L"Final points by &median", gcnew EventHandler(this, &MainForm::OnMethod));
        view->DropDownItems->Add(gcnew ToolStripSeparator());
        this->sortNameItem_ = this->AddItem(view, L"Sort by &name", gcnew EventHandler(this, &MainForm::OnSort));
        this->sortSurnameItem_ = this->AddItem(view, L"Sort by &surname", gcnew EventHandler(this, &MainForm::OnSort));
        this->sortFinalItem_ = this->AddItem(view, L"Sort by final p&oints", gcnew EventHandler(this, &MainForm::OnSort));
        view->DropDownItems->Add(gcnew ToolStripSeparator());
        this->showAllItem_ = this->AddItem(view, L"Show a&ll students", gcnew EventHandler(this, &MainForm::OnShow));
        this->showPassedItem_ = this->AddItem(view, L"Show &passed students", gcnew EventHandler(this, &MainForm::OnShow));
        this->showFailedItem_ = this->AddItem(view, L"Show &failed students", gcnew EventHandler(this, &MainForm::OnShow));
        this->averageItem_->Checked = true;
        this->sortSurnameItem_->Checked = true;
        this->showAllItem_->Checked = true;

        ToolStripMenuItem^ tools = this->AddMenu(menu, L"&Tools");
        this->AddItem(tools, L"&Add student...", gcnew EventHandler(this, &MainForm::OnAddStudent));
        this->AddItem(tools, L"&Generate data file...", gcnew EventHandler(this, &MainForm::OnGenerate));
        this->speedItem_ = this->AddItem(tools, L"&Compare containers and strategies",
                                         gcnew EventHandler(this, &MainForm::OnSpeed));

        ToolStripMenuItem^ program = this->AddMenu(menu, L"&Program");
        this->AddItem(program, L"&About...", gcnew EventHandler(this, &MainForm::OnAbout));
        this->AddItem(program, L"E&xit", gcnew EventHandler(this, &MainForm::OnExit));

        StatusStrip^ status = gcnew StatusStrip();
        this->countLabel_ = gcnew ToolStripStatusLabel();
        this->resultLabel_ = gcnew ToolStripStatusLabel();
        this->resultLabel_->Spring = true;
        this->resultLabel_->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
        status->Items->Add(this->countLabel_);
        status->Items->Add(this->resultLabel_);

        this->Controls->Add(this->table_);  // first, so it fills the space that is left
        this->Controls->Add(status);
        this->Controls->Add(menu);
        this->MainMenuStrip = menu;

        this->AutoScaleDimensions = System::Drawing::SizeF(96.0f, 96.0f);
        this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;
        this->ClientSize = System::Drawing::Size(720, 480);
        this->MinimumSize = System::Drawing::Size(480, 300);
        this->StartPosition = FormStartPosition::CenterScreen;
        try {
            this->Icon = System::Drawing::Icon::ExtractAssociatedIcon(Application::ExecutablePath);
        } catch (ArgumentException^) {
            // Not possible when the program is on a network drive; keep the default icon.
        }
        this->FormClosing += gcnew FormClosingEventHandler(this, &MainForm::OnClosingForm);
        this->ResumeLayout(false);
        this->PerformLayout();
    }

    ToolStripMenuItem^ AddMenu(MenuStrip^ menu, String^ text) {
        ToolStripMenuItem^ item = gcnew ToolStripMenuItem(text);
        menu->Items->Add(item);
        return item;
    }

    ToolStripMenuItem^ AddItem(ToolStripMenuItem^ menu, String^ text, EventHandler^ handler) {
        ToolStripMenuItem^ item = gcnew ToolStripMenuItem(text);
        item->Click += handler;
        menu->DropDownItems->Add(item);
        return item;
    }

    void UpdateTable() {
        int all = this->students_->Count(ShowMode::All);
        if (all == 0) {
            this->table_->Text = L"Choose File > Open data file to read students from a file,\r\n"
                                 L"or Tools > Add student to enter them by hand.";
            this->countLabel_->Text = L"No students";
        } else {
            this->table_->Text = this->students_->Table(this->show_, MaxShown);
            String^ text = String::Format(L"Students: {0:N0}, passed: {1:N0}, failed: {2:N0}", all,
                                          this->students_->Count(ShowMode::Passed),
                                          this->students_->Count(ShowMode::Failed));
            if (this->students_->Count(this->show_) > MaxShown)
                text = String::Concat(text, String::Format(L" (first {0:N0} shown)", MaxShown));
            this->countLabel_->Text = text;
        }
        this->table_->Select(0, 0);
    }

    void UpdateMenus() {
        bool hasStudents = this->students_->Count(ShowMode::All) > 0;
        this->saveItem_->Enabled = hasStudents;
        this->saveGroupsItem_->Enabled = hasStudents;
        this->speedItem_->Enabled = hasStudents;
        if (this->resultFile_->Length == 0)
            this->resultLabel_->Text = L"No result file chosen";
        else
            this->resultLabel_->Text = String::Concat(L"Result file: ", System::IO::Path::GetFileName(this->resultFile_));
        if (this->dataFile_->Length == 0)
            this->Text = ProgramName;
        else
            this->Text = String::Concat(System::IO::Path::GetFileName(this->dataFile_), L" - ", ProgramName);
    }

    void SetBusy(bool busy) {
        System::Windows::Forms::Cursor::Current = busy ? Cursors::WaitCursor : Cursors::Default;
    }

    void ShowError(String^ message) {
        MessageBox::Show(this, message, ProgramName, MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    void ShowMessage(String^ message) {
        MessageBox::Show(this, message, ProgramName, MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    // ---------- Files ----------

    void OpenDataFile(String^ fileName) {
        try {
            this->SetBusy(true);
            int skipped = this->students_->Load(fileName);
            this->dataFile_ = fileName;
            this->unsaved_ = false;
            this->UpdateMenus();
            this->UpdateTable();
            this->SetBusy(false);
            if (skipped > 0)
                this->ShowMessage(String::Format(L"Lines with invalid data that were skipped: {0:N0}", skipped));
        } catch (Exception^ error) {
            this->SetBusy(false);
            this->ShowError(error->Message);
        }
    }

    bool IsDataFile(String^ fileName) {
        return String::Equals(fileName, this->dataFile_, StringComparison::OrdinalIgnoreCase);
    }

    // Returns false if the user pressed Cancel.
    bool ChooseResultFile() {
        SaveFileDialog^ dialog = gcnew SaveFileDialog();
        dialog->Title = L"Choose result file";
        dialog->Filter = L"Text files (*.txt)|*.txt|All files (*.*)|*.*";
        dialog->DefaultExt = L"txt";
        dialog->FileName = L"results.txt";
        dialog->InitialDirectory = Environment::GetFolderPath(Environment::SpecialFolder::MyDocuments);
        if (dialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return false;
        if (this->IsDataFile(dialog->FileName)) {
            this->ShowError(L"This is the data file. Choose another file, so that the data is not lost.");
            return false;
        }
        this->resultFile_ = dialog->FileName;
        this->UpdateMenus();
        return true;
    }

    bool SaveResults() {
        if (this->resultFile_->Length == 0 && !this->ChooseResultFile()) return false;
        if (this->IsDataFile(this->resultFile_)) {
            this->ShowError(L"The result file is also the data file. Choose another result file first.");
            return false;
        }
        try {
            this->SetBusy(true);
            this->students_->Save(this->resultFile_, this->show_);
            this->SetBusy(false);
            this->unsaved_ = false;
            this->resultLabel_->Text = String::Format(L"Saved {0:N0} students to {1}",
                                                      this->students_->Count(this->show_),
                                                      System::IO::Path::GetFileName(this->resultFile_));
            return true;
        } catch (Exception^ error) {
            this->SetBusy(false);
            this->ShowError(error->Message);
            return false;
        }
    }

    // "C:\Work\results.txt" -> "C:\Work\results_passed.txt"
    String^ GroupFileName(String^ suffix) {
        String^ name = String::Concat(System::IO::Path::GetFileNameWithoutExtension(this->resultFile_), suffix,
                                      System::IO::Path::GetExtension(this->resultFile_));
        return System::IO::Path::Combine(System::IO::Path::GetDirectoryName(this->resultFile_), name);
    }

    // Returns true if it is fine to lose the students that were added by hand.
    bool ConfirmLosingStudents() {
        if (!this->unsaved_) return true;
        System::Windows::Forms::DialogResult answer =
            MessageBox::Show(this, L"The students you added are not saved. Save the results now?",
                             ProgramName, MessageBoxButtons::YesNoCancel, MessageBoxIcon::Question);
        if (answer == System::Windows::Forms::DialogResult::Yes) return this->SaveResults();
        return answer == System::Windows::Forms::DialogResult::No;
    }

    // ---------- File menu ----------

    void OnOpen(Object^ sender, EventArgs^ e) {
        if (!this->ConfirmLosingStudents()) return;
        OpenFileDialog^ dialog = gcnew OpenFileDialog();
        dialog->Title = L"Open data file";
        dialog->Filter = L"Text files (*.txt)|*.txt|All files (*.*)|*.*";
        if (dialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
            this->OpenDataFile(dialog->FileName);
    }

    void OnChooseResult(Object^ sender, EventArgs^ e) { this->ChooseResultFile(); }

    void OnSave(Object^ sender, EventArgs^ e) { this->SaveResults(); }

    void OnSaveGroups(Object^ sender, EventArgs^ e) {
        if (this->resultFile_->Length == 0 && !this->ChooseResultFile()) return;
        String^ passed = this->GroupFileName(L"_passed");
        String^ failed = this->GroupFileName(L"_failed");
        if (this->IsDataFile(passed) || this->IsDataFile(failed)) {
            this->ShowError(L"This would overwrite the data file. Choose another result file first.");
            return;
        }
        if (System::IO::File::Exists(passed) || System::IO::File::Exists(failed)) {
            if (MessageBox::Show(this, String::Format(L"Replace the existing files?\r\n\r\n{0}\r\n{1}", passed, failed),
                                 ProgramName, MessageBoxButtons::OKCancel, MessageBoxIcon::Question)
                != System::Windows::Forms::DialogResult::OK) return;
        }
        try {
            this->SetBusy(true);
            this->students_->Save(passed, ShowMode::Passed);
            this->students_->Save(failed, ShowMode::Failed);
            this->SetBusy(false);
            this->unsaved_ = false;
            this->ShowMessage(String::Format(L"Saved:\r\n\r\n{0}\r\n{1}", passed, failed));
        } catch (Exception^ error) {
            this->SetBusy(false);
            this->ShowError(error->Message);
        }
    }

    // ---------- View menu ----------

    void OnMethod(Object^ sender, EventArgs^ e) {
        this->averageItem_->Checked = sender == this->averageItem_;
        this->medianItem_->Checked = sender == this->medianItem_;
        this->SetBusy(true);
        this->students_->SetMedian(this->medianItem_->Checked);
        this->UpdateTable();
        this->SetBusy(false);
    }

    void OnSort(Object^ sender, EventArgs^ e) {
        this->sortNameItem_->Checked = sender == this->sortNameItem_;
        this->sortSurnameItem_->Checked = sender == this->sortSurnameItem_;
        this->sortFinalItem_->Checked = sender == this->sortFinalItem_;
        this->SetBusy(true);
        if (this->sortNameItem_->Checked) this->students_->SetSort(SortMode::Name);
        if (this->sortSurnameItem_->Checked) this->students_->SetSort(SortMode::Surname);
        if (this->sortFinalItem_->Checked) this->students_->SetSort(SortMode::FinalPoints);
        this->UpdateTable();
        this->SetBusy(false);
    }

    void OnShow(Object^ sender, EventArgs^ e) {
        this->showAllItem_->Checked = sender == this->showAllItem_;
        this->showPassedItem_->Checked = sender == this->showPassedItem_;
        this->showFailedItem_->Checked = sender == this->showFailedItem_;
        if (this->showAllItem_->Checked) this->show_ = ShowMode::All;
        if (this->showPassedItem_->Checked) this->show_ = ShowMode::Passed;
        if (this->showFailedItem_->Checked) this->show_ = ShowMode::Failed;
        this->UpdateTable();
    }

    // ---------- Tools menu ----------

    void OnAddStudent(Object^ sender, EventArgs^ e) {
        AddStudentForm^ form = gcnew AddStudentForm(this->students_);
        if (form->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
        this->unsaved_ = true;
        this->UpdateMenus();
        this->UpdateTable();
    }

    void OnGenerate(Object^ sender, EventArgs^ e) {
        GenerateForm^ form = gcnew GenerateForm();
        if (form->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;

        SaveFileDialog^ dialog = gcnew SaveFileDialog();
        dialog->Title = L"Save generated data file";
        dialog->Filter = L"Text files (*.txt)|*.txt|All files (*.*)|*.*";
        dialog->DefaultExt = L"txt";
        dialog->FileName = String::Format(L"students{0}.txt", form->GetCount());
        dialog->InitialDirectory = Environment::GetFolderPath(Environment::SpecialFolder::MyDocuments);
        if (dialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
        try {
            this->SetBusy(true);
            StudentList::GenerateFile(dialog->FileName, form->GetCount(), form->GetHomeworkCount());
            this->SetBusy(false);
        } catch (Exception^ error) {
            this->SetBusy(false);
            this->ShowError(error->Message);
            return;
        }
        if (MessageBox::Show(this, L"The file was generated. Open it now?", ProgramName,
                             MessageBoxButtons::YesNo, MessageBoxIcon::Question)
                == System::Windows::Forms::DialogResult::Yes && this->ConfirmLosingStudents())
            this->OpenDataFile(dialog->FileName);
    }

    void OnSpeed(Object^ sender, EventArgs^ e) {
        try {
            this->SetBusy(true);
            String^ report = this->students_->SpeedReport();
            this->SetBusy(false);
            TextForm^ form = gcnew TextForm(L"Containers and strategies", report);
            form->ShowDialog(this);
        } catch (Exception^ error) {
            this->SetBusy(false);
            this->ShowError(error->Message);
        }
    }

    // ---------- Program menu ----------

    void OnAbout(Object^ sender, EventArgs^ e) {
        String^ version = PROGRAM_VERSION;
        String^ author = AUTHOR_NAME;
        String^ organization = ORGANIZATION;
        String^ text = String::Format(
            L"{0} {1}\r\n\r\n"
            L"Reads students' homework and exam results, calculates final points "
            L"and splits students into passed (5.00 or more) and failed.\r\n\r\n"
            L"Final points = 0.4 x homework (average or median) + 0.6 x exam\r\n\r\n"
            L"Created by {2}, {3}",
            ProgramName, version, author, organization);
        MessageBox::Show(this, text, L"About", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void OnExit(Object^ sender, EventArgs^ e) { this->Close(); }

    void OnClosingForm(Object^ sender, FormClosingEventArgs^ e) {
        if (!this->ConfirmLosingStudents()) e->Cancel = true;
    }
};

}  // namespace StudentPoints
