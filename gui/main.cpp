#include "MainForm.h"
#include <windows.h>
#include <shellapi.h>
#include <cwchar>
#ifdef MessageBox
#undef MessageBox
#endif

// Compiled with /clr. Its ordinary native signature provides an
// interop thunk callable by the native Windows entry point below.
int __cdecl RunStudentGradesGui(bool selfTest) {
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

// Use the native CRT startup rather than /ENTRY:main, which bypasses
// the C++ runtime initialization needed by the mixed-mode assembly.
#pragma managed(push, off)
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    const HRESULT initialized = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(initialized)) return 3;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    const bool selfTest = argv != nullptr && argc == 2 &&
                         std::wcscmp(argv[1], L"--self-test") == 0;
    if (argv) LocalFree(argv);
    const int result = RunStudentGradesGui(selfTest);
    CoUninitialize();
    return result;
}
#pragma managed(pop)
