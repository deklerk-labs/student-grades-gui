#include "MainForm.h"

[STAThreadAttribute]
int main(array<System::String^>^ args) {
    const bool selfTest = args != nullptr && args->Length == 1 && args[0] == "--self-test";
    try {
        Application::EnableVisualStyles();
        Application::SetCompatibleTextRenderingDefault(false);
        if (selfTest) {
            MainForm^ form = gcnew MainForm();
            // Force WinForms to create the native window handle.
            IntPtr handle = form->Handle;
            delete form;
            return handle == IntPtr::Zero ? 2 : 0;
        }
        Application::Run(gcnew MainForm());
        return 0;
    } catch (Exception^ ex) {
        try {
            // Avoid the Windows SDK GetTempPath macro colliding with System::IO::Path.
            String^ tempFolder = Environment::GetEnvironmentVariable("TEMP");
            if (String::IsNullOrEmpty(tempFolder)) tempFolder = Application::StartupPath;
            File::WriteAllText(Path::Combine(tempFolder, "student-grades-startup-error.log"), ex->ToString());
        } catch (Exception^) {}
        if (!selfTest) MessageBox::Show(ex->Message, "Student Grades - startup error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return 1;
    }
}
