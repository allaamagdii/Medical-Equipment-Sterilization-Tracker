// MEDICAL EQUIPMENT STERILIZATION TRACKER

#include <iostream>
#include <string>
#include <cctype>
#include <limits>

using namespace std;


// ===== DECLARATIONS FROM Instrument.h =====
struct Instrument {
    int id;
    string name;
    string status;
    Instrument* next;

    Instrument(int instrumentId, const string& instrumentName);
};


// ===== DECLARATIONS FROM CycleStack.h =====
struct CycleRecord {
    int cycleNumber;
    int instrumentId;
    string instrumentName;
    string method;
};

struct StackNode {
    CycleRecord record;
    StackNode* next;

    StackNode(const CycleRecord& value, StackNode* nextNode);
};

class CycleStack {
private:
    StackNode* topNode;
    int count;

public:
    CycleStack();
    ~CycleStack();

    CycleStack(const CycleStack&) = delete;
    CycleStack& operator=(const CycleStack&) = delete;

    void push(const CycleRecord& record);
    bool pop();
    const CycleRecord* peek() const;
    bool isEmpty() const;
    int size() const;
    void display() const;
};


// ===== DECLARATIONS FROM InventoryList.h =====
class InventoryList {
private:
    Instrument* head;
    int count;

public:
    InventoryList();
    ~InventoryList();

    InventoryList(const InventoryList&) = delete;
    InventoryList& operator=(const InventoryList&) = delete;

    Instrument* insert(int id, const string& name);
    bool remove(int id);
    Instrument* linearSearch(int id) const;
    void display() const;
    void bubbleSort();
    int size() const;
    bool isEmpty() const;
};


// ===== DECLARATIONS FROM InstrumentBST.h =====
struct BSTNode {
    int id;
    Instrument* instrument;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int instrumentId, Instrument* ptr);
};

class InstrumentBST {
private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, int id, Instrument* instrument);
    BSTNode* findMinimum(BSTNode* node) const;
    BSTNode* deleteNode(BSTNode* node, int id);
    void inorderTraversal(BSTNode* node) const;
    void preorderTraversal(BSTNode* node) const;
    void destroy(BSTNode* node);

public:
    InstrumentBST();
    ~InstrumentBST();

    InstrumentBST(const InstrumentBST&) = delete;
    InstrumentBST& operator=(const InstrumentBST&) = delete;

    void insert(int id, Instrument* instrument);
    bool remove(int id);
    Instrument* search(int id) const;
    void displayInorder() const;
    void displayPreorder() const;
    bool isEmpty() const;
};


// ===== DECLARATIONS FROM SterilizationQueue.h =====
struct QueueNode {
    Instrument* instrument;
    QueueNode* next;

    explicit QueueNode(Instrument* ptr);
};

class SterilizationQueue {
private:
    QueueNode* first;
    QueueNode* last;
    int count;

public:
    SterilizationQueue();
    ~SterilizationQueue();

    SterilizationQueue(const SterilizationQueue&) = delete;
    SterilizationQueue& operator=(const SterilizationQueue&) = delete;

    void enqueue(Instrument* instrument);
    Instrument* dequeue();
    Instrument* front() const;
    bool contains(int instrumentId) const;
    bool isEmpty() const;
    int size() const;
    void display() const;
};


// ===== DECLARATIONS FROM Validation.h =====
bool isValidInstrumentId(int id);
bool isValidInstrumentName(const string& name);
bool isValidMethod(const string& method);
bool parseInteger(const string& text, long long& value);


// ===== DECLARATIONS FROM SterilizationTracker.h =====
class SterilizationTracker {
private:
    InventoryList inventory;
    InstrumentBST index;
    SterilizationQueue waitingQueue;
    CycleStack completedCycles;
    int nextCycleNumber;

public:
    SterilizationTracker();

