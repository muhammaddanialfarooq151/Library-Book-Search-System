# Library Book Search System

A C++17 Data Structures semester project that compares the performance of three data structures for managing library book records.

## Problem Statement

The system stores book records and supports insertion, searching by Book ID, deletion, and displaying record counts. The project compares three data structures under the same operations to study their performance.

## Book Record

Each book contains:
- Book ID
- Title
- Author
- Category
- Availability status

## Technologies Used

- C++
- C++17
- Standard Template Library (STL) for auxiliary tasks
- Git and GitHub

## Data Structures

1. **Unsorted Array** – Stores book records in a dynamic array.
2. **Singly Linked List** – Stores records in nodes connected through pointers.
3. **Binary Search Tree (BST)** – Stores records according to Book ID.

The BST is not self-balancing, so its worst-case time complexity can be O(n).

## Dataset Sizes

The benchmark program tests:
- 10,000 books
- 25,000 books
- 50,000 books
- 100,000 books

The records are synthetically generated with unique Book IDs.

## Theoretical Complexity

| Operation | Unsorted Array | Linked List | BST (Average) |
|---|---|---|---|
| Insertion | O(1)* | O(1) | O(log n) |
| Searching | O(n) | O(n) | O(log n) |
| Deletion | O(n) | O(n) | O(log n) |

*Array insertion is O(1) when capacity is available. BST operations can take O(n) in the worst case.

## Project Features

- Insert, search, and delete book records.
- Compare three data structures.
- Run benchmarks at four dataset sizes.
- Perform 10,000 mixed operations.
- Interactive console-based menu.
- Export benchmark results to CSV files.

## Benchmark Results

### 10,000 Mixed Operations

| Structure | Execution Time |
|---|---:|
| Unsorted Array | 153.036 ms |
| Linked List | 102.441 ms |
| BST | 9.0622 ms |

All three structures completed 10,000 operations and ended with 10,000 records in this test.

Results may vary between runs.

## How to Compile and Run

Make sure a C++17 compiler is installed.

Compile:

```bash
g++ -std=c++17 Library.cpp -o Library.exe
```

Run on Windows PowerShell:

```powershell
.\Library.exe
```

## Project Files

- `Library.cpp` – Main C++ source code.
- `benchmark_results.csv` – Performance benchmark results.
- `mixed_operations_results.csv` – Mixed operations benchmark results.
- `.gitignore` – Excludes compiled executable files.
- `README.md` – Project documentation.

## Memory Measurement Note

The reported memory values are estimated data-structure memory usage, not actual peak process RAM.

## Academic Information

**Institute:** Institute of Space Technology (IST)  
**Department:** Computing  
**Course:** 209111 – Data Structures  
**Section:** CS6A  
**Roll no: ** 250201033

**Project:** Library Book Search System  
**Semester:** Fall 2026

## Author

**Muhammad Danial Farooq**

