# Medical Equipment Sterilization Tracker
## Test Cases

**Course:** CS212 – Data Structures  
**Project Number:** 117  
**Testing Tool:** Visual Studio 2022  
**Programming Language:** C++

### 1. Functional Testing

| Test ID | Test Case | Input / Action | Expected Result | Actual Result | Status |
|---|---|---|---|---|---|
| TC01 | Add Instrument | Add ID 101 | Instrument is added successfully | Instrument 101 was added successfully | Pass |
| TC02 | Display Inventory | Select Option 4 | Added instruments are displayed | Inventory was displayed successfully | Pass |
| TC03 | BST Search | Search for ID 101 | Instrument is found | Instrument 101 was found successfully | Pass |
| TC04 | Request Sterilization | Enqueue ID 101 | Instrument is added to the waiting queue | Instrument 101 was added to the waiting queue successfully | Pass |
| TC05 | Sterilize Instrument | Select Option 7 | Next instrument is removed from queue and added to completed cycles | Instrument was sterilized and its completed cycle was recorded successfully | Pass |
| TC06 | Display Waiting Queue | Select Option 8 | Waiting instruments are displayed | Waiting queue was displayed correctly | Pass |
| TC07 | Display Completed Cycles | Select Option 9 | Completed sterilization records are displayed | Completed sterilization records were displayed successfully | Pass |
| TC08 | BST Inorder Traversal | Select Option 10 | Instruments are displayed using inorder traversal | Inorder traversal displayed the instruments correctly | Pass |
| TC09 | BST Preorder Traversal | Select Option 11 | Instruments are displayed using preorder traversal | Preorder traversal displayed the instruments correctly | Pass |
| TC10 | Linear Search | Search for ID 101 | Instrument is found using Linked List search | Instrument 101 was found successfully using linear search | Pass |
| TC11 | View Queue Front | Select Option 13 | First waiting instrument is displayed, or an empty message appears | Queue front information was displayed correctly | Pass |
| TC12 | View Latest Completed Cycle | Select Option 14 | Latest completed cycle is displayed, or an empty message appears | Latest completed sterilization cycle was displayed successfully | Pass |
| TC13 | Display Structure Sizes | Select Option 15 | Structure size information is displayed | Structure sizes were displayed successfully | Pass |
| TC14 | Bubble Sort | Select Option 16 | Inventory is sorted by instrument ID | Inventory was sorted successfully by instrument ID | Pass |
| TC15 | Delete Instrument | Delete an existing instrument ID | Instrument is removed successfully when deletion is allowed | Instrument was deleted successfully | Pass |
| TC16 | Update Instrument Name | Update an existing instrument ID | Instrument name is updated successfully | Instrument name was updated successfully | Pass |

### 2. Error Handling and Validation Testing

| Test ID | Test Case | Input / Action | Expected Result | Actual Result | Status |
|---|---|---|---|---|---|
| TC17 | Duplicate Instrument ID | Add ID 101 again | Duplicate instrument is rejected | Duplicate instrument ID was rejected successfully | Pass |
| TC18 | Invalid Instrument ID | Search for ID 999 | Instrument is not found or invalid ID message appears | Invalid or nonexistent instrument ID was handled correctly | Pass |
| TC19 | Empty Queue | Sterilize when queue is empty | Empty queue message appears | Empty queue message was displayed correctly | Pass |
| TC20 | Invalid Menu Option | Enter 99 | Invalid choice message appears | Invalid menu choice was rejected successfully | Pass |

### 3. Testing Notes

- All tests were performed using Visual Studio 2022.
- Functional tests and input validation tests were performed.
- Screenshots of the testing results are stored in the Screenshots folder.
- All listed test cases passed during testing.

### 4. Conclusion

The Medical Equipment Sterilization Tracker was tested to verify its main functionalities, including inventory management, searching, sorting, queue operations, stack operations, BST traversals, and input validation.

All recorded test cases passed successfully, demonstrating that the implemented functionalities worked as expected during testing.ss