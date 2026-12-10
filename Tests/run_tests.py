#!/usr/bin/env python3
"""
CS212 Project 84 - Expression Processing Workbench: automated test runner.

Usage:   python run_tests.py <path-to-executable>
Example: python run_tests.py ../ExpressionWorkbench.exe     (Windows)
         python run_tests.py ./wb                             (Linux / Mac)

For every test it feeds scripted input to the program, checks that expected
texts appear in order, and requires a normal process exit (code 0). It writes
detailed results to test_results.md beside this script.
"""
import subprocess, sys, re
from pathlib import Path

MENU_NOISE = re.compile(
    r"^(=+|=== Expression.*|Records:.*|1 Add .*|4 Update .*|7 Queue .*|10 Linear .*|0 Exit)\s*$")

def clean(raw):
    out = []
    for line in raw.replace("\r", "").split("\n"):
        line = line.replace("=" * 40, "").strip()
        line = re.sub(r"^(Choice: )+", "", line).strip()
        for pr in ("ID (press Enter for automatic): ",
                   "Infix (single-digit operands, spaces allowed): ",
                   "New infix (spaces allowed): ",
                   "Result to search (binary search): "):
            line = line.replace(pr, "")
        if line.startswith("ID: "):
            line = line[4:]
        line = line.strip()
        if not line or MENU_NOISE.match(line) or line == "Choice:":
            continue
        out.append(line)
    return out

def add(infix, id_=""):
    return ["1", id_, infix]

