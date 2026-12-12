# Student Management System (CF216 – Data Structures)

نظام لإدارة بيانات الطلاب: إضافة، حذف، تعديل، بحث، ترتيب، وعرض أعلى المعدلات، مع إمكانية التراجع عن آخر حذف.

## Team

| Name | University ID | Group | Part implemented |
|------|---------------|-------|------------------
|_(Omar Adel Eid Ali)_ | _(25030300)| _(G5)_  | |
|_ ( لرقم الجامعي)_ |_(الرقم الجامعي) _(الجروب)_ | | 
| _(اكتب الاسم)_ | _(الرقم الجامعي)_ | _(الجروب)_ | |
| _(اكتب الاسم)_ | _(الرقم الجامعي)_ | _(الجروب)_ | |
| _(اكتب الاسم)_ | _(الرقم الجامعي)_ | _(الجروب)_ | |

Team leader ID: _(اكتب ID الليدر)_

## How to run

Requires a C++17 compiler (g++ / MinGW / Clang).

```bash
g++ -std=c++17 main.cpp -o sms 
./sms          # Windows: sms.exe
```

Students are saved automatically to `students.txt` (in the folder you run from) when you choose **0. Save and exit**, and loaded again on the next start.

## Files

| File | Content |
|------|---------|
| `student.h` | `Student` struct (id, name, department, gpa) |
| `student_list.h` | Hand-written singly **Linked List** + Merge Sort + searching |
| `student_stack.h` | Hand-written **Stack** (linked nodes) used as the recycle bin |
| `main.cpp` | Menu, input validation, file save/load |
| `TEST_CASES.md` | 11 test scenarios with real inputs and outputs |

## Data structures and why we chose them

### 1) Singly Linked List (with a `tail` pointer) – stores the students
- Students are added and removed all the time, and the number of students is unknown in advance. A linked list grows and shrinks one node at a time and never needs to shift or copy elements like an array does.
- Deleting a node needs only a pointer change once the node is found.
- The `tail` pointer makes appending O(1).
- Trade-off: no random access, so searching by ID is linear.

### 2) Stack (LIFO) – the recycle bin
- "Undo" must restore the **most recently** deleted student first. That is exactly Last-In-First-Out.
- `push`, `pop`, and `peek` are all O(1).

## Algorithms

- **Merge Sort on the linked list**: splits the list in the middle (slow/fast pointers), sorts both halves recursively, then merges by relinking nodes. It is **stable** (equal GPAs keep their previous order). Merge Sort is preferred over Quick Sort/Bubble Sort on linked lists because it needs no random access and is O(n log n) in the worst case.
- **Linear search** by ID and by name (case-insensitive, partial match).
- **Top N**: sorts a temporary copy by GPA (descending) and prints the first N, so the main list order is not changed.

## Complexity analysis

`n` = number of students, `m` = length of the searched text.

| Operation | Time | Space (extra) | Explanation |
|-----------|------|---------------|-------------|
| Add student | O(n) | O(1) | Duplicate-ID check scans the list O(n); the append itself is O(1) thanks to `tail` |
| Delete by ID | O(n) | O(1) | Find the node O(n), unlink O(1); push to stack O(1) |
| Update by ID | O(n) | O(1) | Find the node O(n), change fields O(1) |
| Search by ID | O(n) | O(1) | Linear search; worst case = last node or not found |
| Search by name | O(n·m) | O(1) | Substring check on each node |
| Display all | O(n) | O(1) | One pass |
| Sort (Merge Sort) | O(n log n) best/average/worst | O(log n) | Recursion depth is log n; nodes are relinked, not copied |
| Top N | O(n log n) | O(n) | Copy list O(n), sort O(n log n), print N |
| Stack push / pop / peek | O(1) | O(1) | Only the top pointer changes |
| Restore (undo) | O(n) | O(1) | peek/pop O(1), duplicate check + add O(n) |
| Save / Load file | O(n) | O(1) | One pass over the list (load: O(n²) because each add checks duplicates) |

Total memory: O(n) for the list plus O(d) for the recycle bin, where d = number of deleted students.

## Exceptional cases handled

- Non-numeric, negative, or out-of-range numbers (ID, GPA, menu choice) → asks again.
- Empty name/department or text containing `|` → rejected.
- Duplicate ID when adding → rejected.
- Delete / update / search for an ID that does not exist → clear message.
- Delete / sort / top N on an empty list → clear message.
- Undo with an empty recycle bin, or when the ID was re-used → clear message.
- Corrupted `students.txt` lines → skipped and counted, no crash.
- End of input (Ctrl+D / Ctrl+Z) → data is saved and the program exits cleanly.

See `TEST_CASES.md` for the real outputs.

## Notes for the discussion

Every student should be able to explain: why a linked list and not an array, how `removeById` handles head / middle / tail, how Merge Sort splits and merges the list, why the stack is LIFO, and the complexity table above.
