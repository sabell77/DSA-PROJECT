#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// Forward declarations from Models.cpp
struct Order;
struct OrderNode;
double calculatePrice(string device, string priority, string quality);

class OrderQueue {
private:
    OrderNode* front;
    OrderNode* rear;
    int nextOrderID;

public:
    OrderQueue();
    ~OrderQueue();

    // Queue utility & accessors (also used by Member 3 & Member 4)
    int getNextID();
    bool isEmpty();
    OrderNode* getFront();
    OrderNode* findOrderByID(int id);
    bool removeOrderNode(int id, Order& removedOrder);

    // Member 2 Core Features: Add, View, Edit, Cancel
    void enqueue(Order newOrder);
    void displayAllOrders();
    bool editOrder(int id);
    bool cancelOrder(int id);
};

// ==========================================
// CONSTRUCTOR & DESTRUCTOR
// ==========================================

OrderQueue::OrderQueue() : front(nullptr), rear(nullptr), nextOrderID(1001) {}

OrderQueue::~OrderQueue() {
    while (front != nullptr) {
        OrderNode* temp = front;
        front = front->next;
        delete temp;
    }
}

// ==========================================
// UTILITY & HELPER METHODS
// ==========================================

int OrderQueue::getNextID() {
    return nextOrderID++;
}

bool OrderQueue::isEmpty() {
    return front == nullptr;
}

OrderNode* OrderQueue::getFront() {
    return front;
}

// Internal traversal helper to locate a node by Order ID
OrderNode* OrderQueue::findOrderByID(int id) {
    OrderNode* curr = front;
    while (curr != nullptr) {
        if (curr->data.orderID == id) {
            return curr;
        }
        curr = curr->next;
    }
    return nullptr;
}

// Removes a specific node from the queue and passes its data out (used when finalizing)
bool OrderQueue::removeOrderNode(int id, Order& removedOrder) {
    if (isEmpty()) {
        return false;
    }

    OrderNode* curr = front;
    OrderNode* prev = nullptr;

    while (curr != nullptr && curr->data.orderID != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        return false;
    }

    removedOrder = curr->data;

    if (prev == nullptr) {
        front = curr->next;
        if (front == nullptr) {
            rear = nullptr;
        }
    } else {
        prev->next = curr->next;
        if (curr == rear) {
            rear = prev;
        }
    }

    delete curr;
    return true;
}

// ==========================================
// MEMBER 2 CORE OPERATIONS
// ==========================================

// 1. Add New Order (Enqueue to rear of linked-list queue)
void OrderQueue::enqueue(Order newOrder) {
    OrderNode* newNode = new OrderNode{newOrder, nullptr};
    if (rear == nullptr) {
        front = rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
}

// 2. Display All Orders in Queue
void OrderQueue::displayAllOrders() {
    if (isEmpty()) {
        cout << "\n[!] No orders currently in the queue.\n";
        return;
    }

    cout << "\n=========================================================================================================\n";
    cout << left << setw(8)  << "Ord ID"
         << setw(18) << "Customer"
         << setw(16) << "Device"
         << setw(12) << "Priority"
         << setw(14) << "Part Quality"
         << setw(12) << "Cost (RM)"
         << "Status\n";
    cout << "=========================================================================================================\n";

    OrderNode* curr = front;
    while (curr != nullptr) {
        cout << left << setw(8)  << curr->data.orderID
             << setw(18) << curr->data.customerName
             << setw(16) << curr->data.deviceType
             << setw(12) << curr->data.servicePriority
             << setw(14) << curr->data.partQuality
             << setw(12) << fixed << setprecision(2) << curr->data.estimatedCost
             << curr->data.status << "\n";
        curr = curr->next;
    }
    cout << "=========================================================================================================\n";
}

// 3. Edit Existing Order (Restricted to "Pending" status only)
bool OrderQueue::editOrder(int id) {
    OrderNode* target = findOrderByID(id);
    if (target == nullptr) {
        cout << "\n[!] Order ID " << id << " not found.\n";
        return false;
    }

    if (target->data.status != "Pending") {
        cout << "\n[!] Edit denied. Only orders with 'Pending' status can be edited.\n";
        return false;
    }

    cout << "\n--- Editing Order #" << id << " (Customer: " << target->data.customerName << ") ---\n";

    // Update Service Priority
    int pChoice;
    cout << "Select New Service Priority:\n"
         << "  1. Standard (+RM0)\n"
         << "  2. Express (+RM50)\n"
         << "  3. Same-Day (+RM100)\n"
         << "Choice: ";
    cin >> pChoice;
    if (pChoice == 1) target->data.servicePriority = "Standard";
    else if (pChoice == 2) target->data.servicePriority = "Express";
    else if (pChoice == 3) target->data.servicePriority = "Same-Day";
    else cout << "[!] Invalid choice, keeping previous priority (" << target->data.servicePriority << ").\n";

    // Update Part Quality
    int qChoice;
    cout << "Select New Part Quality:\n"
         << "  1. OEM (+RM80)\n"
         << "  2. Aftermarket (+RM0)\n"
         << "  3. Refurbished (+RM30)\n"
         << "Choice: ";
    cin >> qChoice;
    if (qChoice == 1) target->data.partQuality = "OEM";
    else if (qChoice == 2) target->data.partQuality = "Aftermarket";
    else if (qChoice == 3) target->data.partQuality = "Refurbished";
    else cout << "[!] Invalid choice, keeping previous part quality (" << target->data.partQuality << ").\n";

    // Update Issue Description
    cin.ignore();
    cout << "Enter Updated Issue Description: ";
    getline(cin, target->data.issueDesc);

    // Recalculate estimated cost automatically
    target->data.estimatedCost = calculatePrice(
        target->data.deviceType,
        target->data.servicePriority,
        target->data.partQuality
    );

    cout << "\n[+] Order #" << id << " updated successfully! New Estimated Cost: RM "
         << fixed << setprecision(2) << target->data.estimatedCost << "\n";
    return true;
}

// 4. Cancel / Delete Pending Order (Restricted to "Pending" status only)
bool OrderQueue::cancelOrder(int id) {
    if (isEmpty()) {
        cout << "\n[!] Queue is empty. Nothing to cancel.\n";
        return false;
    }

    OrderNode* curr = front;
    OrderNode* prev = nullptr;

    while (curr != nullptr && curr->data.orderID != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "\n[!] Order ID " << id << " not found.\n";
        return false;
    }

    if (curr->data.status != "Pending") {
        cout << "\n[!] Cancellation denied. Only orders with 'Pending' status can be cancelled.\n";
        return false;
    }

    // Relink pointers and free memory
    if (prev == nullptr) {
        front = curr->next;
        if (front == nullptr) {
            rear = nullptr;
        }
    } else {
        prev->next = curr->next;
        if (curr == rear) {
            rear = prev;
        }
    }

    delete curr;
    cout << "\n[+] Order #" << id << " has been cancelled and removed from the queue.\n";
    return true;
}