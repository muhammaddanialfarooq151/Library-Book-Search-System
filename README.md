# Library Book Search System

A C++ Data Structures semester project comparing three data structures for library book management and performance analysis.

## Project Overview

The Library Book Search System implements and compares three data structures:

1. **Unsorted Array**
2. **Singly Linked List**
3. **Binary Search Tree (BST)**

The project performs book insertion, searching, and deletion while measuring execution time at different dataset sizes.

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
- Standard Template Library (STL)
- Git and GitHub

## Dataset Sizes

The benchmark program tests these dataset sizes:

- 10,000 books
- 25,000 books
- 50,000 books
- 100,000 books

## Data Structures and Theoretical Complexity

| Operation | Unsorted Array | Singly Linked List | BST (Average) |
|---|---|---|---|
| Insertion | O(1) | O(1) | O(log n) |
| Searching | O(n) | O(n) | O(log n) |
| Deletion | O(n) | O(n) | O(log n) |

**Note:** An unbalanced BST can have O(n) time complexity in the worst case.

## Project Features

- Book insertion, searching, and deletion.
- Comparison of three data structures.
- Performance benchmarking at multiple dataset sizes.
- Interactive console-based menu.
- CSV export of benchmark results.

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

- `Library.cpp` — Main C++ source code.
- `benchmark_results.csv` — Benchmark results.
- `.gitignore` — Excludes compiled executable files.
- `README.md` — Project documentation.

## Project Status

The core implementation and initial benchmarking are working. Further testing, benchmark improvements, and final technical documentation are part of the project development.

## Academic Information

**Institute:** Institute of Space Technology (IST)  
**Course:** Data Structures  
**Section:** CS-06-A  
**Project:** Library Book Search System  
**Academic Term:** Fall 2026

## Author

- Muhammad Danial Farooq