#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <chrono>
#include <cctype>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace fs = std::filesystem;
struct Test { std::string id, category, title; std::vector<std::string> input, expected; };
static const std::vector<Test> tests = {
    {"T01", "Normal", "Add + process: precedence 2+3*4", {"1", "", "2+3*4", "2", "0"}, {"Added (ID: 1)", "push *", "Done | Postfix: 234*+ | Result: 14"}},
    {"T02", "Normal", "Parentheses (8+4)/2", {"1", "", "(8+4)/2", "2", "0"}, {"Postfix: 84+2/", "Result: 6"}},
    {"T03", "Normal", "Mixed operators 9-3*2+1", {"1", "", "9-3*2+1", "2", "0"}, {"Postfix: 932*-1+", "Result: 4"}},
    {"T04", "Normal", "Nested parentheses (9-5)*(6/3)", {"1", "", "(9-5)*(6/3)", "2", "0"}, {"Postfix: 95-63/*", "Result: 8"}},
    {"T05", "Normal", "Spaces are accepted ' 2 + 3 '", {"1", "", " 2 + 3 ", "2", "0"}, {"Result: 5"}},
    {"T06", "Normal", "Automatic IDs are 1,2,3", {"1", "", "1+1", "1", "", "2+2", "1", "", "3+3", "6", "0"}, {"Added (ID: 1)", "Added (ID: 2)", "Added (ID: 3)", "ID 1 | 1+1", "ID 2 | 2+2", "ID 3 | 3+3"}},
    {"T07", "Normal", "Manual ID accepted", {"1", "50", "4*4", "3", "50", "0"}, {"Added (ID: 50)", "ID 50 | 4*4 | Pending"}},
    {"T08", "Queue (FIFO)", "First added = first processed", {"1", "", "1+1", "1", "", "2+2", "1", "", "3+3", "7", "2", "2", "2", "0"}, {"1 2 3", "ID 1 | 1+1 | Done", "Result: 2", "ID 2 | 2+2 | Done", "Result: 4", "ID 3 | 3+3 | Done", "Result: 6"}},
    {"T09", "Queue (FIFO)", "Queue display after one dequeue", {"1", "", "1+1", "1", "", "2+2", "2", "7", "0"}, {"Result: 2", "2"}},
    {"T10", "Queue (FIFO)", "Update of a Pending record keeps its place in the queue", {"1", "", "1+1", "1", "", "2+2", "4", "1", "9+9", "7", "2", "0"}, {"Updated", "1 2", "ID 1 | 9+9 | Done", "Result: 18"}},
    {"T11", "Queue (FIFO)", "Update of a Done record re-enqueues it", {"1", "", "1+1", "2", "4", "1", "5+5", "7", "2", "0"}, {"Result: 2", "Updated", "1", "ID 1 | 5+5 | Done", "Result: 10"}},
    {"T12", "Empty structure", "Process / queue / history / traversals on empty system", {"2", "6", "7", "8", "9", "0"}, {"Empty queue", "Empty history", "Empty queue", "Empty index", "Empty index", "Goodbye"}},
    {"T13", "Empty structure", "Search / delete / linear search / update on empty system", {"3", "5", "5", "10", "5", "4", "5", "0"}, {"ID not found", "ID not found", "ID not found", "ID not found", "Goodbye"}},
    {"T14", "Empty structure", "Sort + binary search with nothing evaluated", {"11", "0"}, {"No evaluated expressions yet"}},
    {"T15", "Empty structure", "Sort + binary search when records exist but none are Done", {"1", "", "1+1", "11", "0"}, {"No evaluated expressions yet"}},
    {"T16", "Invalid input", "Non-numeric / out-of-range / empty menu choice", {"abc", "99", "", "-1", "1.5", "0"}, {"Invalid choice", "Invalid choice", "Invalid choice", "Invalid choice", "Invalid choice", "Goodbye"}},
    {"T17", "Invalid input", "Unbalanced parentheses '(2+3'", {"1", "", "(2+3", "6", "0"}, {"Invalid expression", "Empty history"}},
    {"T18", "Invalid input", "Two-digit operand '12+3'", {"1", "", "12+3", "0"}, {"Invalid expression"}},
    {"T19", "Invalid input", "Unsupported operator '2^3'", {"1", "", "2^3", "0"}, {"Invalid expression"}},
    {"T20", "Invalid input", "Double operator '2++3'", {"1", "", "2++3", "0"}, {"Invalid expression"}},
    {"T21", "Invalid input", "Empty expression", {"1", "", "", "0"}, {"Invalid expression"}},
    {"T22", "Invalid input", "Letters in expression 'a+b'", {"1", "", "a+b", "0"}, {"Invalid expression"}},
    {"T23", "Invalid input", "Closing bracket first ')2+3('", {"1", "", ")2+3(", "0"}, {"Invalid expression"}},
    {"T24", "Invalid input", "Trailing operator '2+'", {"1", "", "2+", "0"}, {"Invalid expression"}},
    {"T25", "Invalid input", "Invalid IDs: 0, -5, abc", {"1", "0", "1+1", "1", "-5", "1+1", "1", "abc", "1+1", "6", "0"}, {"Invalid ID", "Invalid ID", "Invalid ID", "Empty history"}},
    {"T26", "Invalid input", "Duplicate ID rejected, original untouched", {"1", "10", "1+1", "1", "10", "2+2", "6", "0"}, {"Added (ID: 10)", "Duplicate ID", "ID 10 | 1+1 | Pending"}},
    {"T27", "Invalid input", "Non-numeric ID in search / delete / update", {"3", "abc", "5", "xyz", "4", "-3", "0"}, {"Invalid ID", "Invalid ID", "Invalid ID", "Goodbye"}},
    {"T28", "Invalid input", "Expression longer than 100 characters", {"1", "", "1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1+1", "0"}, {"Invalid expression"}},
    {"T29", "Error handling", "Division by zero -> Failed, program continues", {"1", "", "8/0", "2", "6", "0"}, {"Invalid calculation", "Failed", "ID 1 | 8/0 | Failed", "Goodbye"}},
    {"T30", "Error handling", "Failed record can be fixed with Update and re-processed", {"1", "", "8/0", "2", "4", "1", "(8+4)/2", "2", "0"}, {"Failed", "Updated", "Done | Postfix: 84+2/ | Result: 6"}},
    {"T31", "Error handling", "Overflow (9 multiplied 11 times) -> Failed", {"1", "", "9*9*9*9*9*9*9*9*9*9*9", "2", "0"}, {"Invalid calculation", "Failed"}},
    {"T32", "Error handling", "Integer division 5/2 = 2 (known limitation)", {"1", "", "5/2", "2", "0"}, {"Postfix: 52/", "Result: 2"}},
    {"T33", "Error handling", "Negative result 2-9 = -7", {"1", "", "2-9", "2", "0"}, {"Result: -7"}},
    {"T34", "Boundary", "Single operand '7'", {"1", "", "7", "2", "0"}, {"Postfix: 7", "Result: 7"}},
    {"T35", "Boundary", "One record only: search, inorder, preorder, delete (root-only BST)", {"1", "5", "1+1", "3", "5", "8", "9", "5", "5", "8", "6", "0"}, {"Added (ID: 5)", "ID 5 | 1+1", "ID 5 | 1+1", "ID 5 | 1+1", "Deleted", "Empty index", "Empty history"}},
    {"T36", "Boundary", "Delete a Pending record -> also leaves the queue", {"1", "", "1+1", "1", "", "2+2", "5", "1", "7", "6", "0"}, {"Deleted", "2", "ID 2 | 2+2 | Pending"}},
    {"T37", "Boundary", "Delete first, middle and last node of linked list", {"1", "1", "1+1", "1", "2", "2+2", "1", "3", "3+3", "5", "2", "5", "1", "5", "3", "6", "0"}, {"Deleted", "Deleted", "Deleted", "Empty history"}},
    {"T38", "Boundary", "Capacity: 100 records accepted, 101st refused", {"1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "0"}, {"Added (ID: 100)", "History full (max 100 records)"}},
    {"T39", "Boundary", "Capacity: after delete a new record can be added again", {"1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "1", "", "1+1", "5", "7", "1", "", "2+2", "0"}, {"History full", "Deleted", "Added (ID: 101)"}},
    {"T40", "BST", "Insert out of order: inorder sorted, preorder = root first", {"1", "50", "1+1", "1", "30", "1+1", "1", "70", "1+1", "1", "20", "1+1", "1", "40", "1+1", "1", "60", "1+1", "1", "80", "1+1", "8", "9", "0"}, {"ID 20", "ID 30", "ID 40", "ID 50", "ID 60", "ID 70", "ID 80", "ID 50", "ID 30", "ID 20", "ID 40", "ID 70", "ID 60", "ID 80"}},
    {"T41", "BST", "Search existing and non-existing key", {"1", "42", "6*7", "3", "42", "3", "43", "0"}, {"ID 42 | 6*7 | Pending", "ID not found"}},
    {"T42", "BST", "Delete node with TWO children (root 50) - successor replaces it", {"1", "50", "1+1", "1", "30", "1+1", "1", "70", "1+1", "1", "60", "1+1", "1", "80", "1+1", "5", "50", "9", "0"}, {"Deleted", "ID 60", "ID 30", "ID 70", "ID 80"}},
    {"T43", "BST", "Delete leaf node and node with ONE child", {"1", "50", "1+1", "1", "30", "1+1", "1", "20", "1+1", "5", "20", "5", "30", "8", "0"}, {"Deleted", "Deleted", "ID 50"}},
    {"T44", "BST", "Duplicate key handling = rejected (BST has unique keys)", {"1", "5", "1+1", "1", "5", "1+1", "8", "0"}, {"Duplicate ID", "ID 5"}},
    {"T45", "Linked list / sync", "Linear search finds record (option 10)", {"1", "7", "3+4", "10", "7", "10", "8", "0"}, {"ID 7 | 3+4", "ID not found"}},
    {"T46", "Linked list / sync", "Update changes list + BST view (same node)", {"1", "9", "1+1", "4", "9", "7*7", "3", "9", "10", "9", "0"}, {"Updated", "ID 9 | 7*7 | Pending", "ID 9 | 7*7 | Pending"}},
    {"T47", "Linked list / sync", "Delete removes record from BST, list and queue together", {"1", "9", "1+1", "5", "9", "3", "9", "10", "9", "7", "6", "0"}, {"Deleted", "ID not found", "ID not found", "Empty queue", "Empty history"}},
    {"T48", "Sort + binary search", "Insertion sort ascending + binary search (found)", {"1", "", "9", "1", "", "2", "1", "", "5", "1", "", "1+1", "2", "2", "2", "2", "11", "5", "0"}, {"Sorted by result (insertion sort):", "Found after", "ID 3 -> 5"}},
    {"T49", "Sort + binary search", "Binary search: result not present", {"1", "", "9", "1", "", "2", "2", "2", "11", "7", "0"}, {"Sorted by result", "No expression has this result"}},
    {"T50", "Sort + binary search", "Duplicate results are all listed", {"1", "", "1+1", "1", "", "2", "1", "", "4-2", "2", "2", "2", "11", "2", "0"}, {"Found after", "ID 1 -> 2", "ID 2 -> 2", "ID 3 -> 2"}},
    {"T51", "Sort + binary search", "Invalid / negative search number", {"1", "", "2-9", "2", "11", "abc", "11", "-7", "0"}, {"Invalid number", "ID 1 -> -7"}},
    {"T52", "Sort + binary search", "Failed records are NOT included in sort", {"1", "", "8/0", "1", "", "3", "2", "2", "11", "3", "0"}, {"ID 2 -> 3"}},
    {"T53", "Integration", "Full workflow: add -> queue -> process -> BST search -> update -> reprocess -> delete -> exit", {"1", "", "2+3*4", "1", "", "(8+4)/2", "7", "2", "3", "1", "4", "1", "9-3*2+1", "2", "2", "5", "2", "6", "0"}, {"Added (ID: 1)", "Added (ID: 2)", "1 2", "Result: 14", "ID 1 | 2+3*4 | Done", "Updated", "Result: 6", "Result: 4", "Deleted", "Goodbye"}},
};

std::string readFile(const fs::path& p) {
    std::ifstream f(p, std::ios::binary);
    std::ostringstream s; s << f.rdbuf(); return s.str();
}

std::string md(std::string s) {
    std::string out;
    for (char c : s) { if (c == '|' ) out += "\\|"; else if (c == '\n' || c == '\r') out += " "; else out += c; }
    return out;
}

#ifdef _WIN32
struct ProcessResult {
    bool launched = false;
    bool timedOut = false;
    DWORD exitCode = 1;
    std::string error;
};

// Launch the console application directly through CreateProcessW. This avoids
// cmd.exe quote parsing problems when the project path contains spaces.
ProcessResult runApplication(const fs::path& exe, const fs::path& inputPath,
                             const fs::path& outputPath) {
    ProcessResult result;
    SECURITY_ATTRIBUTES security{};
    security.nLength = sizeof(security);
    security.bInheritHandle = TRUE;

    HANDLE inputHandle = CreateFileW(inputPath.c_str(), GENERIC_READ, FILE_SHARE_READ,
        &security, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (inputHandle == INVALID_HANDLE_VALUE) {
        result.error = "Could not open test input file (Windows error " +
                       std::to_string(GetLastError()) + ")";
        return result;
    }

    HANDLE outputHandle = CreateFileW(outputPath.c_str(), GENERIC_WRITE, FILE_SHARE_READ,
        &security, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (outputHandle == INVALID_HANDLE_VALUE) {
        result.error = "Could not create test output file (Windows error " +
                       std::to_string(GetLastError()) + ")";
        CloseHandle(inputHandle);
        return result;
    }

    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    startup.dwFlags = STARTF_USESTDHANDLES;
    startup.hStdInput = inputHandle;
    startup.hStdOutput = outputHandle;
    startup.hStdError = outputHandle;

    PROCESS_INFORMATION process{};
    std::wstring commandLine = L"\"" + exe.wstring() + L"\"";
    std::vector<wchar_t> mutableCommand(commandLine.begin(), commandLine.end());
    mutableCommand.push_back(L'\0');

    BOOL created = CreateProcessW(
        exe.c_str(), mutableCommand.data(), nullptr, nullptr, TRUE,
        CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process);

    DWORD createError = created ? ERROR_SUCCESS : GetLastError();
    CloseHandle(inputHandle);
    CloseHandle(outputHandle);

    if (!created) {
        result.error = "CreateProcessW could not launch the application (Windows error " +
                       std::to_string(createError) + ")";
        return result;
    }

    result.launched = true;
    DWORD waitResult = WaitForSingleObject(process.hProcess, 20000);
    if (waitResult == WAIT_TIMEOUT) {
        result.timedOut = true;
        TerminateProcess(process.hProcess, 124);
        WaitForSingleObject(process.hProcess, INFINITE);
    } else if (waitResult == WAIT_FAILED) {
        result.error = "Waiting for the application failed (Windows error " +
                       std::to_string(GetLastError()) + ")";
        TerminateProcess(process.hProcess, 125);
        WaitForSingleObject(process.hProcess, INFINITE);
    }

    if (!GetExitCodeProcess(process.hProcess, &result.exitCode) && result.error.empty()) {
        result.error = "Could not read application exit code (Windows error " +
                       std::to_string(GetLastError()) + ")";
    }
    CloseHandle(process.hThread);
    CloseHandle(process.hProcess);
    return result;
}
#else
struct ProcessResult {
    bool launched = true;
    bool timedOut = false;
    int exitCode = 1;
    std::string error;
};

ProcessResult runApplication(const fs::path& exe, const fs::path& inputPath,
                             const fs::path& outputPath) {
    ProcessResult result;
    std::string command = "\"" + exe.string() + "\" < \"" +
                          inputPath.string() + "\" > \"" + outputPath.string() + "\"";
    result.exitCode = std::system(command.c_str());
    if (result.exitCode == -1) {
        result.launched = false;
        result.error = "system() could not launch the application";
    }
    return result;
}
#endif

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: run_tests.exe <path-to-ExpressionWorkbench.exe>\n";
        return 2;
    }
    fs::path exe = fs::absolute(argv[1]);
    if (!fs::exists(exe)) { std::cerr << "ERROR: executable not found: " << exe << "\n"; return 2; }
    fs::path testDir = fs::current_path() / "Tests";
    if (!fs::exists(testDir)) testDir = fs::current_path();
    fs::path inPath = testDir / "_runner_input.tmp";
    fs::path outPath = testDir / "_runner_output.tmp";
    fs::path reportPath = testDir / "test_results.md";
    std::ofstream report(reportPath, std::ios::binary);
    if (!report) { std::cerr << "Cannot write test_results.md\n"; return 2; }
    report << "# Test Results - Expression Processing Workbench\n\n";
    report << "**Automated C++ runner: " << tests.size() << " test cases.**\n\n";
    report << "Each case passes when all expected output fragments appear in order and the application exits with code 0.\n\n";
    report << "| ID | Category | Test | Expected output | Actual output (excerpt) | Exit code | Result |\n";
    report << "|---|---|---|---|---|---:|---|\n";
    int passed = 0;
    for (const auto& t : tests) {
        {
            std::ofstream in(inPath, std::ios::binary);
            if (!in) {
                std::cerr << "ERROR: cannot create temporary test input file: " << inPath << "\n";
                return 2;
            }
            for (const auto& s : t.input) in << s << "\n";
        }
        ProcessResult process = runApplication(exe, inPath, outPath);
        std::string output = readFile(outPath);
#ifdef _WIN32
        int rc = process.launched ? static_cast<int>(process.exitCode) : -1;
#else
        int rc = process.exitCode;
#endif
        std::size_t pos = 0;
        bool ok = process.launched && !process.timedOut && rc == 0;
        std::string missing;
        for (const auto& e : t.expected) {
            auto found = output.find(e, pos);
            if (found == std::string::npos) { ok = false; missing = e; break; }
            pos = found + e.size();
        }
        if (ok) ++passed;
        std::string excerpt = output.substr(0, 240);
        if (!process.error.empty()) excerpt += " | RUNNER: " + process.error;
        if (process.timedOut) excerpt += " | RUNNER: timed out after 20 seconds";
        if (!missing.empty()) excerpt += " | Missing: " + missing;
        std::string expected;
        for (std::size_t i=0; i<t.expected.size(); ++i) { if(i) expected += " / "; expected += t.expected[i]; }
        std::string result = ok ? "PASS" : "FAIL";
        report << "| " << md(t.id) << " | " << md(t.category) << " | " << md(t.title) << " | "
               << md(expected) << " | " << md(excerpt) << " | " << rc << " | " << result << " |\n";
        std::cout << t.id << " " << result << " - " << t.title << "\n";
    }
    report << "\n**Overall result: " << passed << "/" << tests.size() << " tests passed.**\n";
    report.close();
    std::error_code ec; fs::remove(inPath, ec); fs::remove(outPath, ec);
    std::cout << "\n" << passed << "/" << tests.size() << " tests passed\n";
    std::cout << "Wrote " << reportPath << "\n";
    return passed == static_cast<int>(tests.size()) ? 0 : 1;
}