# ---- each test: (ID, category, title, input lines, expected substrings in order) ----
TESTS = [
 ("T01","Normal","Add + process: precedence 2+3*4",
   add("2+3*4") + ["2","0"],
   ["Added (ID: 1)","push *","Done | Postfix: 234*+ | Result: 14"]),
 ("T02","Normal","Parentheses (8+4)/2",
   add("(8+4)/2") + ["2","0"],
   ["Postfix: 84+2/","Result: 6"]),
 ("T03","Normal","Mixed operators 9-3*2+1",
   add("9-3*2+1") + ["2","0"],
   ["Postfix: 932*-1+","Result: 4"]),
 ("T04","Normal","Nested parentheses (9-5)*(6/3)",
   add("(9-5)*(6/3)") + ["2","0"],
   ["Postfix: 95-63/*","Result: 8"]),
 ("T05","Normal","Spaces are accepted ' 2 + 3 '",
   add(" 2 + 3 ") + ["2","0"],
   ["Result: 5"]),
 ("T06","Normal","Automatic IDs are 1,2,3",
   add("1+1")+add("2+2")+add("3+3")+["6","0"],
   ["Added (ID: 1)","Added (ID: 2)","Added (ID: 3)","ID 1 | 1+1","ID 2 | 2+2","ID 3 | 3+3"]),
 ("T07","Normal","Manual ID accepted",
   add("4*4","50") + ["3","50","0"],
   ["Added (ID: 50)","ID 50 | 4*4 | Pending"]),

 ("T08","Queue (FIFO)","First added = first processed",
   add("1+1")+add("2+2")+add("3+3")+["7","2","2","2","0"],
   ["1 2 3","ID 1 | 1+1 | Done","Result: 2","ID 2 | 2+2 | Done","Result: 4","ID 3 | 3+3 | Done","Result: 6"]),
 ("T09","Queue (FIFO)","Queue display after one dequeue",
   add("1+1")+add("2+2")+["2","7","0"],
   ["Result: 2","2"]),
 ("T10","Queue (FIFO)","Update of a Pending record keeps its place in the queue",
   add("1+1")+add("2+2")+["4","1","9+9","7","2","0"],
   ["Updated","1 2","ID 1 | 9+9 | Done","Result: 18"]),
 ("T11","Queue (FIFO)","Update of a Done record re-enqueues it",
   add("1+1")+["2","4","1","5+5","7","2","0"],
   ["Result: 2","Updated","1","ID 1 | 5+5 | Done","Result: 10"]),

 ("T12","Empty structure","Process / queue / history / traversals on empty system",
   ["2","6","7","8","9","0"],
   ["Empty queue","Empty history","Empty queue","Empty index","Empty index","Goodbye"]),
 ("T13","Empty structure","Search / delete / linear search / update on empty system",
   ["3","5","5","10","5","4","5","0"],
   ["ID not found","ID not found","ID not found","ID not found","Goodbye"]),
 ("T14","Empty structure","Sort + binary search with nothing evaluated",
   ["11","0"],
   ["No evaluated expressions yet"]),
 ("T15","Empty structure","Sort + binary search when records exist but none are Done",
   add("1+1") + ["11","0"],
   ["No evaluated expressions yet"]),

 ("T16","Invalid input","Non-numeric / out-of-range / empty menu choice",
   ["abc","99","","-1","1.5","0"],
   ["Invalid choice","Invalid choice","Invalid choice","Invalid choice","Invalid choice","Goodbye"]),
 ("T17","Invalid input","Unbalanced parentheses '(2+3'",
   add("(2+3")+["6","0"],
   ["Invalid expression","Empty history"]),
 ("T18","Invalid input","Two-digit operand '12+3'",
   add("12+3")+["0"], ["Invalid expression"]),
 ("T19","Invalid input","Unsupported operator '2^3'",
   add("2^3")+["0"], ["Invalid expression"]),
 ("T20","Invalid input","Double operator '2++3'",
   add("2++3")+["0"], ["Invalid expression"]),
 ("T21","Invalid input","Empty expression",
   add("")+["0"], ["Invalid expression"]),
 ("T22","Invalid input","Letters in expression 'a+b'",
   add("a+b")+["0"], ["Invalid expression"]),
 ("T23","Invalid input","Closing bracket first ')2+3('",
   add(")2+3(")+["0"], ["Invalid expression"]),
 ("T24","Invalid input","Trailing operator '2+'",
   add("2+")+["0"], ["Invalid expression"]),
 ("T25","Invalid input","Invalid IDs: 0, -5, abc",
   add("1+1","0")+add("1+1","-5")+add("1+1","abc")+["6","0"],
   ["Invalid ID","Invalid ID","Invalid ID","Empty history"]),
 ("T26","Invalid input","Duplicate ID rejected, original untouched",
   add("1+1","10")+add("2+2","10")+["6","0"],
   ["Added (ID: 10)","Duplicate ID","ID 10 | 1+1 | Pending"]),
 ("T27","Invalid input","Non-numeric ID in search / delete / update",
   ["3","abc","5","xyz","4","-3","0"],
   ["Invalid ID","Invalid ID","Invalid ID","Goodbye"]),
 ("T28","Invalid input","Expression longer than 100 characters",
   add("+".join(["1"]*51))+["0"],       # 101 chars
   ["Invalid expression"]),

 ("T29","Error handling","Division by zero -> Failed, program continues",
   add("8/0")+["2","6","0"],
   ["Invalid calculation","Failed","ID 1 | 8/0 | Failed","Goodbye"]),
 ("T30","Error handling","Failed record can be fixed with Update and re-processed",
   add("8/0")+["2","4","1","(8+4)/2","2","0"],
   ["Failed","Updated","Done | Postfix: 84+2/ | Result: 6"]),
 ("T31","Error handling","Overflow (9 multiplied 11 times) -> Failed",
   add("*".join(["9"]*11))+["2","0"],
   ["Invalid calculation","Failed"]),
 ("T32","Error handling","Integer division 5/2 = 2 (known limitation)",
   add("5/2")+["2","0"], ["Postfix: 52/","Result: 2"]),
 ("T33","Error handling","Negative result 2-9 = -7",
   add("2-9")+["2","0"], ["Result: -7"]),

 ("T34","Boundary","Single operand '7'",
   add("7")+["2","0"], ["Postfix: 7","Result: 7"]),
 ("T35","Boundary","One record only: search, inorder, preorder, delete (root-only BST)",
   add("1+1","5")+["3","5","8","9","5","5","8","6","0"],
   ["Added (ID: 5)","ID 5 | 1+1","ID 5 | 1+1","ID 5 | 1+1","Deleted","Empty index","Empty history"]),
 ("T36","Boundary","Delete a Pending record -> also leaves the queue",
   add("1+1")+add("2+2")+["5","1","7","6","0"],
   ["Deleted","2","ID 2 | 2+2 | Pending"]),
 ("T37","Boundary","Delete first, middle and last node of linked list",
   add("1+1","1")+add("2+2","2")+add("3+3","3")+["5","2","5","1","5","3","6","0"],
   ["Deleted","Deleted","Deleted","Empty history"]),
 ("T38","Boundary","Capacity: 100 records accepted, 101st refused",
   sum([add("1+1") for _ in range(101)],[])+["0"],
   ["Added (ID: 100)","History full (max 100 records)"]),
 ("T39","Boundary","Capacity: after delete a new record can be added again",
   sum([add("1+1") for _ in range(101)],[])+["5","7"]+add("2+2")+["0"],
   ["History full","Deleted","Added (ID: 101)"]),

 ("T40","BST","Insert out of order: inorder sorted, preorder = root first",
   add("1+1","50")+add("1+1","30")+add("1+1","70")+add("1+1","20")+add("1+1","40")+add("1+1","60")+add("1+1","80")+["8","9","0"],
   ["ID 20","ID 30","ID 40","ID 50","ID 60","ID 70","ID 80","ID 50","ID 30","ID 20","ID 40","ID 70","ID 60","ID 80"]),
 ("T41","BST","Search existing and non-existing key",
   add("6*7","42")+["3","42","3","43","0"],
   ["ID 42 | 6*7 | Pending","ID not found"]),
 ("T42","BST","Delete node with TWO children (root 50) - successor replaces it",
   add("1+1","50")+add("1+1","30")+add("1+1","70")+add("1+1","60")+add("1+1","80")+["5","50","9","0"],
   ["Deleted","ID 60","ID 30","ID 70","ID 80"]),
 ("T43","BST","Delete leaf node and node with ONE child",
   add("1+1","50")+add("1+1","30")+add("1+1","20")+["5","20","5","30","8","0"],
   ["Deleted","Deleted","ID 50"]),
 ("T44","BST","Duplicate key handling = rejected (BST has unique keys)",
   add("1+1","5")+add("1+1","5")+["8","0"],
   ["Duplicate ID","ID 5"]),

 ("T45","Linked list / sync","Linear search finds record (option 10)",
   add("3+4","7")+["10","7","10","8","0"],
   ["ID 7 | 3+4","ID not found"]),
 ("T46","Linked list / sync","Update changes list + BST view (same node)",
   add("1+1","9")+["4","9","7*7","3","9","10","9","0"],
   ["Updated","ID 9 | 7*7 | Pending","ID 9 | 7*7 | Pending"]),
 ("T47","Linked list / sync","Delete removes record from BST, list and queue together",
   add("1+1","9")+["5","9","3","9","10","9","7","6","0"],
   ["Deleted","ID not found","ID not found","Empty queue","Empty history"]),

 ("T48","Sort + binary search","Insertion sort ascending + binary search (found)",
   add("9")+add("2")+add("5")+add("1+1")+["2","2","2","2","11","5","0"],
   ["Sorted by result (insertion sort):","Found after","ID 3 -> 5"]),
 ("T49","Sort + binary search","Binary search: result not present",
   add("9")+add("2")+["2","2","11","7","0"],
   ["Sorted by result","No expression has this result"]),
 ("T50","Sort + binary search","Duplicate results are all listed",
   add("1+1")+add("2")+add("4-2")+["2","2","2","11","2","0"],
   ["Found after","ID 1 -> 2","ID 2 -> 2","ID 3 -> 2"]),
 ("T51","Sort + binary search","Invalid / negative search number",
   add("2-9")+["2","11","abc","11","-7","0"],
   ["Invalid number","ID 1 -> -7"]),
 ("T52","Sort + binary search","Failed records are NOT included in sort",
   add("8/0")+add("3")+["2","2","11","3","0"],
   ["ID 2 -> 3"]),

 ("T53","Integration","Full workflow: add -> queue -> process -> BST search -> update -> reprocess -> delete -> exit",
   add("2+3*4")+add("(8+4)/2")+["7","2","3","1","4","1","9-3*2+1","2","2","5","2","6","0"],
   ["Added (ID: 1)","Added (ID: 2)","1 2","Result: 14","ID 1 | 2+3*4 | Done","Updated","Result: 6","Result: 4","Deleted","Goodbye"]),
]

