#include <iostream>
#include <vector>
#include <algorithm>
#include "../include/SearchView.h"

OrderNode* linearSearch(OrderNode* head, int orderID) {
    OrderNode* current = head;

    while (current != nullptr) {
        if (current->data.orderID == orderID) {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

void viewAllTransactions(TransactionNode* head) {
    TransactionNode* current = head;

    if (current == nullptr) {
        std::cout << "No transactions found!\n";
        return;
    }

    std::cout << "\n=== ALL TRANSACTIONS ===\n";

    while (current != nullptr) {
        std::cout << "Transaction ID: "
                  << current->data.transactionID << "\n";

        std::cout << "Customer Name: "
                  << current->data.order.customerName << "\n";

        std::cout << "Device Type: "
                  << current->data.order.deviceType << "\n";

        std::cout << "Estimated Cost: RM"
                  << current->data.order.estimatedCost << "\n";

        std::cout << "Status: "
                  << current->data.order.status << "\n";

        std::cout << "------------------------\n";

        current = current->next;
    }
}


TransactionNode* binarySearch(TransactionNode* head, int transactionID) {
    std::vector<TransactionNode*> transactions;

    TransactionNode* current = head;

    while (current != nullptr) {
        transactions.push_back(current);
        current = current->next;
    }

    if (transactions.empty()) {
        return nullptr;
    }

    std::sort(transactions.begin(), transactions.end(),
        [](TransactionNode* a, TransactionNode* b) {
            return a->data.transactionID < b->data.transactionID;
        });

    int left = 0;
    int right = static_cast<int>(transactions.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (transactions[mid]->data.transactionID == transactionID) {
            return transactions[mid];
        }
        else if (transactions[mid]->data.transactionID < transactionID) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return nullptr;
}


void viewSpecificTransaction(TransactionNode* head, int transactionID) {
    TransactionNode* result = binarySearch(head, transactionID);

    if (result == nullptr) {
        std::cout << "Transaction not found!\n";
        return;
    }

    std::cout << "\n=== TRANSACTION DETAILS ===\n";

    std::cout << "Transaction ID: "
              << result->data.transactionID << "\n";

    std::cout << "Customer Name: "
              << result->data.order.customerName << "\n";

    std::cout << "Device Type: "
              << result->data.order.deviceType << "\n";

    std::cout << "Estimated Cost: RM"
              << result->data.order.estimatedCost << "\n";

    std::cout << "Status: "
              << result->data.order.status << "\n";

    std::cout << "------------------------\n";
}
