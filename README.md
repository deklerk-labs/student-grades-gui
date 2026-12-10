# Student Grades GUI — SD1 v1.0

A Windows **C++/CLI Windows Forms** application that enhances the native
C++17 student-grades project (SD1 v1.0). No C# source is used.
The original grade calculation, containers and categorization algorithms
are reused from [SD1 release v1.0](https://github.com/deklerk-labs/student-grades/releases/tag/release-v1.0).

## Features

- Native Windows form with File, Process and Help menus.
- Open a student text file via OpenFileDialog.
- Edit student data in a multiline TextBox and save via SaveFileDialog.
- Choose a destination report file via SaveFileDialog; calculate and save
  the report plus full passed and failed lists.
- View results in a read-only multiline TextBox.
- Generate reproducible random student datasets (1–10,000,000 records).
- Select average or median, vector/list/deque, and splitting strategies
  1 (copy), 2 (move), or 3 (STL algorithms).
- Display real timing, process peak memory, and record counts in the report.
- About dialog and Exit. Unsaved changes prompt before replacing input or closing.
- Errors are displayed in dialogs. A BackgroundWorker runs calculation so
  the main window stays responsive. Large loaded files are shown as
  read-only previews but processed in full. Large result reports are previewed
  and saved in full. No encryption is used; there is no encryption key menu.

## Installation

The Windows x64 installer is built from `installer/StudentGrades.iss` using
Inno Setup 6. It creates an uninstaller and Start menu shortcut, offers a
desktop shortcut and installs the Microsoft Visual C++ x64 runtime.
It requires .NET Framework 4.8 or later. Administrator access is required
for the standard Program Files installation.

The default location is:

```text
C:\Program Files\VVK\FirstName_LastName\StudentGradesGui.exe
```

Organization: **VVK**. The creator is set from `installer/creator.txt` or
the supplied build parameter, recorded in setup metadata, and shown in
the installed application's About dialog. The build refuses a placeholder
creator name so that the author cannot be accidentally omitted.

Run the generated `dist/StudentGradesSetup.exe` on Windows and follow
the wizard. The installer will also install a sample dataset and this guide.
Do not attempt to open the existing student's setup examples as this app.

## Using the application

1. Start **Student Grades GUI** from the Start menu.
2. Select **File → Open student file** or enter/edit rows in the left text box.
   The preloaded example follows this format:

   ```text
   Name Surname HW1 HW2 HW3 HW4 HW5 Exam
   Name1 Surname1 8 9 10 6 10 9
   Name2 Surname2 7 10 8 5 4 6
   ```

   Use whitespace-separated first names, surnames, five homework marks and
   the exam mark. The parser also accepts other sequential HW column counts;
   all scores are integers 1–10. Save the input using **File → Save student data as**.
3. Choose container, strategy, and grade calculation method in the dropdowns.
4. Choose **File → Choose result file**, then pick a writable path such as
   Documents/Results.txt. Click **Calculate and save** (or the Process menu).
5. Results appear in the right text box. The selected report contains
   timings and both groups; the corresponding `Results.txt.groups` directory
   has the complete `failed.txt` and `passed.txt` separately. Each group is
   sorted by name and surname. Files are overwritten only after confirmation
   when a previous export exists.
6. Use **File → Generate random input** to save an automatically generated
   dataset, or **Help → About** for information. Close through **File → Exit**.

Formula: `Final = 0.4 × (homework average or median) + 0.6 × exam`.
Students with an unrounded final grade below 5.0 fail; the rest pass.
For Name1 above, the average-based grade is 8.84 and the median-based
grade is 9.00.

## Build the Windows application and installer

### Option A — GitHub Actions

From the repository **Actions** tab, choose workflow **Windows GUI and
installer**. A push to main runs the build and native tests; the workflow can
also be run manually with your full creator name. To generate an installer
automatically, commit the actual name into `installer/creator.txt`, or enter
it in the workflow-dispatch input.

After a successful Windows build, download the **StudentGradesSetup-windows-x64**
artifact. Extract the archive and run `StudentGradesSetup.exe`. You may
also attach the installer to a GitHub release for permanent distribution.
The artifact is a built installer, not merely a source-code ZIP. It is
only available if the Windows build and installer compilation succeed.

### Option B — Windows PC using Visual Studio 2022

Prerequisites:
- Visual Studio 2022 or Build Tools with **Desktop development with C++**.
- Optional individual component **C++/CLI support for v143 build tools**.
- .NET Framework 4.8 targeting pack and Windows 10/11 SDK.
- Inno Setup 6 (installer builder).

Open PowerShell in the cloned repository, then:

```powershell
.\scripts\build-windows.ps1
.\build\Release\StudentGradesGui.exe
.\scripts\build-installer.ps1 -CreatorName "FirstName LastName"
```

The installer output is `dist/StudentGradesSetup.exe`.
Alternatively, open `StudentGradesGui.vcxproj` in Visual Studio, set
Release/x64, and Build. The project is source-only; do not commit
binaries, installers, IDE files or generated datasets. Add the actual
installer as a GitHub release asset after building.

### Native engine checks (Linux, macOS, Windows with appropriate compiler)

```sh
make
make test
./student_grades Students.txt
```

The native CMake build is also available for console and integration tests.
The Windows GUI itself uses MSBuild because C++/CLI is a Windows-specific
Visual C++ feature.

## Validation

The original native SD1 tests and GUI-core integration tests were run using
GCC on Linux. Tests cover all nine container/strategy combinations, equal
passed/failed files, average/median, random generation, the 5.0 boundary,
UTF-8 BOM input, and preventing the report from replacing input data.

The Windows Forms executable and installer require Microsoft MSBuild and
Inno Setup on Windows. The Linux development environment does not contain
these tools; the GitHub Windows workflow builds the executable, runs a form-construction
smoke test, and packages the installer. After installation, manually test opening Students.txt,
saving edited input, selecting a report path, calculation, About, and Exit.

## Project structure

- `core/`: C++17 Person, StudentIO, Benchmark and report bridge, plus console mode.
- `gui/`: C++/CLI Windows Forms markup and entry point.
- `StudentGradesGui.vcxproj`: Visual Studio x64 project.
- `installer/`: Inno Setup script and creator metadata.
- `scripts/`: Windows build and installer scripts.
- `tests/`: native unit and report-integration tests.
- `.github/workflows/`: reproducible Windows build and native tests.
