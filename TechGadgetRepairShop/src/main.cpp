#include <iostream>
#include <limits>
#include "Models.h"
#include "OrderManager.h"
#include "TransactionManager.h"
#include "SearchView.h"
#include "ReportSorting.h"

using namespace std;

// Menu options
enum MenuOptions{
	EXIT = 0,
	ADD,
	SEARCH,
	VIEW,
	DELETE
};

// function declarations 
void menu();
void addOrder();
void searchOrder();
void viewOrder();
void deleteOrder();

// Function definitions:

// Menu of Tech Gadget Repair Shop
void menu() {
	cout << "============================" << endl;
	cout << "  Tech Gadget Repair Shop" << endl;
	cout << "============================" << endl;
	cout << "Choose your choice:" << endl;
	cout << "1. Add order" << endl;
	cout << "2. Search order" << endl;
	cout << "3. View transactions" << endl;
	cout << "4. Cancel order" << endl;
	cout << "0. Exit" << endl;
	int index = 1;
	do {
		cout << "-> ";
		cin >> index;
		// check index to avoid special characters and alphabet 
		if (cin.fail()) {
			cout << "Invalid input. Please enter a number." << endl;
			index = 1;
			cin.clear();
			cin.ignore(1000, '\n');
			continue;
		}
		switch (index) {
		case ADD:
			addOrder();
			break;
		case SEARCH:
			searchOrder();
			break;
		case VIEW:
			viewOrder();
			break;
		case DELETE:
			deleteOrder();
			break;
		case EXIT:
			cout << "Thank you for using the Tech Gadget Repair Shop system." << endl;
			cout << "    We look forward to serving you again! \\(^v^)/" << endl;
			break;
		default:
			cout << "Error index, Please try again!" << endl;
			break;
		}
		cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
	} while (index != EXIT);
}

// Add order:
void addOrder() {
	cout << "=====Add order=====" << endl;
}

// Search order:
void searchOrder() {
	cout << "=====Search order=====" << endl;
}

// View Order:
void viewOrder() {
	cout << "=====View Order=====" << endl;
}

// Delete order:
void deleteOrder() {
	cout << "=====Delete order=====" << endl;
}

//temporary test
void test() {
	menu();
}
int main() {
	test();
	return 0;
}