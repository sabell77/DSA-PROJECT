#include <iostream>
#include <limits>
#include <string>
#include <iomanip>
#include "Models.h"
#include "OrderManager.h"
#include "TransactionManager.h"
#include "SearchView.h"
#include "ReportSorting.h"

using namespace std;
double calculatePrice(string device, string priority, string quality);

// Menu options
enum MenuOptions{
	EXIT = 0,
	ADD,
	SEARCH,
	VIEW_ORDERS,
	EDIT,
	DELETE,
	FINALIZE,
	VIEW_TRANSACTIONS,
	SUMMARY
};
 //device type
enum DeviceType{
	LAPTOP = 1,
	SMARTPHONE,
	TABLET
};
 //servide priority
enum ServicePriority{
	STANDARD = 1,
	EXPRESS, 
	SAME_DAY
};
 //part quality
enum PartQuality{
	OEM = 1,
	AFTERMARKET,
	REFURBISHED
};

// function declarations 
void menu();
void addOrder(OrderQueue*);
void searchOrder(OrderQueue*);
void displayOrder(OrderNode*);
void viewOrder(OrderQueue*);
void editOrder(OrderQueue*);
void deleteOrder(OrderQueue*);

// Function definitions:

// Menu of Tech Gadget Repair Shop
void menu() {
	cout << endl << "============================" << endl;
	cout << "  Tech Gadget Repair Shop" << endl;
	cout << "============================" << endl;
	cout << "1. Add order" << endl;
	cout << "2. Search order" << endl;
	cout << "3. View order" << endl;
	cout << "4. Edit order" << endl;
	cout << "5. Cancel order" << endl;
	cout << "6. Finalize order" << endl;
	cout << "7. View Transactions" << endl;
	cout << "8. Summary report" << endl;
	cout << "0. Exit" << endl << endl;
}

// Add order:
void addOrder(OrderQueue* rc) {
	// Initial Order
	Order order{};
	cout << "======Add order======" << endl;
	order.orderID = rc->getNextID();
	cout << "Order ID: " << order.orderID << endl;
	
	 // Clear the leftover Enter key
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cout << "Customer Name: ";
	getline(cin, order.customerName);

	 // Device Type
	int dcType = 0;
	do {
		cout << endl << "Device Type: " << endl;
		cout << "1.Laptop" << endl;
		cout << "2.Smartphone" << endl;
		cout << "3.Tablet" << endl;
		cout << "Select your type: ";
		cin >> dcType;
		if (cin.fail() || dcType < 1 || dcType > 3){
			cout << "Invalid input. Please enter 1, 2 or 3." << endl;
			cin.clear();
    		cin.ignore(numeric_limits<streamsize>::max(), '\n');
			dcType = 0;
		}
	} while (dcType < 1 || dcType > 3);
	switch (dcType) {
		case LAPTOP:
			order.deviceType = "Laptop";
			break;
		case SMARTPHONE:
			order.deviceType = "Smartphone";
			break;
		case TABLET:
			order.deviceType = "Tablet";
			break;
	}
	 // Clear the leftover Enter key
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	 //issue device
	cout << endl << "Issue Device: ";
	getline(cin, order.issueDesc);

	 //servie priority
	int service = 0;
	do {
		cout << endl << "Service Priority: " << endl;
		cout << "1.Standard" << endl;
		cout << "2.Express" << endl;
		cout << "3.Same-Day" << endl;
		cout << "Select your service priority: ";
		cin >> service;
		if (cin.fail() || service < 1 || service > 3){
			cout << "Invalid input. Please enter 1, 2 or 3." << endl;
			cin.clear();
    		cin.ignore(numeric_limits<streamsize>::max(), '\n');
			service = 0;
		}
	} while (service < 1 || service > 3);
	switch (service) {
		case STANDARD:
			order.servicePriority = "Standard";
			break;
		case EXPRESS:
			order.servicePriority = "Express";
			break;
		case SAME_DAY:
			order.servicePriority = "Same-Day";
			break;
	}

	 //part quality
	int qua = 0;
	do {
		cout << endl << "Part Quality:" << endl;
		cout << "1.OEM" << endl;
		cout << "2.Aftermarket" << endl;
		cout << "3.Refurbished" << endl;
		cout << "Select your part quality: ";
		cin >> qua;
		if (cin.fail() || qua < 1 || qua > 3){
			cout << "Invalid input. Please enter 1, 2 or 3." << endl;
			cin.clear();
    		cin.ignore(numeric_limits<streamsize>::max(), '\n');
			qua = 0;
		}
	} while (qua < 1 || qua > 3);
	switch (qua) {
		case OEM:
			order.partQuality = "OEM";
			break;
		case AFTERMARKET:
			order.partQuality = "Aftermarket";
			break;
		case REFURBISHED:
			order.partQuality = "Refurbished";
			break;
	}

	 //estimated cost
	order.estimatedCost = calculatePrice(
   		order.deviceType,
    	order.servicePriority,
    	order.partQuality
	);

	 //status
	order.status = "Pending";

	//add to linked list
	cout << endl << "Added successfully." << endl << endl;
	rc->enqueue(order);
}

