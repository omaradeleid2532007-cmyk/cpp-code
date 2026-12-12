# Test Cases - Student Management System

All outputs below are the **real output** of the program (compiled with `g++ -std=c++17`, also checked with `-Wall -Wextra`).
To keep the document short, the main menu that is printed before every command is replaced by `[menu]`.

Tests 1-8 run one after another on the same `students.txt` file, so each test starts with the data left by the previous one.
Tests 9-11 use a fresh/prepared data file.

| # | What is tested | Type |
|---|----------------|------|
| 1 | Add students, display all | Normal |
| 2 | Non-numeric ID, negative ID, duplicate ID, empty name, GPA out of range | Exceptional |
| 3 | Search by ID and by name (found / not found) | Normal + Exceptional |
| 4 | Update with "Enter to keep old value", update missing ID | Normal + Exceptional |
| 5 | Merge Sort by GPA, name, ID (ties keep original order = stable) | Normal |
| 6 | Top N (N smaller than size, N bigger than size) | Normal + Boundary |
| 7 | Delete, restore (Stack LIFO), delete missing ID, restore from empty stack | Normal + Exceptional |
| 8 | Restore when the ID was re-used | Exceptional |
| 9 | Every operation on an empty list / empty stack | Exceptional |
| 10 | Save to file and load after restart | Normal |
| 11 | Corrupted data file | Exceptional |

---

### Test 1 - Add students and display (normal case)

**Input sequence (what the user types, one per line):**
```
1
101
Ahmed Ali
CS
3.5
1
102
Sara Hassan
IS
3.9
1
103
Omar Khaled
CS
2.8
1
104
Mona Samir
IT
3.9
6
0
```

**Actual output** (the repeated menu is replaced by `[menu]`):
```
Loaded 0 student(s) from students.txt.

[menu]
Choose an option:   ID (positive number):   Name:   Department:   GPA (0.0 - 4.0):   [OK] Student added.

[menu]
Choose an option:   ID (positive number):   Name:   Department:   GPA (0.0 - 4.0):   [OK] Student added.

[menu]
Choose an option:   ID (positive number):   Name:   Department:   GPA (0.0 - 4.0):   [OK] Student added.

[menu]
Choose an option:   ID (positive number):   Name:   Department:   GPA (0.0 - 4.0):   [OK] Student added.

[menu]
Choose an option:   ID         Name                    Department      GPA  
  --------------------------------------------------------
  101        Ahmed Ali               CS              3.50
  102        Sara Hassan             IS              3.90
  103        Omar Khaled             CS              2.80
  104        Mona Samir              IT              3.90

[menu]
Choose an option: Saved 4 student(s) to students.txt. Goodbye!
```

### Test 2 - Invalid input and duplicate ID (exceptional cases)

**Input sequence (what the user types, one per line):**
```
1
abc
-5
101
1
105

Nour
CS
5.2
hello
3.2
6
0
```

**Actual output** (the repeated menu is replaced by `[menu]`):
```
Loaded 4 student(s) from students.txt.

[menu]
Choose an option:   ID (positive number):   [!] Invalid input. Enter a whole number between 1 and 999999999.
  ID (positive number):   [!] Invalid input. Enter a whole number between 1 and 999999999.
  ID (positive number):   [!] A student with ID 101 already exists. Nothing added.

[menu]
Choose an option:   ID (positive number):   Name:   [!] Name cannot be empty or contain the '|' character.
  Name:   Department:   GPA (0.0 - 4.0):   [!] Invalid GPA. Enter a number between 0.0 and 4.0.
  GPA (0.0 - 4.0):   [!] Invalid GPA. Enter a number between 0.0 and 4.0.
  GPA (0.0 - 4.0):   [OK] Student added.

[menu]
Choose an option:   ID         Name                    Department      GPA  
  --------------------------------------------------------
  101        Ahmed Ali               CS              3.50
  102        Sara Hassan             IS              3.90
  103        Omar Khaled             CS              2.80
  104        Mona Samir              IT              3.90
  105        Nour                    CS              3.20

[menu]
Choose an option: Saved 5 student(s) to students.txt. Goodbye!
```

### Test 3 - Search by ID and by name (found / not found)

**Input sequence (what the user types, one per line):**
```
4
102
4
999
5
sa
5
zzz
0
```

