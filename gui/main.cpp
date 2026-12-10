#include "MainForm.h"

[STAThreadAttribute]
int main(array<System::String^>^) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew MainForm());
    return 0;
}
