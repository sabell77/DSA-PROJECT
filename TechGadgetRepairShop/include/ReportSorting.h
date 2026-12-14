#pragma once

#ifndef REPORTSORTING_H
#define REPORTSORTING_H

#include "TransactionManager.h"

void displaySummarySortedByDeviceType(const TransactionManager& txManager);
void displaySummarySortedByTotalIncome(const TransactionManager& txManager);
void summaryReportMenu(const TransactionManager& txManager);

#endif