**Actual output** (the repeated menu is replaced by `[menu]`):
```
Loaded 5 student(s) from students.txt.

[menu]
Choose an option:   ID to search for:   ID         Name                    Department      GPA  
  --------------------------------------------------------
  102        Sara Hassan             IS              3.90

[menu]
Choose an option:   ID to search for:   [!] No student with ID 999.

[menu]
Choose an option:   Name (or part of it):   ID         Name                    Department      GPA  
  --------------------------------------------------------
  102        Sara Hassan             IS              3.90
  104        Mona Samir              IT              3.90

[menu]
Choose an option:   Name (or part of it):   [!] No student name contains "zzz".

[menu]
Choose an option: Saved 5 student(s) to students.txt. Goodbye!
```

### Test 4 - Update a student (and keep old values with Enter)

**Input sequence (what the user types, one per line):**
```
3
103


3.4
3
999
4
103
0
```

**Actual output** (the repeated menu is replaced by `[menu]`):
```
Loaded 5 student(s) from students.txt.

[menu]
Choose an option:   ID to update:   Current record:
  ID         Name                    Department      GPA  
  --------------------------------------------------------
  103        Omar Khaled             CS              2.80
  (press Enter to keep the current value)
  New name:   New department:   New GPA:   [OK] Student updated.

[menu]
Choose an option:   ID to update:   [!] No student with ID 999.

[menu]
Choose an option:   ID to search for:   ID         Name                    Department      GPA  
  --------------------------------------------------------
  103        Omar Khaled             CS              3.40

[menu]
Choose an option: Saved 5 student(s) to students.txt. Goodbye!
```

### Test 5 - Sorting by GPA, name and ID

**Input sequence (what the user types, one per line):**
```
7
2
7
3
7
1
0
```

**Actual output** (the repeated menu is replaced by `[menu]`):
```
Loaded 5 student(s) from students.txt.

[menu]
Choose an option:   Sort by:  1) ID (ascending)   2) GPA (highest first)   3) Name (A-Z)
  Choice:   [OK] Sorted.
  ID         Name                    Department      GPA  
  --------------------------------------------------------
  102        Sara Hassan             IS              3.90
  104        Mona Samir              IT              3.90
  101        Ahmed Ali               CS              3.50
  103        Omar Khaled             CS              3.40
  105        Nour                    CS              3.20

[menu]
Choose an option:   Sort by:  1) ID (ascending)   2) GPA (highest first)   3) Name (A-Z)
  Choice:   [OK] Sorted.
  ID         Name                    Department      GPA  
  --------------------------------------------------------
  101        Ahmed Ali               CS              3.50
  104        Mona Samir              IT              3.90
  105        Nour                    CS              3.20
  103        Omar Khaled             CS              3.40
  102        Sara Hassan             IS              3.90

[menu]
Choose an option:   Sort by:  1) ID (ascending)   2) GPA (highest first)   3) Name (A-Z)
  Choice:   [OK] Sorted.
  ID         Name                    Department      GPA  
  --------------------------------------------------------
  101        Ahmed Ali               CS              3.50
  102        Sara Hassan             IS              3.90
  103        Omar Khaled             CS              3.40
  104        Mona Samir              IT              3.90
  105        Nour                    CS              3.20

[menu]
Choose an option: Saved 5 student(s) to students.txt. Goodbye!
```

### Test 6 - Top N students (list order stays unchanged)

**Input sequence (what the user types, one per line):**
```
8
2
8
50
6
0
```

**Actual output** (the repeated menu is replaced by `[menu]`):
```
Loaded 5 student(s) from students.txt.

[menu]
Choose an option:   How many top students?   Top 2 by GPA:
  ID         Name                    Department      GPA  
  --------------------------------------------------------
  102        Sara Hassan             IS              3.90
  104        Mona Samir              IT              3.90

[menu]
Choose an option:   How many top students?   Top 5 by GPA:
  ID         Name                    Department      GPA  
  --------------------------------------------------------
  102        Sara Hassan             IS              3.90
  104        Mona Samir              IT              3.90
  101        Ahmed Ali               CS              3.50
  103        Omar Khaled             CS              3.40
  105        Nour                    CS              3.20

[menu]
Choose an option:   ID         Name                    Department      GPA  
  --------------------------------------------------------
  101        Ahmed Ali               CS              3.50
  102        Sara Hassan             IS              3.90
  103        Omar Khaled             CS              3.40
  104        Mona Samir              IT              3.90
  105        Nour                    CS              3.20

[menu]
Choose an option: Saved 5 student(s) to students.txt. Goodbye!
```

