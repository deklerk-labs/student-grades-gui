#pragma once

// C++/CLI Windows Forms, not C#. All grading and categorization is native C++.
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>
#include <msclr/marshal_cppstd.h>
#include "../core/GuiCore.h"
#include <exception>
#include <string>

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::IO;
using namespace System::Text;
using namespace System::Windows::Forms;

ref class GradeJob sealed {
public:
    String^ Input;
    String^ Result;
    String^ Container;
    int Strategy;
    bool Median;
    bool TemporaryInput;
};

public ref class MainForm sealed : public Form {
private:
    MenuStrip^ menu;
    TextBox^ inputBox;
    TextBox^ resultBox;
    ComboBox^ containerBox;
    ComboBox^ strategyBox;
    ComboBox^ methodBox;
    Label^ status;
    Label^ sourceLabel;
    Label^ resultLabel;
    Button^ calculateButton;
    Button^ openButton;
    Button^ saveButton;
    Button^ chooseButton;
    Button^ generateButton;
    BackgroundWorker^ worker;
    String^ sourcePath;
    String^ resultPath;
    bool previewOnly;
    bool loadingText;
    bool dirty;
    literal int PreviewLimit = 100000;
    literal int EditLimit = 2000000;

    static std::wstring NativePath(String^ path) {
        return msclr::interop::marshal_as<std::wstring>(path);
    }

    static String^ Preview(String^ path, int limit, bool% truncated) {
        StreamReader^ reader = gcnew StreamReader(path, Encoding::UTF8, true);
        try {
            array<Char>^ buffer = gcnew array<Char>(limit);
            int count = reader->ReadBlock(buffer, 0, limit);
            truncated = !reader->EndOfStream;
            return gcnew String(buffer, 0, count);
        } finally {
            delete reader;
        }
    }

    static bool SamePath(String^ a, String^ b) {
        return !String::IsNullOrEmpty(a) && !String::IsNullOrEmpty(b) &&
            String::Equals(Path::GetFullPath(a), Path::GetFullPath(b), StringComparison::OrdinalIgnoreCase);
    }

    ToolStripMenuItem^ Item(String^ text, EventHandler^ callback) {
        ToolStripMenuItem^ item = gcnew ToolStripMenuItem(text);
        item->Click += callback;
        return item;
    }

    Button^ ActionButton(String^ text, EventHandler^ callback) {
        Button^ button = gcnew Button();
        button->Text = text;
        button->AutoSize = true;
        button->Padding = System::Windows::Forms::Padding(6, 3, 6, 3);
        button->Click += callback;
        return button;
    }

    Label^ Caption(String^ text) {
        Label^ label = gcnew Label();
        label->Text = text;
        label->AutoSize = true;
        label->Margin = System::Windows::Forms::Padding(8, 9, 2, 0);
        return label;
    }

    ComboBox^ Choice(array<String^>^ options, int index, int width) {
        ComboBox^ box = gcnew ComboBox();
        box->DropDownStyle = ComboBoxStyle::DropDownList;
        box->Width = width;
        for each (String^ option in options) box->Items->Add(option);
        box->SelectedIndex = index;
        return box;
    }

    TextBox^ Editor(bool readOnly) {
        TextBox^ box = gcnew TextBox();
        box->Multiline = true;
        box->ScrollBars = ScrollBars::Both;
        box->WordWrap = false;
        box->MaxLength = 0;
        box->Dock = DockStyle::Fill;
        box->Font = gcnew System::Drawing::Font("Consolas", 10);
        box->ReadOnly = readOnly;
        box->AcceptsReturn = true;
        return box;
    }

    void Error(String^ message) {
        MessageBox::Show(this, message, "Student Grades - error", MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    void SetInput(String^ text, String^ path, bool onlyPreview) {
        loadingText = true;
        try {
            inputBox->Text = text->Replace("\r\n", "\n")->Replace("\n", "\r\n");
            inputBox->ReadOnly = onlyPreview;
            sourcePath = path;
            previewOnly = onlyPreview;
            dirty = false;
            sourceLabel->Text = path == nullptr ? "Editable sample / unsaved data" : path;
            if (onlyPreview) sourceLabel->Text += "  [preview; full file is used]";
            resultBox->Clear();
            status->Text = onlyPreview ? "Large file loaded. Full file will be processed." : "Input ready. Edit grades or calculate.";
        } finally {
            loadingText = false;
        }
    }

    void LoadInput(String^ path) {
        bool limited = false;
        String^ text = Preview(path, EditLimit, limited);
        if (limited) {
            bool ignored = false;
            text = Preview(path, PreviewLimit, ignored);
        }
        SetInput(text, path, limited);
    }

    bool DiscardOrSave() {
        if (!dirty) return true;
        System::Windows::Forms::DialogResult answer = MessageBox::Show(this,
            "Save your edited student data before continuing?", "Unsaved data",
            MessageBoxButtons::YesNoCancel, MessageBoxIcon::Question);
        if (answer == System::Windows::Forms::DialogResult::Cancel) return false;
        return answer != System::Windows::Forms::DialogResult::Yes || SaveInput();
    }

    bool SaveInput() {
        SaveFileDialog^ dialog = gcnew SaveFileDialog();
        dialog->Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*";
        dialog->DefaultExt = "txt";
        dialog->AddExtension = true;
        dialog->OverwritePrompt = true;
        dialog->FileName = "Students.txt";
        try {
            if (dialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return false;
            if (previewOnly) {
                if (!SamePath(sourcePath, dialog->FileName))
                    File::Copy(sourcePath, dialog->FileName, true);
            } else {
                File::WriteAllText(dialog->FileName, inputBox->Text, gcnew UTF8Encoding(false));
            }
            sourcePath = dialog->FileName;
            sourceLabel->Text = sourcePath + (previewOnly ? "  [preview; full file is used]" : "");
            dirty = false;
            status->Text = "Student input saved.";
            return true;
        } catch (Exception^ ex) {
            Error(ex->Message);
            return false;
        } finally {
            delete dialog;
        }
    }

    bool ChooseResult() {
        SaveFileDialog^ dialog = gcnew SaveFileDialog();
        dialog->Filter = "Text report (*.txt)|*.txt|All files (*.*)|*.*";
        dialog->DefaultExt = "txt";
        dialog->AddExtension = true;
        dialog->OverwritePrompt = true;
        dialog->FileName = "Results.txt";
        try {
            if (dialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return false;
            if (SamePath(sourcePath, dialog->FileName)) {
                Error("The result file must not overwrite your student input.");
                return false;
            }
            resultPath = dialog->FileName;
            resultLabel->Text = resultPath;
            return true;
        } finally {
            delete dialog;
        }
    }

    void OnEdit(Object^, EventArgs^) {
        if (!loadingText && !previewOnly) {
            dirty = true;
            status->Text = "Edited input. Save or calculate.";
        }
    }

    void OnOpen(Object^, EventArgs^) {
        if (!DiscardOrSave()) return;
        OpenFileDialog^ dialog = gcnew OpenFileDialog();
        dialog->Filter = "Student text files (*.txt)|*.txt|All files (*.*)|*.*";
        dialog->CheckFileExists = true;
        try {
            if (dialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) LoadInput(dialog->FileName);
        } catch (Exception^ ex) {
            Error(ex->Message);
        } finally {
            delete dialog;
        }
    }

    void OnSave(Object^, EventArgs^) { SaveInput(); }
    void OnChoose(Object^, EventArgs^) { ChooseResult(); }

    void OnGenerate(Object^, EventArgs^) {
        if (!DiscardOrSave()) return;
        Form^ dialog = gcnew Form();
        dialog->Text = "Generate random student grades";
        dialog->StartPosition = FormStartPosition::CenterParent;
        dialog->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
        dialog->ClientSize = Drawing::Size(320, 130);
        dialog->MaximizeBox = false;
        dialog->MinimizeBox = false;
        Label^ label = gcnew Label();
        label->Text = "Number of students (1 - 10,000,000)";
        label->AutoSize = true;
        label->Location = Point(12, 12);
        NumericUpDown^ count = gcnew NumericUpDown();
        count->Minimum = Decimal(1);
        count->Maximum = Decimal(10000000);
        count->Value = Decimal(1000);
        count->Location = Point(12, 40);
        count->Width = 160;
        Button^ ok = gcnew Button();
        ok->Text = "Generate";
        ok->DialogResult = System::Windows::Forms::DialogResult::OK;
        ok->Location = Point(12, 80);
        Button^ cancel = gcnew Button();
        cancel->Text = "Cancel";
        cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        cancel->Location = Point(100, 80);
        dialog->AcceptButton = ok;
        dialog->CancelButton = cancel;
        dialog->Controls->Add(label);
        dialog->Controls->Add(count);
        dialog->Controls->Add(ok);
        dialog->Controls->Add(cancel);
        try {
            if (dialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
            int n = Decimal::ToInt32(count->Value);
            SaveFileDialog^ save = gcnew SaveFileDialog();
            save->Filter = "Text file (*.txt)|*.txt";
            save->FileName = String::Format("students{0}.txt", n);
            save->OverwritePrompt = true;
            try {
                if (save->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
                UseWaitCursor = true;
                try {
                    generateInputFile(NativePath(save->FileName), static_cast<std::size_t>(n), 42);
                    LoadInput(save->FileName);
                } catch (const std::exception& ex) {
                    Error(gcnew String(ex.what()));
                } finally {
                    UseWaitCursor = false;
                }
            } finally {
                delete save;
            }
        } catch (Exception^ ex) {
            Error(ex->Message);
        } finally {
            delete dialog;
        }
    }

    void OnCalculate(Object^, EventArgs^) {
        if (worker->IsBusy) return;
        try {
            if (String::IsNullOrEmpty(resultPath) && !ChooseResult()) return;
            if (SamePath(sourcePath, resultPath)) {
                Error("Choose a result file different from the student input.");
                return;
            }
            if (File::Exists(resultPath) || Directory::Exists(resultPath + ".groups")) {
                if (MessageBox::Show(this, "Replace the selected report and its passed/failed files?",
                    "Confirm export", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes)
                    return;
            }
            GradeJob^ job = gcnew GradeJob();
            job->Result = resultPath;
            job->Container = containerBox->SelectedIndex == 0 ? "vector" :
                containerBox->SelectedIndex == 1 ? "list" : "deque";
            job->Strategy = strategyBox->SelectedIndex + 1;
            job->Median = methodBox->SelectedIndex == 1;
            job->TemporaryInput = !previewOnly;
            if (previewOnly) {
                job->Input = sourcePath;
            } else {
                job->Input = Path::GetTempFileName();
                try {
                    File::WriteAllText(job->Input, inputBox->Text, gcnew UTF8Encoding(false));
                } catch (Exception^) {
                    File::Delete(job->Input);
                    throw;
                }
            }
            SetBusy(true);
            status->Text = "Reading, sorting and categorizing students...";
            worker->RunWorkerAsync(job);
        } catch (Exception^ ex) {
            SetBusy(false);
            Error(ex->Message);
        }
    }

    void Work(Object^, DoWorkEventArgs^ args) {
        GradeJob^ job = safe_cast<GradeJob^>(args->Argument);
        try {
            try {
                // marshal_as takes a reference to a local tracking handle;
                // a managed object's field cannot be passed by native reference.
                String^ selectedContainer = job->Container;
                const std::string nativeContainer = msclr::interop::marshal_as<std::string>(selectedContainer);
                const ReportSummary summary = createReport(NativePath(job->Input), NativePath(job->Result),
                    nativeContainer, job->Strategy, job->Median);
                args->Result = String::Format(
                    "Saved {0:N0} students: {1:N0} failed, {2:N0} passed. Total {3:F3} s.",
                    gcnew array<Object^>{static_cast<UInt64>(summary.count), static_cast<UInt64>(summary.failed),
                    static_cast<UInt64>(summary.passed), summary.total});
            } catch (const std::exception& ex) {
                throw gcnew InvalidOperationException(gcnew String(ex.what()));
            }
        } finally {
            if (job->TemporaryInput) {
                try { File::Delete(job->Input); } catch (Exception^) {}
            }
        }
    }

    void Completed(Object^, RunWorkerCompletedEventArgs^ args) {
        SetBusy(false);
        if (args->Error != nullptr) {
            status->Text = "Could not calculate grades. Check the input file.";
            Error(args->Error->Message);
            return;
        }
        try {
            bool truncated = false;
            resultBox->Text = Preview(resultPath, PreviewLimit, truncated)->Replace("\r\n", "\n")->Replace("\n", "\r\n");
            if (truncated) resultBox->AppendText("\r\n\r\n[Preview truncated. Full report and both groups are saved.]");
            status->Text = safe_cast<String^>(args->Result);
        } catch (Exception^ ex) {
            Error(ex->Message);
        }
    }

    void SetBusy(bool busy) {
        menu->Enabled = !busy;
        openButton->Enabled = !busy;
        saveButton->Enabled = !busy;
        chooseButton->Enabled = !busy;
        generateButton->Enabled = !busy;
        calculateButton->Enabled = !busy;
        containerBox->Enabled = !busy;
        strategyBox->Enabled = !busy;
        methodBox->Enabled = !busy;
        inputBox->ReadOnly = busy || previewOnly;
        UseWaitCursor = busy;
    }

    void OnAbout(Object^, EventArgs^) {
        String^ creator = "Student project";
        try {
            String^ path = Path::Combine(Application::StartupPath, "creator.txt");
            if (File::Exists(path)) creator = File::ReadAllText(path, Encoding::UTF8)->Trim();
        } catch (Exception^) {}
        MessageBox::Show(this,
            "Student Grades - SD1 v1.0 GUI\r\n"
            "Native C++17 grading engine with a C++/CLI Windows Forms interface.\r\n"
            "Final = 0.4 * homework average/median + 0.6 * exam.\r\n"
            "Failed: < 5.0; Passed: >= 5.0.\r\nVVK | " + creator,
            "About Student Grades", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void OnExit(Object^, EventArgs^) { Close(); }
    void OnClosing(Object^, FormClosingEventArgs^ args) {
        if (worker->IsBusy) {
            MessageBox::Show(this, "Please wait until the current calculation finishes.");
            args->Cancel = true;
        } else if (!DiscardOrSave()) args->Cancel = true;
    }

public:
    MainForm() {
        Text = "Student Grades | SD1 v1.0";
        StartPosition = FormStartPosition::CenterScreen;
        MinimumSize = Drawing::Size(940, 620);
        Size = Drawing::Size(1160, 760);
        BackColor = Color::FromArgb(242, 245, 249);

        menu = gcnew MenuStrip();
        ToolStripMenuItem^ file = gcnew ToolStripMenuItem("&File");
        file->DropDownItems->Add(Item("&Open student file...", gcnew EventHandler(this, &MainForm::OnOpen)));
        file->DropDownItems->Add(Item("&Save student data as...", gcnew EventHandler(this, &MainForm::OnSave)));
        file->DropDownItems->Add(Item("&Choose result file...", gcnew EventHandler(this, &MainForm::OnChoose)));
        file->DropDownItems->Add(Item("&Generate random input...", gcnew EventHandler(this, &MainForm::OnGenerate)));
        file->DropDownItems->Add(gcnew ToolStripSeparator());
        file->DropDownItems->Add(Item("E&xit", gcnew EventHandler(this, &MainForm::OnExit)));
        ToolStripMenuItem^ process = gcnew ToolStripMenuItem("&Process");
        process->DropDownItems->Add(Item("&Calculate and save results", gcnew EventHandler(this, &MainForm::OnCalculate)));
        ToolStripMenuItem^ help = gcnew ToolStripMenuItem("&Help");
        help->DropDownItems->Add(Item("&About", gcnew EventHandler(this, &MainForm::OnAbout)));
        menu->Items->Add(file);
        menu->Items->Add(process);
        menu->Items->Add(help);
        MainMenuStrip = menu;

        TableLayoutPanel^ body = gcnew TableLayoutPanel();
        body->Dock = DockStyle::Fill;
        body->Padding = System::Windows::Forms::Padding(12);
        body->ColumnCount = 1;
        body->RowCount = 4;
        body->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));
        body->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));
        body->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100));
        body->RowStyles->Add(gcnew RowStyle(SizeType::AutoSize));

        Label^ heading = gcnew Label();
        heading->Text = "Student grade calculator";
        heading->Font = gcnew Drawing::Font("Segoe UI", 20, FontStyle::Bold);
        heading->ForeColor = Color::FromArgb(21, 42, 69);
        heading->AutoSize = true;
        body->Controls->Add(heading, 0, 0);

        TableLayoutPanel^ tools = gcnew TableLayoutPanel();
        tools->Dock = DockStyle::Fill;
        tools->AutoSize = true;
        tools->ColumnCount = 1;
        tools->RowCount = 2;
        FlowLayoutPanel^ files = gcnew FlowLayoutPanel();
        files->AutoSize = true;
        files->Dock = DockStyle::Fill;
        openButton = ActionButton("Open input", gcnew EventHandler(this, &MainForm::OnOpen));
        saveButton = ActionButton("Save input", gcnew EventHandler(this, &MainForm::OnSave));
        chooseButton = ActionButton("Choose result file", gcnew EventHandler(this, &MainForm::OnChoose));
        generateButton = ActionButton("Random dataset", gcnew EventHandler(this, &MainForm::OnGenerate));
        files->Controls->Add(openButton);
        files->Controls->Add(saveButton);
        files->Controls->Add(chooseButton);
        files->Controls->Add(generateButton);
        FlowLayoutPanel^ settings = gcnew FlowLayoutPanel();
        settings->AutoSize = true;
        settings->Dock = DockStyle::Fill;
        containerBox = Choice(gcnew array<String^>{"Vector", "List", "Deque"}, 1, 100);
        strategyBox = Choice(gcnew array<String^>{"1 - Copy groups", "2 - Move failed", "3 - STL algorithm"}, 1, 155);
        methodBox = Choice(gcnew array<String^>{"Average", "Median"}, 0, 100);
        calculateButton = ActionButton("Calculate & save", gcnew EventHandler(this, &MainForm::OnCalculate));
        calculateButton->Text = "Calculate and save";
        calculateButton->BackColor = Color::FromArgb(23, 103, 163);
        calculateButton->ForeColor = Color::White;
        calculateButton->FlatStyle = FlatStyle::Flat;
        settings->Controls->Add(Caption("Container"));
        settings->Controls->Add(containerBox);
        settings->Controls->Add(Caption("Strategy"));
        settings->Controls->Add(strategyBox);
        settings->Controls->Add(Caption("Grade"));
        settings->Controls->Add(methodBox);
        settings->Controls->Add(calculateButton);
        tools->Controls->Add(files, 0, 0);
        tools->Controls->Add(settings, 0, 1);
        body->Controls->Add(tools, 0, 1);

        TableLayoutPanel^ panes = gcnew TableLayoutPanel();
        panes->Dock = DockStyle::Fill;
        panes->ColumnCount = 2;
        panes->RowCount = 1;
        panes->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 50.0f));
        panes->ColumnStyles->Add(gcnew ColumnStyle(SizeType::Percent, 50.0f));
        panes->RowStyles->Add(gcnew RowStyle(SizeType::Percent, 100.0f));
        inputBox = Editor(false);
        resultBox = Editor(true);
        sourceLabel = Caption("Editable student input");
        sourceLabel->Dock = DockStyle::Top;
        resultLabel = Caption("Choose a report file");
        resultLabel->Dock = DockStyle::Top;
        GroupBox^ inputGroup = gcnew GroupBox();
        inputGroup->Text = "Student input (editable)";
        inputGroup->Dock = DockStyle::Fill;
        inputGroup->Controls->Add(inputBox);
        inputGroup->Controls->Add(sourceLabel);
        GroupBox^ resultGroup = gcnew GroupBox();
        resultGroup->Text = "Sorted results (preview)";
        resultGroup->Dock = DockStyle::Fill;
        resultGroup->Controls->Add(resultBox);
        resultGroup->Controls->Add(resultLabel);
        panes->Controls->Add(inputGroup, 0, 0);
        panes->Controls->Add(resultGroup, 1, 0);
        body->Controls->Add(panes, 0, 2);

        status = Caption("Ready");
        status->ForeColor = Color::FromArgb(21, 85, 130);
        body->Controls->Add(status, 0, 3);
        Controls->Add(body);
        Controls->Add(menu);

        worker = gcnew BackgroundWorker();
        worker->DoWork += gcnew DoWorkEventHandler(this, &MainForm::Work);
        worker->RunWorkerCompleted += gcnew RunWorkerCompletedEventHandler(this, &MainForm::Completed);
        inputBox->TextChanged += gcnew EventHandler(this, &MainForm::OnEdit);
        FormClosing += gcnew FormClosingEventHandler(this, &MainForm::OnClosing);
        SetInput("Name Surname HW1 HW2 HW3 HW4 HW5 Exam\r\n"
                 "Name2 Surname2 7 10 8 5 4 6\r\n"
                 "Name1 Surname1 8 9 10 6 10 9\r\n"
                 "Name4 Surname4 5 3 4 2 1 4\r\n"
                 "Name3 Surname3 9 8 7 10 10 8\r\n", nullptr, false);
    }
};