    void addInstrument(int id);
    void removeInstrument(int id);
    void updateInstrumentName(int id, const string& newName);
    void requestSterilization(int id);
    void processNextInstrument(const string& method);
    void lookupInstrument(int id) const;
    void linearSearchInstrument(int id) const;
    void showInventory() const;
    void sortInventory();
    void showQueue() const;
    void showQueueFront() const;
    void showCompletedCycles() const;
    void showLatestCycle() const;
    void removeLatestCycleRecord();
    void showBSTInorder() const;
    void showBSTPreorder() const;
    void showSizes() const;
};


// ===== IMPLEMENTATION FROM Instrument.cpp =====
Instrument::Instrument(int instrumentId, const string& instrumentName)
    : id(instrumentId),
    name(instrumentName),
    status("Not Sterilized"),
    next(nullptr) {
}


// ===== IMPLEMENTATION FROM CycleStack.cpp =====
StackNode::StackNode(const CycleRecord& value, StackNode* nextNode)
    : record(value), next(nextNode) {
}

CycleStack::CycleStack() : topNode(nullptr), count(0) {}

CycleStack::~CycleStack() {
    while (!isEmpty())
        pop();
}

void CycleStack::push(const CycleRecord& record) {
    topNode = new StackNode(record, topNode);
    ++count;
}

bool CycleStack::pop() {
    if (isEmpty())
        return false;

    StackNode* oldTop = topNode;
    topNode = topNode->next;
    delete oldTop;
    --count;
    return true;
}

const CycleRecord* CycleStack::peek() const {
    return isEmpty() ? nullptr : &topNode->record;
}

bool CycleStack::isEmpty() const {
    return topNode == nullptr;
}

int CycleStack::size() const {
    return count;
}

void CycleStack::display() const {
    if (isEmpty()) {
        cout << "\nNo completed sterilization cycles yet.\n";
        return;
    }

    cout << "\n------ COMPLETED CYCLES (NEWEST FIRST) ------\n";
    for (StackNode* current = topNode; current != nullptr; current = current->next) {
        cout << "Cycle #" << current->record.cycleNumber
            << " | ID: " << current->record.instrumentId
            << " | Name: " << current->record.instrumentName
            << " | Method: " << current->record.method << '\n';
    }
    cout << "Completed cycle records: " << count << '\n';
}


// ===== IMPLEMENTATION FROM InventoryList.cpp =====
InventoryList::InventoryList() : head(nullptr), count(0) {}

InventoryList::~InventoryList() {
    while (head != nullptr) {
        Instrument* oldHead = head;
        head = head->next;
        delete oldHead;
    }
}

Instrument* InventoryList::insert(int id, const string& name) {
    Instrument* node = new Instrument(id, name);

    if (head == nullptr) {
        head = node;
    }
    else {
        Instrument* current = head;
        while (current->next != nullptr)
            current = current->next;
        current->next = node;
    }

    ++count;
    return node;
}

void InventoryList::bubbleSort() {
    if (head == nullptr || head->next == nullptr)
        return;

    bool swapped;

    do {
        swapped = false;
        Instrument* previous = nullptr;
        Instrument* current = head;

        while (current->next != nullptr) {
            Instrument* nextNode = current->next;

            if (current->id > nextNode->id) {
                current->next = nextNode->next;
                nextNode->next = current;

                if (previous == nullptr)
                    head = nextNode;
                else
                    previous->next = nextNode;

                previous = nextNode;
                swapped = true;
            }
            else {
                previous = current;
                current = current->next;
            }
        }
    } while (swapped);
}

bool InventoryList::remove(int id) {
    Instrument* current = head;
    Instrument* previous = nullptr;

    while (current != nullptr && current->id != id) {
        previous = current;
        current = current->next;
    }

    if (current == nullptr)
        return false;

    if (previous == nullptr)
        head = current->next;
    else
        previous->next = current->next;

    delete current;
    --count;
    return true;
}

