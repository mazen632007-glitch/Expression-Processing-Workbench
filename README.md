# Expression Processing Workbench

**CS212 — Data Structures | Project Idea 84**

A menu-driven C++ console application for managing arithmetic expressions. Expressions are added to a waiting queue, converted from infix to postfix using a stack, evaluated, retained in an expression-history linked list, and indexed by ID in a binary search tree.

## Data structures

- **Stack:** used during infix-to-postfix conversion and postfix evaluation.
- **Queue:** keeps expressions waiting to be processed in FIFO order.
- **Linked List:** stores the expression history and supports record operations.
- **Binary Search Tree (BST):** indexes expression records by ID and supports search and traversals.

The application also demonstrates linear search, insertion sort, and binary search, as described in the project report.

## Build and run

**Requirements:** Windows and Microsoft Visual Studio with the C++ desktop development workload and the `v145` platform toolset used by the project. The project uses C++17.

1. Extract the project folder.
2. Open `ExpressionWorkbench.sln` in Visual Studio.
3. Select the `x64` platform and `Debug` configuration.
4. Select **Build → Build Solution** (or press `Ctrl+Shift+B`).
5. Run using **Debug → Start Without Debugging** (or press `Ctrl+F5`).

The Debug executable is generated at `Build\x64\Debug\ExpressionWorkbench.exe`.

## Run the automated tests

Build the application first. Then open a **Developer Command Prompt for Visual Studio** in the project root (the folder containing `ExpressionWorkbench.sln`) and run:

```powershell
cl /std:c++17 /EHsc Tests\run_tests.cpp /Fe:Tests\run_tests.exe
Tests\run_tests.exe Build\x64\Debug\ExpressionWorkbench.exe
```

The included C++ test runner runs the 53 scripted test cases. The recorded results are in `Tests/test_results.md`, and the test summary is in `Tests/Testing_Report_Final.pdf`.

## Supported expression scope

- Single-digit operands (`0`–`9`), parentheses, spaces, and the operators `+`, `-`, `*`, and `/`.
- Results use integer arithmetic; for example, `5/2` evaluates to `2`.
- Multi-digit operands, decimal values, unary operators, and exponentiation are outside the current implementation.
- The fixed data structures support up to 100 records.
- Records are kept in memory while the program is running.

## Project files

- `Source_Code/` — C++ source and header files.
- `report/Project_Report_Updated.pdf` — project report.
- `Screenshots/` — application execution screenshots.
- `Tests/` — test runner, test cases, and test evidence.
- `Dataset/` — sample expressions and execution transcripts.
- `Individual_Submissions/` — individual text files containing the shared project link.
- `ExpressionWorkbench.sln` and `ExpressionWorkbench.vcxproj` — Visual Studio solution and project files.
