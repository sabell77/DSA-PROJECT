# TMF1434 Data Structure & Algorithms — Tech Gadget Repair Shop

A C++ console-based management system for a **Tech Gadget Repair Shop** that handles repairs for smartphones, tablets, laptops, smartwatches, and gaming consoles across three service priority levels (**Standard**, **Express**, **Same-Day**) and three part quality tiers (**OEM**, **Aftermarket**, **Refurbished**).

---

## Team Task Distribution & File Structure

All source files are kept in the root project directory to comply with the `*.cpp`-only submission format and prevent Git merge conflicts across team members.

| File | Owner | Module & Responsibilities |
| :--- | :--- | :--- |
| **`Models.cpp`** | *Shared Base* | Defines shared data structs (`Order`, `OrderNode`, `Transaction`, `TransactionNode`, `DeviceSummary`) and repair pricing calculation logic. |
| **`main.cpp`** | **Member 1** | **Main Menu & System Integration:** Creates the main menu, handles user input and navigation, runs the continuous program loop until Exit, loads pre-set test data, and integrates all modules. |
| **`OrderManager.cpp`** | **Member 2** | **Manage Order (Linked-List Queue):** Implements a FIFO Queue using a singly linked list to add new orders, edit pending orders, and cancel/delete pending orders. |
| **`TransactionManager.cpp`** | **Member 3** | **Order Finalization & Transactions:** Finalizes customer orders, updates status to `Completed`, generates unique Transaction IDs, and records completed transactions in a singly linked list. |
| **`SearchView.cpp`** | **Member 4** | **Searching & View Transactions:** Implements **Linear Search** (for pending orders) and **Binary Search** (for completed transactions), displays all completed transactions, and searches/displays specific transactions by ID. |
| **`ReportSorting.cpp`** | **Member 5** | **Summary Report & Sorting:** Aggregates completed transaction data into summary reports and implements **Merge Sort** (sorted by device types) and **Quick Sort** (sorted by total incomes). |

---

## How to Compile & Run

Because `main.cpp` directly `#include`s the modular `.cpp` files in dependency order, compile **only `main.cpp`**:

### Using Terminal / G++
```bash
g++ main.cpp -o main.exe
./main.exe
```

### Using VS Code
1. Open `main.cpp` so it is the active tab in the editor.
2. Press `Ctrl + Shift + B` (or click **Run / Play**) to compile and execute `main.exe`.

---

## Git Collaboration Workflow

1. **Pull latest changes** before starting work:
   ```bash
   git pull origin main
   ```
2. **Edit only your assigned `.cpp` file** to avoid merge conflicts.
3. **Test compilation** via `main.cpp` before committing.
4. **Commit and push** your updates:
   ```bash
   git add <YourFile>.cpp
   git commit -m "Implement <feature/module>"
   git push origin main
   ```

---

## Pre-Set Test Data
* **Pending Orders (Linked-List Queue):** 5 pre-loaded orders (`Order ID: 1001 – 1005`) with `Pending` status ready for editing, cancelling, searching, or finalization.
* **Completed Transactions (Linked List):** Pre-loaded completed records (`Transaction ID: 5001+`) so Binary Search and Summary Reports can be tested immediately upon launch.

---