Instrument* InventoryList::linearSearch(int id) const {
    Instrument* current = head;
    while (current != nullptr) {
        if (current->id == id)
            return current;
        current = current->next;
    }
    return nullptr;
}

void InventoryList::display() const {
    if (isEmpty()) {
        cout << "\nInventory is empty.\n";
        return;
    }

    cout << "\n--------------- INSTRUMENT INVENTORY ---------------\n";
    cout << "ID\tName\t\t\tStatus\n";
    cout << "----------------------------------------------------\n";

    for (Instrument* current = head; current != nullptr; current = current->next) {
        cout << current->id << "\t"
            << current->name << "\t\t"
            << current->status << '\n';
    }
    cout << "Total instruments: " << count << '\n';
}

int InventoryList::size() const {
    return count;
}

bool InventoryList::isEmpty() const {
    return head == nullptr;
}


// ===== IMPLEMENTATION FROM InstrumentBST.cpp =====
BSTNode::BSTNode(int instrumentId, Instrument* ptr)
    : id(instrumentId), instrument(ptr), left(nullptr), right(nullptr) {
}

InstrumentBST::InstrumentBST() : root(nullptr) {}

InstrumentBST::~InstrumentBST() {
    destroy(root);
}

BSTNode* InstrumentBST::insertNode(BSTNode* node, int id, Instrument* instrument) {
    if (node == nullptr)
        return new BSTNode(id, instrument);

    if (id < node->id)
        node->left = insertNode(node->left, id, instrument);
    else if (id > node->id)
        node->right = insertNode(node->right, id, instrument);

    return node;
}

BSTNode* InstrumentBST::findMinimum(BSTNode* node) const {
    while (node != nullptr && node->left != nullptr)
        node = node->left;
    return node;
}

BSTNode* InstrumentBST::deleteNode(BSTNode* node, int id) {
    if (node == nullptr)
        return nullptr;

    if (id < node->id) {
        node->left = deleteNode(node->left, id);
    }
    else if (id > node->id) {
        node->right = deleteNode(node->right, id);
    }
    else {
        if (node->left == nullptr) {
            BSTNode* rightChild = node->right;
            delete node;
            return rightChild;
        }
        if (node->right == nullptr) {
            BSTNode* leftChild = node->left;
            delete node;
            return leftChild;
        }

        BSTNode* successor = findMinimum(node->right);
        node->id = successor->id;
        node->instrument = successor->instrument;
        node->right = deleteNode(node->right, successor->id);
    }
    return node;
}

void InstrumentBST::inorderTraversal(BSTNode* node) const {
    if (node == nullptr)
        return;
    inorderTraversal(node->left);
    cout << "ID: " << node->id
        << " | Name: " << node->instrument->name
        << " | Status: " << node->instrument->status << '\n';
    inorderTraversal(node->right);
}

void InstrumentBST::preorderTraversal(BSTNode* node) const {
    if (node == nullptr)
        return;
    cout << "ID: " << node->id
        << " | Name: " << node->instrument->name
        << " | Status: " << node->instrument->status << '\n';
    preorderTraversal(node->left);
    preorderTraversal(node->right);
}

