#include "MainForm.h"

[STAThreadAttribute]
int main(array<System::String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    if (args->Length == 1 && args[0] == "--self-test") {
        // A noninteractive smoke check verifies WinForms initializes and
        // all controls can be constructed on the actual Windows runner.
        MainForm^ form = gcnew MainForm();
        delete form;
        return 0;
    }
    Application::Run(gcnew MainForm());
    return 0;
}