### Test 7 - Delete, undo (Stack LIFO), delete missing ID

**Input sequence (what the user types, one per line):**
```
2
101
2
104
2
555
9
9
9
6
0
```

**Actual output** (the repeated menu is replaced by `[menu]`):
```
Loaded 5 student(s) from students.txt.

[menu]
Choose an option:   ID to delete:   [OK] Deleted Ahmed Ali. (Moved to the recycle bin)

[menu]
Choose an option:   ID to delete:   [OK] Deleted Mona Samir. (Moved to the recycle bin)

[menu]
Choose an option:   ID to delete:   [!] No student with ID 555.

[menu]
Choose an option:   [OK] Restored Mona Samir (ID 104).

[menu]
Choose an option:   [OK] Restored Ahmed Ali (ID 101).

[menu]
Choose an option:   [!] The recycle bin is empty. Nothing to restore.

[menu]
Choose an option:   ID         Name                    Department      GPA  
  --------------------------------------------------------
  102        Sara Hassan             IS              3.90
  103        Omar Khaled             CS              3.40
  105        Nour                    CS              3.20
  104        Mona Samir              IT              3.90
  101        Ahmed Ali               CS              3.50

[menu]
Choose an option: Saved 5 student(s) to students.txt. Goodbye!
```

### Test 8 - Undo conflict: ID re-used before restoring

**Input sequence (what the user types, one per line):**
```
2
102
1
102
New Student
CS
3.0
9
6
0
```

**Actual output** (the repeated menu is replaced by `[menu]`):
```
Loaded 5 student(s) from students.txt.

[menu]
Choose an option:   ID to delete:   [OK] Deleted Sara Hassan. (Moved to the recycle bin)

[menu]
Choose an option:   ID (positive number):   Name:   Department:   GPA (0.0 - 4.0):   [OK] Student added.

[menu]
Choose an option:   [!] Cannot restore Sara Hassan: ID 102 is now used by another student.

[menu]
Choose an option:   ID         Name                    Department      GPA  
  --------------------------------------------------------
  103        Omar Khaled             CS              3.40
  105        Nour                    CS              3.20
  104        Mona Samir              IT              3.90
  101        Ahmed Ali               CS              3.50
  102        New Student             CS              3.00

[menu]
Choose an option: Saved 5 student(s) to students.txt. Goodbye!
```

### Test 9 - Operations on an EMPTY list / EMPTY stack (exceptional cases)

**Input sequence:**
```
6
2
3
999
4
999
5
abc
7
8
9
0
```

**Actual output:**
```
Loaded 0 student(s) from students.txt.

[menu]
Choose an option:   (the list is empty)

[menu]
Choose an option:   [!] The list is empty. Nothing to delete.

[menu]
Choose an option:   ID to update:   [!] No student with ID 999.

[menu]
Choose an option:   ID to search for:   [!] No student with ID 999.

[menu]
Choose an option:   Name (or part of it):   [!] No student name contains "abc".

[menu]
Choose an option:   [!] The list is empty. Nothing to sort.

[menu]
Choose an option:   [!] The list is empty.

[menu]
Choose an option:   [!] The recycle bin is empty. Nothing to restore.

[menu]
Choose an option: Saved 0 student(s) to students.txt. Goodbye!
```

### Test 10 - Data persistence (restart the program)

Run 1: add student 201 then exit. Run 2: start again and display.

**Actual output of run 2:**
```
Loaded 1 student(s) from students.txt.

[menu]
Choose an option:   ID         Name                    Department      GPA  
  --------------------------------------------------------
  201        Khaled Youssef          CS              3.70

[menu]
Choose an option: Saved 1 student(s) to students.txt. Goodbye!
```

### Test 11 - Corrupted data file (bad lines are skipped, not crashed)

students.txt contains: 1 valid line, 1 garbage line, 1 GPA out of range, 1 duplicate ID.

**Actual output:**
```
Loaded 1 student(s) from students.txt (3 invalid line(s) skipped).

[menu]
Choose an option:   ID         Name                    Department      GPA  
  --------------------------------------------------------
  301        Good One                CS              3.10

[menu]
Choose an option: Saved 1 student(s) to students.txt. Goodbye!
```
