
#pragma once
#include <string>
#include "Models.h"

void viewAllTransactions(TransactionNode* head);

TransactionNode* binarySearch(TransactionNode* head, int transactionID);

void viewSpecificTransaction(TransactionNode* head, int transactionID);
