
#pragma once
#include <string>
#include "Models.h"

OrderNode* linearSearch(OrderNode* head, int orderID);

void viewAllTransactions(TransactionNode* head);

TransactionNode* binarySearch(TransactionNode* head, int transactionID);

void viewSpecificTransaction(TransactionNode* head, int transactionID);
