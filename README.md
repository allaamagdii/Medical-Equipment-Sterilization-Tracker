# Medical Equipment Sterilization Tracker

## 1. Project Overview

The Medical Equipment Sterilization Tracker is a menu-driven C++ application designed to manage medical instruments and track their sterilization process.

The system allows users to manage an instrument inventory, search for instruments, organize sterilization requests, and keep records of completed sterilization cycles.

## 2. Project Features

- Add new medical instruments.
- Delete existing instruments.
- Update instrument names.
- Display the instrument inventory.
- Search for instruments using a Binary Search Tree (BST).
- Search for instruments using Linear Search.
- Request sterilization by adding instruments to a waiting queue.
- Sterilize the next instrument in FIFO order.
- Store completed sterilization records using a stack.
- Display waiting queue information.
- Display completed sterilization cycles.
- View the latest completed cycle.
- Display structure sizes.
- Sort the inventory using Bubble Sort.
- Display BST Inorder and Preorder traversals.
- Validate user input and handle invalid operations.

## 3. Data Structures Used

### Linked List
Used to store and manage the medical instrument inventory. It supports insertion, deletion, searching, and displaying instruments.

### Stack
Used to store completed sterilization cycle records. It follows the Last In, First Out (LIFO) principle.

### Queue
Used to manage instruments waiting for sterilization. It follows the First In, First Out (FIFO) principle.

### Binary Search Tree (BST)
Used to organize instruments by their IDs and support searching, deletion, and tree traversals.

## 4. Algorithms Used

### Linear Search
Used to find an instrument by checking the inventory elements one by one.

### Binary Search Tree Search
Used to locate an instrument based on its ID through the BST structure.

### Bubble Sort
Used to sort the instrument inventory by instrument ID.

### Tree Traversal
The application supports:
- Inorder Traversal.
- Preorder Traversal.

## 5. Technologies and Requirements

- Programming Language: C++
- IDE: Microsoft Visual Studio 2022
- Standard Libraries: iostream and string
- Data structures are implemented manually using C++.

## 6. Project Folder Structure

```text
Medical-Equipment-Sterilization-Tracker/
│
├── README.md
│
├── Source_Code/
│   └── Medical_Equipment_Sterilization_Tracker.cpp
│
├── Tests/
│   └── Test_Cases.md
│
├── Screenshots/
│
├── 01_Main_Menu.png
├── 02_Add_Instrument.png
├── 03_Display_Inventory.png
├── 04_BST_Search.png
├── 05_Queue_Enqueue.png
├── 06_Sterilization.png
├── 07_Waiting_Queue.png
├── 08_Completed_Cycles.png
├── 09_BST_Inorder.png
├── 10_BST_Preorder.png
├── 11_Linear_Search.png
├── 12_Queue_Front.png
├── 13_Latest_Cycle.png
├── 14_Structure_Sizes.png
├── 15_Bubble_Sort.png
├── 16_Duplicate_ID.png
├── 17_Invalid_ID.png
├── 18_Empty_Queue.png
└── 19_Invalid_Menu.png
│
└── Report/
    └── Project_Report.pdf
```

## 7. How to Run the Project

1. Open Microsoft Visual Studio 2022.
2. Create or open a C++ project.
3. Add `Medical_Equipment_Sterilization_Tracker.cpp` to the project.
4. Build the solution.
5. Run the program.
6. Use the displayed menu to access the available features.

## 8. Testing

The application was tested using Microsoft Visual Studio 2022.

Testing covered:
- Adding, deleting, and updating instruments.
- Displaying and searching the inventory.
- Queue and stack operations.
- BST searching and traversals.
- Bubble Sort.
- Invalid input and error handling.

Test cases and results are documented in the `Tests` folder, and screenshots of the program outputs are available in the `Screenshots` folder.

## 9. Team Members

| Name | Student ID | Responsibility |
|---|---|---|
| Basmala Asser | 200080463 | Linked List |
| Eman Mohamed | 200081571 | Binary Search Tree |
| Alaa Magdy | 200081756 | Searching and Sorting, Testing, Project Report, README File, and GitHub Management |
| Badr Ali | 200086272 | Stack |
| Emad Alaa | 200070318 | Queue |

## 10. Project Information

- Course: CS212 – Data Structures
- Section: 7199
- Project Number: 117
- Project Title: Medical Equipment Sterilization Tracker

## 11. Conclusion

The project demonstrates the practical use of fundamental data structures and algorithms in a medical equipment management application. It combines Linked Lists, Stacks, Queues, Binary Search Trees, searching, and sorting to manage instruments and track sterilization activities.
