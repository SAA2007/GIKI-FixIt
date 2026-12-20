# GIKI FixIt — Hostel Maintenance Portal

![Language](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![Course](https://img.shields.io/badge/Course-CS--101%20Fall%202026-1F6FEB?style=flat-square)
![Institution](https://img.shields.io/badge/Institution-GIKI-0A3D62?style=flat-square)
![Storage](https://img.shields.io/badge/Storage-CSV%20Files-2E8B57?style=flat-square)
![Roles](https://img.shields.io/badge/Roles-Student%20%7C%20Worker%20%7C%20Admin-6F42C1?style=flat-square)

A C++ console-based hostel maintenance and complaint management system built for **GIKI** hostels (`H1`–`H14`, `GH`, and `PL`) as a **CS-101 (Computing & AI, Fall 2026)** semester project. All data is stored persistently in CSV files with separate portals for **Students**, **Workers**, and **Admins**.

---

## Team Members

| Name | Registration # |
| :--- | :--- |
| Syed Abdullah Ahmed | `2026718` |
| Syed Ibrahim Kashif | `2026727` |
| Momin Isam | `2026374` |

---

## Features by Role

### Authentication & Accounts
- **First-Time Setup:** If `accounts.csv` is empty, the program automatically prompts to create the first Admin account.
- **Role-Based Sign Up:**
  - **Students** register with a 7-digit Reg #, Hostel (`1–14`, `GH`, or `PL`), and Room #.
  - **Workers** choose a specialty (`Plumbing`, `Electrical`, `Carpentry`, `Network`, or `HVAC`) and remain pending until approved by an Admin.
- **Password Encryption:** Passwords are encrypted using a recursive Caesar cipher (`+3` character shift) in `encryptPassword()` before saving to `accounts.csv`.
- **Input Validation:** Uses `getline()` with checks to block empty inputs, spaces, and commas so CSV parsing stays intact.

### Student Portal
1. **Create Task:** Select a category, enter a description (`1–20` words, counted via pointer), and choose urgency (`1–3`). Deadlines are set automatically using `allowedHours = (8 - 2 * urgency) * 24` (`1` → 144h, `2` → 96h, `3` → 48h), and the creation date (`DD-MM-YYYY`) is recorded with `<ctime>`.
2. **View Created Tasks & Rate Completed Tasks:** Displays all tasks submitted by the student (`displayStudentTasks()`) in a formatted table along with a summary count (`Total`, `Pending`, `Active`, `Completed`). If any completed task is still unrated, prompts right away to rate it (`1–5` stars), automatically refreshing the assigned worker's rating points and payout.
3. **Register Complaint:** File a feedback complaint (`C#...`, `1–30` words) linked to one of the student's own tasks for Admin review.
4. **Return to Main Menu:** Logs out of the Student Portal back to the main menu.

### Worker Portal
1. **My Active / Completed Tasks:** View assigned tasks and mark `Active` tasks as `Completed` (recording the completion date via `<ctime>`).
2. **Pending Tasks (Filtered by Specialty):** View only `Pending` tasks matching the worker's specialty and accept a task (`Active`).
3. **View Rating & Payout:** View completed task count, aggregate rating (`/5`), and payout (PKR). Admin bonus/penalty adjustments saved in `accounts.csv` are preserved.
   - `RatingPoints = (completedTasks * 10) + (totalRating * 2) - (lateTasks * 5)`
   - `Payout = (completedTasks * 500) + (RatingPoints * 25)`

### Admin Panel
1. **Approve Pending Workers:** Lists unapproved worker accounts and activates selected accounts via pointer (`approveAccount()`).
2. **2D Hostel Summary & Task Management:** Displays a `16 hostels × 5 task types` summary matrix (`buildHostelGrid()` / `printHostelGrid()`), lists all tasks, allows modifying urgency or status (prompting for an approved matching-specialty worker when moving a `Pending` task to `Active`), and supports deleting tasks while keeping IDs unique and syncing affected workers' stats.
3. **Create New Admin Account:** Adds additional Admin accounts directly to `accounts.csv`.
4. **View & Manage Complaints:** Displays all student complaints (`C#...`) and allows toggling status between `Resolved` and `Pending`.
5. **Adjust Worker Stats / Payout:** Lists approved workers and allows setting exact values or applying `+`/`-` bonus/penalty adjustments to `ratingPoints` and `payout` (clamped at `0`).

---

## Project Structure

```text
GIKI-FixIt/
├── main.cpp              # Complete C++ console application
├── accounts.csv          # User accounts, roles, approval status, and worker stats
├── tasks.csv             # Active and completed maintenance tasks
├── complaints.csv        # Student feedback complaints and resolution status
├── DEVELOPMENT_PLAN.md   # Initial team plan and turn breakdown
└── README.md             # Project overview and usage guide
```

---

## CSV Database Schemas

| File | Columns |
| :--- | :--- |
| **`accounts.csv`** (10 cols) | `username, password, role, regOrSkill, hostel, room, isApproved, tasksDone, ratingPoints, payout` |
| **`tasks.csv`** (13 cols) | `taskID, studentUsername, taskHostel, taskRoom, taskDesc, workerUsername, dateCreated, dateCompleted, taskType, taskUrgency, taskStatus, allowedHours, taskRating` |
| **`complaints.csv`** (6 cols) | `complaintID, complaintStudent, complaintTaskID, complaintText, complaintDate, complaintStatus` |

---

## CS-101 Concepts Covered

| Concept | Where It Is Used |
| :--- | :--- |
| **1D Parallel Arrays** | Storing loaded rows for accounts, tasks, and complaints in memory |
| **2D Array & Functions with 2D Arrays** | `hostelGrid[16][5]` in `buildHostelGrid()` and `printHostelGrid()` |
| **Recursion** | `encryptPassword(string password, int index = 0)` |
| **Pointers & Functions with Pointers** | `countWords(const char* ptr)`, `updateTaskStatus(string* statusPtr, string newStatus)`, `approveAccount(int* approvedPtr)` |
| **Pass by Value & Reference** | `calculateWorkerStats(int, int&, int&, int&)`, `adjustWorkerAccountStats(int&, int&, int, int)` |
| **File Handling** | Reading/writing CSV files with `ifstream`, `ofstream`, and `stringstream` |
| **Control Structures** | `if / else if / else`, `switch` (`adminMenu`), and `for` / `while` / `do-while` loops |
| **Date & Formatting Libraries** | `<ctime>` (`getCurrentDate()`, `dateToDays()`) and `<iomanip>` table formatting |

---

## How to Compile & Run

Requires a C++ compiler such as `g++` (MinGW on Windows, GCC/Clang on Linux or macOS).

### Windows (PowerShell)
```powershell
g++ main.cpp -o main.exe
.\main.exe
```

### Linux / macOS
```bash
g++ main.cpp -o main
./main
```

> **Note:** Sample accounts, tasks, and complaints are already included in the CSV files. To start from a clean database and trigger first-time Admin setup, empty `accounts.csv`, `tasks.csv`, and `complaints.csv` before running.
