#pragma once
#include<string>

// Order structure to hold order data
struct Order {
    int orderID;
    std::string customerName;
    std::string deviceType;
    std::string issueDesc;
    std::string servicePriority;
    std::string partQuality;
    double estimatedCost;
    std::string status;
};

// OrderNode structure to create a linked list of orders
struct OrderNode {
    Order data;
    OrderNode* next;
};

// Transaction structure to hold transaction data
struct Transaction {
    int transactionID;
    Order order;
};

// TransactionNode structure to create a linked list of transactions
struct TransactionNode {
    Transaction data;
    TransactionNode* next;
};