void InstrumentBST::destroy(BSTNode* node) {
    if (node == nullptr)
        return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

void InstrumentBST::insert(int id, Instrument* instrument) {
    root = insertNode(root, id, instrument);
}

bool InstrumentBST::remove(int id) {
    if (search(id) == nullptr)
        return false;
    root = deleteNode(root, id);
    return true;
}

Instrument* InstrumentBST::search(int id) const {
    BSTNode* current = root;
    while (current != nullptr) {
        if (id == current->id)
            return current->instrument;
        current = (id < current->id) ? current->left : current->right;
    }
    return nullptr;
}

void InstrumentBST::displayInorder() const {
    if (isEmpty()) {
        cout << "\nBST is empty.\n";
        return;
    }
    cout << "\nBST INORDER (ascending instrument ID)\n";
    inorderTraversal(root);
}

void InstrumentBST::displayPreorder() const {
    if (isEmpty()) {
        cout << "\nBST is empty.\n";
        return;
    }
    cout << "\nBST PREORDER\n";
    preorderTraversal(root);
}

bool InstrumentBST::isEmpty() const {
    return root == nullptr;
}


// ===== IMPLEMENTATION FROM SterilizationQueue.cpp =====
QueueNode::QueueNode(Instrument* ptr) : instrument(ptr), next(nullptr) {}

SterilizationQueue::SterilizationQueue()
    : first(nullptr), last(nullptr), count(0) {
}

SterilizationQueue::~SterilizationQueue() {
    while (!isEmpty())
        dequeue();
}

void SterilizationQueue::enqueue(Instrument* instrument) {
    if (instrument == nullptr)
        return;

    QueueNode* node = new QueueNode(instrument);
    if (last == nullptr)
        first = last = node;
    else {
        last->next = node;
        last = node;
    }
    ++count;
}

Instrument* SterilizationQueue::dequeue() {
    if (isEmpty())
        return nullptr;

    QueueNode* oldFirst = first;
    Instrument* result = oldFirst->instrument;
    first = first->next;

    if (first == nullptr)
        last = nullptr;

    delete oldFirst;
    --count;
    return result;
}

Instrument* SterilizationQueue::front() const {
    return isEmpty() ? nullptr : first->instrument;
}

bool SterilizationQueue::contains(int instrumentId) const {
    for (QueueNode* current = first; current != nullptr; current = current->next) {
        if (current->instrument->id == instrumentId)
            return true;
    }
    return false;
}

bool SterilizationQueue::isEmpty() const {
    return first == nullptr;
}

int SterilizationQueue::size() const {
    return count;
}

void SterilizationQueue::display() const {
    if (isEmpty()) {
        cout << "\nNo instruments are waiting for sterilization.\n";
        return;
    }

    cout << "\n--------- WAITING QUEUE (FIFO) ---------\n";
    int position = 1;
    for (QueueNode* current = first; current != nullptr; current = current->next) {
        cout << position++ << ". ID: " << current->instrument->id
            << " | " << current->instrument->name
            << " | " << current->instrument->status << '\n';
    }
    cout << "Waiting instruments: " << count << '\n';
}


// ===== IMPLEMENTATION FROM Validation.cpp =====
bool isValidInstrumentId(int id) {
    return id >= 101 && id <= 106;
}

bool isValidInstrumentName(const string& name) {
    if (name.find_first_not_of(" \t\r\n") == string::npos)
        return false;

    for (unsigned char ch : name) {
        if (isdigit(ch))
            return false;
    }
    return true;
}

bool isValidMethod(const string& method) {
    return method.find_first_not_of(" \t\r\n") != string::npos;
}

bool parseInteger(const string& text, long long& value) {
    size_t first = text.find_first_not_of(" \t\r\n");
    if (first == string::npos)
        return false;

    size_t last = text.find_last_not_of(" \t\r\n");
    size_t i = first;
    bool negative = false;

    if (text[i] == '+' || text[i] == '-') {
        negative = (text[i] == '-');
        ++i;
    }
    if (i > last)
        return false;

    unsigned long long number = 0;
    const unsigned long long limit = negative
        ? static_cast<unsigned long long>(numeric_limits<long long>::max()) + 1ULL
        : static_cast<unsigned long long>(numeric_limits<long long>::max());

    for (; i <= last; ++i) {
        unsigned char ch = static_cast<unsigned char>(text[i]);
        if (!isdigit(ch))
            return false;
        unsigned int digit = ch - '0';
        if (number > (limit - digit) / 10ULL)
            return false;
        number = number * 10ULL + digit;
    }

    if (negative) {
        if (number == limit)
            value = numeric_limits<long long>::min();
        else
            value = -static_cast<long long>(number);
    }
    else {
        value = static_cast<long long>(number);
    }
    return true;
}


// ===== IMPLEMENTATION FROM SterilizationTracker.cpp =====
SterilizationTracker::SterilizationTracker() : nextCycleNumber(1) {}

void SterilizationTracker::addInstrument(int id) {
    if (!isValidInstrumentId(id)) {
        cout << "Error: ID must be between 101 and 106.\n";
        return;
    }

    string name;
    switch (id) {
    case 101: name = "Scissors"; break;
    case 102: name = "Scalpel"; break;
    case 103: name = "Forceps"; break;
    case 104: name = "Tweezers"; break;
    case 105: name = "Needle Holder"; break;
    case 106: name = "Retractor"; break;
    }
    if (index.search(id) != nullptr) {
        cout << "Error: ID already exists. Duplicate IDs are not allowed.\n";
        return;
    }

    Instrument* instrument = inventory.insert(id, name);
    index.insert(id, instrument);
    cout << "Instrument added successfully to Inventory and BST.\n";
}

void SterilizationTracker::removeInstrument(int id) {
    if (!isValidInstrumentId(id)) {
        cout << "Error: ID must be between 101 and 106.\n";
        return;
    }

    Instrument* instrument = index.search(id);
    if (instrument == nullptr) {
        cout << "Error: instrument ID was not found.\n";
        return;
    }
    if (instrument->status == "Waiting" || waitingQueue.contains(id)) {
        cout << "Cannot remove: instrument is still in the waiting queue.\n";
        return;
    }

    index.remove(id);
    inventory.remove(id);
    cout << "Instrument removed from Inventory and BST.\n";
}

void SterilizationTracker::updateInstrumentName(int id, const string& newName) {
    if (!isValidInstrumentId(id)) {
        cout << "Error: ID must be between 101 and 106.\n";
        return;
    }
    Instrument* instrument = index.search(id);
    if (instrument == nullptr) {
        cout << "Error: instrument ID was not found.\n";
        return;
    }
    if (!isValidInstrumentName(newName)) {
        cout << "Error: name must not be empty or contain digits.\n";
        return;
    }

    instrument->name = newName;
    cout << "Instrument name updated successfully in the shared record.\n";
}

void SterilizationTracker::requestSterilization(int id) {
    if (!isValidInstrumentId(id)) {
        cout << "Error: ID must be between 101 and 106.\n";
        return;
    }

    Instrument* instrument = index.search(id);
    if (instrument == nullptr) {
        cout << "Error: instrument ID was not found.\n";
        return;
    }
    if (waitingQueue.contains(id)) {
        cout << "This instrument is already in the waiting queue.\n";
        return;
    }

    instrument->status = "Waiting";
    waitingQueue.enqueue(instrument);
    cout << instrument->name << " added to the waiting queue.\n";
}

void SterilizationTracker::processNextInstrument(const string& method) {
    if (waitingQueue.isEmpty()) {
        cout << "Queue is empty. There is nothing to sterilize.\n";
        return;
    }
    if (!isValidMethod(method)) {
        cout << "Error: sterilization method cannot be empty.\n";
        return;
    }

    Instrument* instrument = waitingQueue.dequeue();
    instrument->status = "Sterilized";

    CycleRecord record;
    record.cycleNumber = nextCycleNumber++;
    record.instrumentId = instrument->id;
    record.instrumentName = instrument->name;
    record.method = method;
    completedCycles.push(record);

    cout << "Sterilization completed successfully.\n"
        << "ID: " << instrument->id
        << " | Name: " << instrument->name
        << " | New status: " << instrument->status << '\n';
}

void SterilizationTracker::lookupInstrument(int id) const {
    if (!isValidInstrumentId(id)) {
        cout << "Error: ID must be between 101 and 106.\n";
        return;
    }

    Instrument* instrument = index.search(id);
    if (instrument == nullptr) {
        cout << "Instrument not found in BST.\n";
        return;
    }

    cout << "\nInstrument found using BST:\n"
        << "ID: " << instrument->id << '\n'
        << "Name: " << instrument->name << '\n'
        << "Status: " << instrument->status << '\n';
}

void SterilizationTracker::linearSearchInstrument(int id) const {
    if (!isValidInstrumentId(id)) {
        cout << "Error: ID must be between 101 and 106.\n";
        return;
    }

    Instrument* instrument = inventory.linearSearch(id);
    if (instrument == nullptr) {
        cout << "Instrument not found by Linear Search.\n";
        return;
    }

    cout << "Linear Search found: ID " << instrument->id
        << " | " << instrument->name
        << " | Status: " << instrument->status << '\n';
}

void SterilizationTracker::showInventory() const {
    inventory.display();
}

void SterilizationTracker::sortInventory() {
    inventory.bubbleSort();
    cout << "Inventory sorted successfully using Bubble Sort.\n";
    inventory.display();
}

void SterilizationTracker::showQueue() const {
    waitingQueue.display();
}

void SterilizationTracker::showQueueFront() const {
    Instrument* instrument = waitingQueue.front();
    if (instrument == nullptr) {
        cout << "Queue is empty; there is no front instrument.\n";
        return;
    }
    cout << "Next instrument: ID " << instrument->id
        << " | " << instrument->name
        << " | Status: " << instrument->status << '\n';
}

void SterilizationTracker::showCompletedCycles() const {
    completedCycles.display();
}

void SterilizationTracker::showLatestCycle() const {
    const CycleRecord* record = completedCycles.peek();
    if (record == nullptr) {
        cout << "Stack is empty; no completed cycle to show.\n";
        return;
    }
    cout << "Latest cycle (top of Stack): Cycle #" << record->cycleNumber
        << " | ID: " << record->instrumentId
        << " | " << record->instrumentName
        << " | Method: " << record->method << '\n';
}

void SterilizationTracker::removeLatestCycleRecord() {
    if (completedCycles.pop())
        cout << "Latest cycle record removed from history.\n";
    else
        cout << "Stack is empty; nothing to remove.\n";
}

void SterilizationTracker::showBSTInorder() const {
    index.displayInorder();
}

void SterilizationTracker::showBSTPreorder() const {
    index.displayPreorder();
}

void SterilizationTracker::showSizes() const {
    cout << "\n--------- STRUCTURE SIZES ---------\n"
        << "Inventory Linked List: " << inventory.size() << '\n'
        << "Instrument BST:        " << (index.isEmpty() ? 0 : inventory.size()) << '\n'
        << "Waiting Queue:         " << waitingQueue.size() << '\n'
        << "Completed Stack:       " << completedCycles.size() << '\n';
}


// ===== IMPLEMENTATION FROM main.cpp =====
namespace {
    bool inputEnded = false;

    string readLine(const string& prompt) {
        string line;
        cout << prompt;
        if (!getline(cin, line)) {
            inputEnded = true;
            return "";
        }
        return line;
    }

    long long readInteger(const string& prompt) {
        while (!inputEnded) {
            string line = readLine(prompt);
            if (inputEnded)
                return 0;

            long long value = 0;
            if (parseInteger(line, value))
                return value;

            cout << "Invalid input. Please enter a whole number.\n";
        }
        return 0;
    }

    int readMenuChoice() {
        while (!inputEnded) {
            long long choice = readInteger("Enter your choice: ");
            if (inputEnded)
                return 0;
            if (choice >= 0 && choice <= 16)
                return static_cast<int>(choice);
            cout << "Invalid choice. Choose a number from 0 to 16.\n";
        }
        return 0;
    }

    int readInstrumentId(const string& prompt) {
        while (!inputEnded) {
            long long id = readInteger(prompt);
            if (inputEnded)
                return 0;
            if (id >= 101 && id <= 106)
                return static_cast<int>(id);
            cout << "Invalid ID. Enter a number from 101 to 106.\n";
        }
        return 0;
    }

    string readInstrumentName(const string& prompt) {
        while (!inputEnded) {
            string name = readLine(prompt);
            if (inputEnded)
                return "";
            if (isValidInstrumentName(name))
                return name;
            cout << "Invalid name. It cannot be blank or contain digits.\n";
        }
        return "";
    }

    string readNonEmptyLine(const string& prompt) {
        while (!inputEnded) {
            string value = readLine(prompt);
            if (inputEnded)
                return "";
            if (isValidMethod(value))
                return value;
            cout << "Input cannot be blank. Please try again.\n";
        }
        return "";
    }

    void printMenu() {
        cout
            << "\n========== MEDICAL EQUIPMENT STERILIZATION TRACKER ==========\n"
            << "1  Add New Instrument\n"
            << "2  Delete Instrument\n"
            << "3  Update Instrument Name\n"
            << "4  Display Instrument Inventory\n"
            << "5  Search Instrument (BST)\n"
            << "6  Request Sterilization (Enqueue)\n"
            << "7  Sterilize Next Instrument (Dequeue + Stack Push)\n"
            << "8  Display Waiting Queue\n"
            << "9  Display Completed Cycles (Stack)\n"
            << "10 Display BST Inorder Traversal\n"
            << "11 Display BST Preorder Traversal\n"
            << "12 Linear Search (Linked List)\n"
            << "13 View Queue Front\n"
            << "14 View Latest Completed Cycle (Stack Peek)\n"
            << "15 Display Structure Sizes\n"
            << "16 Sort Inventory (Bubble Sort)\n"
            << "0  Exit\n"
            << "=============================================================\n";
    }
}

int main() {
    SterilizationTracker tracker;
    printMenu();

    while (!inputEnded) {
        
        int choice = readMenuChoice();
        if (inputEnded)
            break;

        switch (choice) {
        case 1: {
            int id = readInstrumentId("Enter instrument ID (101-106): ");
            if (!inputEnded) tracker.addInstrument(id);
            break;
        }
        case 2: {
            int id = readInstrumentId("Enter ID to delete: ");
            if (!inputEnded) tracker.removeInstrument(id);
            break;
        }
        case 3: {
            int id = readInstrumentId("Enter ID to update: ");
            if (inputEnded) break;
            string name = readInstrumentName("Enter new instrument name: ");
            if (!inputEnded) tracker.updateInstrumentName(id, name);
            break;
        }
        case 4:
            tracker.showInventory();
            break;
        case 5: {
            int id = readInstrumentId("Enter instrument ID to search in BST: ");
            if (!inputEnded) tracker.lookupInstrument(id);
            break;
        }
        case 6: {
            int id = readInstrumentId("Enter instrument ID to add to waiting queue: ");
            if (!inputEnded) tracker.requestSterilization(id);
            break;
        }
        case 7: {
            string method = readNonEmptyLine(
                "Enter sterilization method (e.g. Autoclave, EtO, Plasma): ");
            if (!inputEnded) tracker.processNextInstrument(method);
            break;
        }
        case 8:
            tracker.showQueue();
            break;
        case 9:
            tracker.showCompletedCycles();
            break;
        case 10:
            tracker.showBSTInorder();
            break;
        case 11:
            tracker.showBSTPreorder();
            break;
        case 12: {
            int id = readInstrumentId("Enter instrument ID for Linear Search: ");
            if (!inputEnded) tracker.linearSearchInstrument(id);
            break;
        }
        case 13:
            tracker.showQueueFront();
            break;
        case 14:
            tracker.showLatestCycle();
            break;
        case 15:
            tracker.showSizes();
            break;
        case 16:
            tracker.sortInventory();
            break;
        case 0:
            cout << "Exiting program. Goodbye!\n";
            return 0;
        }
    }

    cout << "\nInput stream closed. Exiting safely.\n";
    return 0;
}