def markdown_cell(value):
    """Escape content so one test always remains on one Markdown table row."""
    return str(value).replace("|", r"\|").replace("\r", " ").replace("\n", " ")


def as_text(value):
    """Normalize subprocess output, including byte strings returned on timeout."""
    if value is None:
        return ""
    if isinstance(value, bytes):
        return value.decode("utf-8", errors="replace")
    return str(value)


def main():
    if len(sys.argv) != 2:
        print(__doc__)
        return 2

    exe = Path(sys.argv[1]).expanduser()
    if not exe.is_absolute():
        exe = (Path.cwd() / exe).resolve()

    if not exe.is_file():
        print(f"ERROR: executable not found: {exe}", file=sys.stderr)
        return 2

    rows = []
    passed = 0
    total = len(TESTS)

    for tid, cat, title, inputs, expected in TESTS:
        stdin = "\n".join(inputs) + "\n"
        raw = ""
        stderr = ""
        return_code = "N/A"
        failure_reason = ""

        try:
            process = subprocess.run(
                [str(exe)],
                input=stdin,
                capture_output=True,
                text=True,
                timeout=20,
                check=False,
            )
            raw = as_text(process.stdout)
            stderr = as_text(process.stderr)
            return_code = process.returncode
            if return_code != 0:
                failure_reason = f"process exited with code {return_code}"
        except subprocess.TimeoutExpired as exc:
            raw = as_text(exc.stdout)
            stderr = as_text(exc.stderr)
            failure_reason = "process timed out after 20 seconds"
        except OSError as exc:
            failure_reason = f"could not launch executable: {exc}"
        except Exception as exc:
            failure_reason = f"unexpected runner error: {type(exc).__name__}: {exc}"

        # in-order substring check across the cleaned standard output
        lines = clean(raw)
        output_text = "\n".join(lines)
        pos = 0
        ok = True
        missing = ""

        for expected_text in expected:
            index = output_text.find(expected_text, pos)
            if index < 0:
                ok = False
                missing = expected_text
                break
            pos = index + len(expected_text)

        if failure_reason:
            ok = False
        passed += int(ok)
        rows.append({
            "id": tid,
            "category": cat,
            "title": title,
            "inputs": inputs,
            "expected": expected,
            "actual": lines,
            "stderr": stderr.strip(),
            "return_code": return_code,
            "passed": ok,
            "missing": missing,
            "failure_reason": failure_reason,
        })

        status = "PASS" if ok else "FAIL"
        details = []
        if failure_reason:
            details.append(failure_reason)
        if missing:
            details.append(f"missing expected text: {missing!r}")
        suffix = "" if not details else "   <-- " + "; ".join(details)
        print(f"{tid} {status}  {title}{suffix}")

    # Always write the detailed report beside this script, no matter which
    # directory the runner was launched from.
    results_path = Path(__file__).resolve().parent / "test_results.md"
    with results_path.open("w", encoding="utf-8", newline="\n") as report:
        report.write("# Test Results — Expression Processing Workbench\n\n")
        report.write(f"**Overall result: {passed}/{total} tests passed.**\n\n")
        report.write("Each test is considered PASS only when all expected output fragments "
                     "appear in order **and** the application exits with code `0`. "
                     "Timeouts and launch errors are reported as failures.\n\n")
        report.write("| ID | Category | Test | Input (menu keystrokes) | Expected output | "
                     "Actual output (key lines) | Exit code | Result |\n")
        report.write("|---|---|---|---|---|---|---:|---|\n")

        for row in rows:
            input_text = " , ".join(item if item else "<Enter>" for item in row["inputs"])
            if len(input_text) > 120:
                input_text = input_text[:117] + "..."
            actual_text = " / ".join(row["actual"])
            if row["stderr"]:
                actual_text += " / STDERR: " + row["stderr"]
            if row["failure_reason"]:
                actual_text += " / RUNNER: " + row["failure_reason"]
            if len(actual_text) > 320:
                actual_text = actual_text[:317] + "..."
            expected_text = " / ".join(row["expected"])
            result = "PASS" if row["passed"] else "FAIL"
            cells = [
                row["id"], row["category"], row["title"],
                f"`{input_text}`", expected_text, actual_text,
                row["return_code"], result,
            ]
            report.write("| " + " | ".join(markdown_cell(cell) for cell in cells) + " |\n")

        report.write("\n## Summary by category\n\n")
        categories = []
        for row in rows:
            if row["category"] not in categories:
                categories.append(row["category"])
        report.write("| Category | Passed | Total |\n|---|---:|---:|\n")
        for category in categories:
            category_rows = [r for r in rows if r["category"] == category]
            category_passed = sum(r["passed"] for r in category_rows)
            report.write(f"| {markdown_cell(category)} | {category_passed} | {len(category_rows)} |\n")

    print(f"\n{passed}/{total} tests passed")
    print(f"Wrote {results_path}")
    return 0 if passed == total else 1


if __name__ == "__main__":
    raise SystemExit(main())
