# Expression Processing Workbench — Architecture and Code Documentation

**Course:** CS212 — Data Structures  
**Project idea:** #84, Expression Processing Workbench  
**Implementation:** C++ console application

> This document describes the implementation currently present in `Source_Code/`. It intentionally describes the actual functions, arrays, pointers, and structures in the supplied code; it does not describe unused template classes or exception-based APIs.

## 1. Application overview

The application accepts arithmetic expressions in infix form, stores each expression as a record, places pending records in a FIFO queue, converts and evaluates the next expression, and supports record lookup, update, deletion, history display, tree traversals, and result sorting/searching.

The interface is a text-based console menu. Records are kept in memory while the application is running; they are cleared when the program exits.

## 2. Actual source layout

```text
ExpressionWorkbench/
├── ExpressionWorkbench.sln
├── ExpressionWorkbench.vcxproj
├── README.md
├── Source_Code/
│   ├── main.cpp
│   ├── DataStructures/
│   │   ├── Stack.h / Stack.cpp
│   │   ├── Queue.h / Queue.cpp
│   │   ├── LinkedList.h / LinkedList.cpp
│   │   └── BST.h / BST.cpp
│   ├── Logic/
│   │   └── Evaluator.h / Evaluator.cpp
│   └── UI/
│       └── CLI.h / CLI.cpp
├── Tests/
│   ├── run_tests.py
│   ├── test_cases/ (T01–T53)
│   └── test_results.md
├── Dataset/
│   ├── test_cases/
│   ├── demo/
│   └── transcripts/
├── Screenshots/
├── Reference/ExpressionWorkbench_TeamCode.cpp
├── Individual_Submissions/
└── report/
    ├── Project_Report.pdf
    └── Project_Documentation.md
```

`Source_Code/` is the source set included in the Visual Studio project. `Reference/ExpressionWorkbench_TeamCode.cpp` is retained as a separate reference copy and is not included in the Visual Studio build.

## 3. Data structures as implemented

### 3.1 Stack — fixed arrays

`Stack.cpp` maintains two fixed-size arrays of capacity 100:

- `opStack` stores operators and parentheses during infix-to-postfix conversion.
- `numStack` stores integer operands and intermediate results during postfix evaluation.

The public functions are `pushOp`, `popOp`, `topOp`, `isOpEmpty`, `isOpFull`, `opSize`, and their corresponding `pushNum`, `popNum`, `topNum`, `isNumEmpty`, `isNumFull`, and `numSize` functions. `clearOpStack` and `clearNumStack` reset the respective stacks.

The two stacks use separate top indices. Stack operations are constant-time. Overflow and underflow conditions are handled by printing a message and returning a safe fallback where applicable; the implementation does not throw C++ exceptions.

### 3.2 Queue — circular array of record IDs

`Queue.cpp` stores pending record IDs in `queueArr[100]`. The queue uses `front` and `rear` indices and wraps around with modulo arithmetic. The key operations are `enqueueID`, `dequeueID`, `frontID`, `isQueueEmpty`, `isQueueFull`, `queueSize`, `removeFromQueue`, and `displayQueue`.

Enqueue and dequeue are O(1). Removing an arbitrary ID rotates the current queue and is O(q), where q is the queue size. The queue stores IDs rather than copies of records; the record itself remains in the linked list and is indexed by the BST.

### 3.3 Singly linked list — expression history

`LinkedList.h` defines `HistoryNode` with these fields: `id`, `infix`, `postfix`, integer `result`, `status`, and `next`.

`historyHead` points to the first node. `insertHistory` appends a new record at the tail, `searchHistory` searches by ID, `deleteHistory` removes a matching node, and `displayHistory` traverses and prints all records. The implementation uses raw pointers and manually allocates/frees nodes.

Insertion, search, deletion, and traversal are O(n) in the number of records because the list is singly linked and has no tail pointer.

### 3.4 Binary Search Tree — ID index

`BST.h` defines `TreeNode` with an integer `id`, a pointer to the matching `HistoryNode`, and `left` / `right` child pointers. `treeRoot` is the root pointer.

`insertTree`, `searchTree`, and `deleteTree` implement insertion, lookup, and deletion. Deletion handles leaf nodes, one-child nodes, and two-child nodes using the inorder successor (`getSuccessor`). `inorderTree` and `preorderTree` implement the required traversals.

The BST points to the same `HistoryNode` objects owned by the linked list. Therefore, updating a record changes what the BST search and traversals display without copying the record. The BST is not self-balancing; its operation cost depends on height h and can degrade to O(n).

## 4. Expression processing logic

