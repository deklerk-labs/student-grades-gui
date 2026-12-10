#include "MainForm.h"
#include <windows.h>
#include <shellapi.h>
#include <cwchar>
#ifdef MessageBox
#undef MessageBox
#endif

// Compiled with /clr. Its ordinary native signature provides an
// interop thunk callable by the native Windows entry point below.
int RunForm(bool selfTest) {
    try {
        Application::EnableVisualStyles();
        Application::SetCompatibleTextRenderingDefault(false);
        if (selfTest) {
            MainForm^ form = gcnew MainForm();
            IntPtr handle = form->Handle;
            delete form;
            return handle == IntPtr::Zero ? 2 : 0;
        }
        Application::Run(gcnew MainForm());
        return 0;
    } catch (Exception^ ex) {
        try {
            String^ tempFolder = Environment::GetEnvironmentVariable("TEMP");
            if (String::IsNullOrEmpty(tempFolder)) tempFolder = Application::StartupPath;
            File::WriteAllText(Path::Combine(tempFolder, "student-grades-startup-error.log"), ex->ToString());
        } catch (Exception^) {}
        if (!selfTest) System::Windows::Forms::MessageBox::Show(ex->Message,
            "Student Grades - startup error", MessageBoxButtons::OK, MessageBoxIcon::Error);
        return 1;
    }
}

// A mixed-mode executable can have its main thread initialized by
// the CLR as MTA before the native entry point runs. Start WinForms
// on a dedicated managed STA thread instead.
ref class StartupRunner sealed {
public:
    bool selfTest;
    int result;
    void Run() { result = RunForm(selfTest); }
};

int __cdecl RunStudentGradesGui(bool selfTest) {
    StartupRunner^ runner = gcnew StartupRunner();
    runner->selfTest = selfTest;
    runner->result = 1;
    System::Threading::Thread^ thread = gcnew System::Threading::Thread(
        gcnew System::Threading::ThreadStart(runner, &StartupRunner::Run));
    thread->SetApartmentState(System::Threading::ApartmentState::STA);
    thread->Start();
    thread->Join();
    return runner->result;
}

// Use the native CRT startup rather than /ENTRY:main, which bypasses
// the C++ runtime initialization needed by the mixed-mode assembly.
#pragma managed(push, off)
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    const bool selfTest = argv != nullptr && argc == 2 &&
                         std::wcscmp(argv[1], L"--self-test") == 0;
    if (argv) LocalFree(argv);
    return RunStudentGradesGui(selfTest);
}
#pragma managed(pop)