// Search order:
void searchOrder(OrderQueue* rc) {
	cout << "======Search order======" << endl;
	int id = 0;
	do {
		cout << "Order ID: ";
		if (!(cin >> id)){
			cout << "Invalid input. Please enter a number." << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			id = 0;
		}
		else if (id <= 0) {
            cout << "Invalid Order ID. Please enter a positive number." << endl;
        }
	} while(id <= 0);
	OrderNode* tem = rc->findOrderByID(id);
	if (tem == nullptr){
		cout << "-(Not found)-" << endl;
	}
	else {
		displayOrder(tem);
	}
}

// Display order
void displayOrder(OrderNode* order){
	cout << "\n=========================================================================================================\n";
    cout << left << setw(8)  << "Ord ID"
         << setw(18) << "Customer"
         << setw(16) << "Device"
         << setw(12) << "Priority"
         << setw(14) << "Part Quality"
         << setw(12) << "Cost (RM)"
         << "Status\n";
    cout << "=========================================================================================================\n";
	cout << left << setw(8)  << order->data.orderID
		<< setw(18) << order->data.customerName
		<< setw(16) << order->data.deviceType
		<< setw(12) << order->data.servicePriority
		<< setw(14) << order->data.partQuality
		<< setw(12) << fixed << setprecision(2) << order->data.estimatedCost
		<< order->data.status << "\n";
}

// View Order:
void viewOrder(OrderQueue* rc) {
	cout << endl << "Order List:" << endl;
	rc->displayAllOrders();
	cout << endl;
}

// Edit Order:
void editOrder(OrderQueue* rc){
	cout << "======Edit order======" << endl;
	int id = 0;
    do {
        cout << "Order ID: ";
        if (!(cin >> id)) {
            cout << "Invalid input. Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            id = 0;
        }
        else if (id <= 0) {
            cout << "Invalid Order ID. Please enter a positive number." << endl;
        }
    } while (id <= 0);
	rc->editOrder(id);
}

// Delete order:
void deleteOrder(OrderQueue* rc) {
	cout << "======Cancel order======" << endl;
	int id = 0;
    do {
        cout << "Order ID: ";
        if (!(cin >> id)) {
            cout << "Invalid input. Please enter a number." << endl;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            id = 0;
        }
        else if (id <= 0) {
            cout << "Invalid Order ID. Please enter a positive number." << endl;
        }
    } while (id <= 0);
	rc->cancelOrder(id);
}

int main() {
	OrderQueue records;
	TransactionManager transactions;
	int index = 1;
	do {
		menu();
		cout << "Choose your choice:" << endl;
		cout << "-> ";
		cin >> index;
		// check index to avoid special characters and alphabet 
		if (cin.fail()) {
			cout << "Invalid input. Please enter a number." << endl;
			cin.clear();
			cin.ignore(1000, '\n');
			continue;
		}
		switch (index) {
		case ADD:
			addOrder(&records);
			break;
		case SEARCH:
			searchOrder(&records);
			break;
		case VIEW_ORDERS:
			viewOrder(&records);
			break;
		case EDIT:
			editOrder(&records);
			break;
		case DELETE:
			deleteOrder(&records);
			break;
		case FINALIZE:
			transactions.finalizeOrder(records);
			break;
		case VIEW_TRANSACTIONS:
			viewAllTransactions(transactions.getHead());
			break;
		case SUMMARY:
			summaryReportMenu(transactions);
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
	return 0;
}