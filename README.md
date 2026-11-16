# TMF1434 Data Structure & Algorithms — Tech Gadget Repair Shop

A C++ console-based management system for a Tech Gadget Repair Shop that handles smartphones, tablets, laptops, smartwatches, and gaming consoles across three service priority levels (**Standard**, **Express**, **Same-Day**) and three part qualities (**OEM**, **Aftermarket**, **Refurbished**)[cite: 1].

## Project Structure & Team Division

| File | Module / Responsibility | Assigned Member |
| :--- | :--- | :--- |
| `Models.cpp` | Data structs (`Order`, `Transaction`, `DeviceSummary`) & pricing calculation | Member 1 |
| `OrderQueue.cpp` | Linked-list Queue for pending orders (Add, Edit, Cancel, Finalize) & **Linear Search** | Member 2 |
| `TransactionList.cpp` | Singly Linked List for completed transactions & **Binary Search** | Member 3 |
| `ReportSorting.cpp` | Summary report aggregation, **Merge Sort** (Device Type) & **Quick Sort** (Total Income) | Member 4 |
| `main.cpp` | Pre-set data loader (5 orders + 3 transactions) & continuous main menu loop | Member 5 |

## How to Compile & Run

Because `main.cpp` directly includes the modular `.cpp` files, compile **only `main.cpp`**:

```bash
g++ main.cpp -o main.exe
./main.exe
