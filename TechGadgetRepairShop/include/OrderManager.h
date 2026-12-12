#pragma once
<<<<<<< Updated upstream

#include <string>
#include "Models.h"
=======
using namespace std; 
// declaration:
double calculatePrice(string device, string priority, string quality);
>>>>>>> Stashed changes

class OrderQueue {
private:
    OrderNode* front;
    OrderNode* rear;
    int nextOrderID;

public:
    OrderQueue();
    ~OrderQueue();

<<<<<<< Updated upstream
    // Prevent shallow copies of raw linked-list pointers (avoids double-free crashes)
    OrderQueue(const OrderQueue&) = delete;
    OrderQueue& operator=(const OrderQueue&) = delete;

    // Queue utility & accessors (for SearchView, TransactionManager & ReportSorting)
    int getNextID();
    bool isEmpty() const;
    int getCount() const;
    OrderNode* getFront() const;
    OrderNode* findOrderByID(int id) const;
    bool removeOrderNode(int id, Order& removedOrder);

    // Core order operations (Add, View, Edit, Cancel)
    void enqueue(Order newOrder);
    void displayAllOrders() const;
    void displaySingleOrder(const Order& order) const;
    bool editOrder(int id);
    bool cancelOrder(int id);
};
=======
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
>>>>>>> Stashed changes
