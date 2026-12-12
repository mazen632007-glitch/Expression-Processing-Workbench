# Expression Processing Workbench - CS212 Project Idea 84

A C++ console application for entering arithmetic expressions, processing them in FIFO order, retaining expression records, and searching/traversing the record index.

## Team

| # | Name | University ID |
|---:|---|---:|
| 1 | Mazen Khaled Abdelkader | 200068546 |
| 2 | Mirai Magdi Michael | 200069218 |
| 3 | Malak Ashraf Ahmed | 200085284 |
| 4 | Mohamed Hawary Abdelmaboud | 200069139 |
| 5 | Farouk Mohamed Farouk | 200080970 |
| 6 | Mohamed Ashraf Hasan | 200083230 |

**Registered practical sections:** 7234, 7238  
**Team Number:** 84

## Open and build in Visual Studio
1. Open `ExpressionWorkbench.sln` (or `ExpressionWorkbench.vcxproj`) in Visual Studio.
2. Use the **x64** platform and **Debug** configuration.
3. Build with **Build -> Build Solution** or `Ctrl + Shift + B`.
4. Run with `Ctrl + F5` (Start Without Debugging).

The project file is configured for the **v145** C++ toolset. Install the matching Visual Studio C++ desktop development workload/toolset if Visual Studio reports that the platform toolset is missing. The project is a console application; a console window is expected.

## Build without Visual Studio (optional, GCC/Clang)

```bash
g++ -std=c++17 -I Source_Code/DataStructures -I Source_Code/Logic -I Source_Code/UI \
    Source_Code/main.cpp Source_Code/DataStructures/*.cpp Source_Code/Logic/*.cpp Source_Code/UI/*.cpp \
    -o ExpressionWorkbench
./ExpressionWorkbench
```

## Source code layout

- `Source_Code/main.cpp` program entry point.
- `Source_Code/DataStructures/` manual fixed-array Stack, circular Queue, singly Linked List, and pointer-based BST implementations.
- `Source_Code/Logic/` infix validation, infix-to-postfix conversion, and integer postfix evaluation.
- `Source_Code/UI/` menu, record operations, structure integration, insertion sort, and binary search.

## Menu

- `1` Add expression
- `2` Process next
- `3` Search BST
- `4` Update
- `5` Delete
- `6` History
- `7` Queue
- `8` Inorder traversal
- `9` Preorder traversal
- `10` Linear search
- `11` Sort + binary search
- `0`  Exit

## Supported expressions and limitations

- Single-digit operands (`0`-`9`), parentheses, spaces, and operators `+`, `-`, `*`, `/`.
- Integer results only. Integer division truncates (for example, `5/2` gives `2`).
- No multi-digit operands, decimal values, unary operators, or exponentiation.
- Maximum of 100 records and fixed stack/queue capacities of 100.
- Records are stored in memory only and are cleared when the app exits.
- The BST is not self-balancing; its worst-case operations are O(n).

## Run the automated tests

Build the app first. Then open a **Developer Command Prompt for Visual Studio** in the project root and compile the C++ test runner:

```powershell
cl /std:c++17 /EHsc Tests\run_tests.cpp /Fe:Tests\run_tests.exe
```

Run the test runner:

```powershell
Tests\run_tests.exe Build\x64\Debug\ExpressionWorkbench.exe
```

The C++ runner executes the 53 console-driven test cases and writes results to `Tests/test_results.md`.

## Project materials

- `report/Project_Report_Updated.pdf` - report organized in the ten sections required by the CS212 project guide.
- `Tests/` - C++ automated test runner, test inputs, test results, and testing report.
- `Screenshots/` - console execution captures.
- `Dataset/` - sample inputs, expected walkthrough material, and execution transcripts.
- `full project/ExpressionWorkbench_TeamCode.cpp` - separate reference source copy; it is not included in the Visual Studio build. The canonical build source is under `Source_Code/`.
