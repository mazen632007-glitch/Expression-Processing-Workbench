# Expression Processing Workbench — CS212 Project Idea 84

A C++ console application for entering arithmetic expressions, processing them in FIFO order, retaining expression records, and searching/traversing the record index.

## Open and build in Visual Studio

1. Extract the project folder from the ZIP.
2. Open `ExpressionWorkbench.sln` (or `ExpressionWorkbench.vcxproj`) in Visual Studio.
3. Use the **x64** platform and **Debug** configuration.
4. Build with **Build → Build Solution** or `Ctrl + Shift + B`.
5. Run with `Ctrl + F5` (Start Without Debugging).

The project file is configured for the **v145** C++ toolset. Install the matching Visual Studio C++ desktop development workload/toolset if Visual Studio reports that the platform toolset is missing. The project is a console application; a console window is expected.

## Source code layout

- `Source_Code/main.cpp` — program entry point.
- `Source_Code/DataStructures/` — manual fixed-array Stack, circular Queue, singly Linked List, and pointer-based BST implementations.
- `Source_Code/Logic/` — infix validation, infix-to-postfix conversion, and integer postfix evaluation.
- `Source_Code/UI/` — menu, record operations, structure integration, insertion sort, and binary search.

## Menu

`1` Add expression · `2` Process next · `3` Search BST · `4` Update · `5` Delete · `6` History · `7` Queue · `8` Inorder · `9` Preorder · `10` Linear search · `11` Sort + binary search · `0` Exit.

## Supported expressions and limitations

- Single-digit operands (`0`–`9`), parentheses, spaces, and operators `+`, `-`, `*`, `/`.
- Integer results only. Integer division truncates (for example, `5/2` gives `2`).
- No multi-digit operands, decimal values, unary operators, or exponentiation.
- Maximum of 100 records and fixed stack/queue capacities of 100.
- Records are stored in memory only and are cleared when the app exits.
- The BST is not self-balancing; its worst-case operations are O(n).

## Run the automated tests

Build the app first, then from the project root run:

```powershell
python Tests\run_tests.py Build\x64\Debug\ExpressionWorkbench.exe
```

The suite contains 53 console-driven test cases and writes detailed results to `Tests/test_results.md`.

## Project materials

- `report/Project_Report.pdf` — report organized in the ten sections required by the CS212 project guide.
- `report/Project_Documentation.md` — implementation-accurate technical documentation.
- `Tests/` — test inputs, runner, test results, and testing report.
- `Screenshots/` — current execution captures from the current source build.
- `Dataset/` — sample inputs, expected walkthrough material, and execution transcripts.
- `Individual_Submissions/` — individual text-file templates; each student must add the final shared project URL before uploading to eLearning. The registered practical section (6847, 7238) and Team Number (84) are prefilled.
- `Reference/ExpressionWorkbench_TeamCode.cpp` — separate reference source copy; it is not included in the Visual Studio build. The canonical build source is under `Source_Code/`.

## Before submission

Verify that 6847, 7238 represent the practical-section registration shared by all six members; verify actual team contributions; add the final shared GitHub/OneDrive URL to each individual submission text file; and test the repository link from a private/incognito browser session. Each student must submit their own link `.txt` file through their own eLearning account.