`Evaluator.cpp` exposes `precedence`, `isValidInfix`, `infixToPostfix`, and `evaluatePostfix`.

1. The CLI removes spaces from the entered expression.
2. `isValidInfix` checks expression structure and parentheses using the operator stack.
3. `infixToPostfix` applies operator precedence and parentheses to produce postfix notation.
4. `evaluatePostfix` reads one character at a time, pushes digit values to the integer stack, and applies operators to the top two values.
5. Division by zero and integer overflow cause evaluation to fail; the record is marked `Failed`. A failed record can be updated and queued again.

### Supported expression syntax and known limits

- Operands: single digits `0` through `9` only.
- Operators: `+`, `-`, `*`, and `/` only.
- Parentheses and spaces are accepted; spaces are removed before parsing.
- Results are integers. Integer division truncates toward zero; for example, `5/2` produces `2`.
- Multi-digit operands, decimal literals/results, unary operators, and exponentiation (`^`) are not supported.
- The expression length is limited by the fixed stack capacity (100 characters).

## 5. CLI workflow and menu

`CLI.cpp` implements the menu and record operations. The current menu is:

| Choice | Feature |
|---:|---|
| 1 | Add expression (manual ID or automatic ID) |
| 2 | Process next pending expression |
| 3 | Search by ID using the BST |
| 4 | Update an expression |
| 5 | Delete an expression |
| 6 | Display linked-list history |
| 7 | Display the waiting queue |
| 8 | Inorder BST traversal |
| 9 | Preorder BST traversal |
| 10 | Linear search through the linked list |
| 11 | Insertion sort of completed results, followed by binary search |
| 0 | Exit |

New records are validated before they are inserted. Pressing Enter at the ID prompt assigns an automatic ID; a manually entered positive ID is also accepted if it is unique. The automatic ID counter increases for each automatically assigned record; deleting a record does not rewind that counter.

Processing removes the front queue ID, locates the record through the BST, converts and evaluates its infix expression, then marks it `Done` or `Failed`. Updating a pending item keeps its queue position. Updating a previously processed item re-enqueues it.

Deletion removes the ID from the BST and queue, then deletes the linked-list node. The order matters because BST nodes contain pointers to the linked-list record.

Option 11 gathers only records with status `Done`, sorts their integer results in ascending order with insertion sort, and performs binary search. When multiple records share the searched result, the program prints the matching IDs.

## 6. File-by-file responsibilities

| File | Actual responsibility |
|---|---|
| `main.cpp` | Starts `runMenu()`; includes optional structure demonstration functions selected through the `RUN` constant. |
| `Stack.h/.cpp` | Operator and operand fixed-array stacks. |
| `Queue.h/.cpp` | Circular FIFO queue of record IDs. |
| `LinkedList.h/.cpp` | `HistoryNode` records and history operations. |
| `BST.h/.cpp` | ID-based BST indexing the linked-list records. |
| `Evaluator.h/.cpp` | Infix validation, infix-to-postfix conversion, integer postfix evaluation. |
| `CLI.h/.cpp` | Console menu, validation, CRUD, integration, sorting and searching. |
| `Tests/run_tests.py` | Drives the executable with scripted console input and checks expected output fragments. |

## 7. Validation and error cases

The application handles invalid menu choices, malformed expressions, unsupported operators, invalid or duplicate IDs, missing IDs, empty queue/history/index states, division by zero, integer overflow, and capacity limits. The automated suite also checks single-record states, BST deletion cases, queue FIFO behavior, updates, and synchronization among the structures.

The validation is implemented using boolean return values, sentinel values, and printed status messages. It is not based on a general `try/catch` exception framework.

## 8. Complexity summary

Let n be the number of history records, q the pending queue size, h the BST height, m the expression length, and d the number of completed records.

| Operation | Time complexity |
|---|---:|
| Stack push / pop / top | O(1) |
| Queue enqueue / dequeue / front | O(1) |
| Queue remove / display | O(q) |
| Linked-list insert / search / delete / display | O(n) |
| BST insert / search / delete | O(h), worst case O(n) |
| BST inorder / preorder traversal | O(n) |
| Infix-to-postfix conversion / postfix evaluation | O(m) |
| Linear search | O(n) |
| Insertion sort | O(d²) |
| Binary search | O(log d) |

## 9. Verification status

The source files were compiled with a C++ compiler and the included `Tests/run_tests.py` runner was executed against that build. The current suite contains 53 console-driven test cases; **53/53 passed** in the verification run. The runner checks for expected output fragments in order. The Visual Studio solution and project files are included, but the report does not claim that a Visual Studio IDE build was performed in this environment.
