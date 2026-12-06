# Medical Equipment Sterilization Tracker

## 1. Project Overview

The **Medical Equipment Sterilization Tracker** is a menu-driven C++ application designed to manage medical instruments and organize their sterilization process.

The system helps maintain an inventory of medical equipment, manage instruments waiting for sterilization, and keep track of completed sterilization activities.

This project demonstrates the practical use of fundamental data structures and algorithms to solve a real-world management problem.

## 2. Project Features

The system is designed to provide the following features:

- Add and manage medical instrument records.
- Delete and update instrument information.
- Search for instruments using their IDs.
- Display the available instrument inventory.
- Manage instruments waiting for sterilization.
- Track completed sterilization activities.
- Organize and retrieve instrument records efficiently.
- Handle invalid inputs and unsuccessful operations.

## 3. Data Structures Used

The project uses the following data structures:

### 3.1 Stack

Used to keep track of recently completed sterilization cycles, following the Last In, First Out (LIFO) principle.

### 3.2 Queue

Used to manage medical instruments waiting for sterilization, following the First In, First Out (FIFO) principle.

### 3.3 Linked List

Used to maintain the medical instrument inventory and support insertion, deletion, searching, updating, sorting, and displaying records.

### 3.4 Binary Search Tree (BST)

Used to organize medical instrument records and support efficient searching, insertion, deletion, and tree traversal operations based on instrument IDs.

## 4. Algorithms Used

### 4.1 Bubble Sort

**Selected Algorithm:** Bubble Sort

**Purpose:** Sorts medical instruments in ascending order based on their codes by comparing adjacent elements and swapping them when they are in the wrong order.

**Time Complexity:**
- Best Case: O(n) only if an optimized version with early termination is implemented.
- Average Case: O(n²).
- Worst Case: O(n²).

Where n represents the number of medical instruments.

## 5. Requirements

To compile and run this project, you need:

- A C++ compiler (GCC or MinGW).
- C++11 or later.
- Visual Studio Code or another C++ development environment.
- The project source files.

## 6. Project Folder Structure

The project is organized into the following folders and files:

```text
Medical-Equipment-Sterilization-Tracker/
│
├── README.md
│
├── Source_Code/
│   ├── main.cpp
│   ├── Stack.cpp
│   ├── Stack.h
│   ├── Queue.cpp
│   ├── Queue.h
│   ├── LinkedList.cpp
│   ├── LinkedList.h
│   ├── BST.cpp
│   └── BST.h
│
├── Report/
│   └── Project_Report.pdf
│
├── Screenshots/
│
└── Tests/
```

**Note:** The folder structure may be updated to match the final project implementation and repository files.

## 7. How to Compile and Run

### Requirements

- GCC or MinGW C++ Compiler.
- C++11 or later.
- Visual Studio Code or another C++ IDE.

### Steps

1. Download or clone the project repository from GitHub.
2. Open the project folder in Visual Studio Code.
3. Open the terminal inside the project directory.
4. Compile the project using the appropriate compilation command.
5. Run the generated executable.
6. Follow the displayed menu instructions to manage medical instruments.

**Note:** The final compilation and execution commands depend on the project's final file organization and whether the data structures are integrated into one application or maintained as separate programs.

## 8. Testing

The project should be tested to ensure that all operations work correctly.

The following test cases are recommended:

- Test inserting a new medical instrument.
- Test deleting an existing instrument.
- Test searching for an existing and a non-existing instrument.
- Test updating instrument information.
- Test sorting instruments by their codes.
- Test Stack push and pop operations.
- Test Queue enqueue and dequeue operations.
- Test Binary Search Tree insertion, deletion, and searching.
- Test invalid inputs and duplicate instrument codes.
- Test displaying the stored instrument records.

## 9. Screenshots

Screenshots of the program execution can be added to the `Screenshots` folder.

Suggested screenshots include:

- Main Menu.
- Adding a Medical Instrument.
- Searching for an Instrument.
- Displaying the Instrument Inventory.
- Stack Operations.
- Queue Operations.
- Binary Search Tree Operations.
- Sorting Instruments.

## 10. Team Members

| Student Name | University ID | Responsibility |
|---|---|---|
| Basmala Asser | 200080463 | Linked List |
| Eman Mohamed | 200081571 | Binary Search Tree (BST) |
| Alaa Magdy | 200081756 | Searching and Sorting, Testing, Project Report, README File, and GitHub Management |
| Badr Ali | 200086272 | Stack |
| Emad Alaa | 200070318 | Queue |

## 11. Project Information

- **Course:** CS212 – Data Structures
- **Section:** 7199
- **Project Number:** 117
- **Project Title:** Medical Equipment Sterilization Tracker
- **Implementation Language:** C++

## 12. Conclusion

The Medical Equipment Sterilization Tracker demonstrates how fundamental data structures and algorithms can be applied to manage medical equipment and organize sterilization activities.

By implementing Stack, Queue, Linked List, and Binary Search Tree, the project provides practical experience in data organization, searching, sorting, and memory management using C++.

This project was developed as part of the CS212 – Data Structures course for educational purposes.
