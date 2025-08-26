#include <iostream>
#include<vector>
#include "inventory.h"
#include "sales.h"
#include "users.h"
using namespace std;
int main() {
	Inventory myInventory;
	Book book1 = { "111111111","book1","ahmed","programming",BookStatus::borrowed,5,-1,500,20 };
	Book book2 = { "222222222","book2","mohamed","sport",BookStatus::exists,0,-1,600,30 };
	Book book3 = { "333333333","book3","ali","health",BookStatus::exists,9,-1,300,10 };
	Book book4 = { "444444444","book4","asmaa","business",BookStatus::borrowed,2,-1,200,15 };
	Book book5 = { "555555555","book5","shahd","social media",BookStatus::exists,10,-1,100,10 };

	myInventory.myBooks.push_back(book1);
	myInventory.myBooks.push_back(book2);
	myInventory.myBooks.push_back(book3);
	myInventory.myBooks.push_back(book4);
	myInventory.myBooks.push_back(book5);

	User owner, operation;
	int activeUser = UserAccess::customer;

	insertDummyUserData(&owner, &operation);
	activeUser = login();

	int funNum, numOfOperations;
	double period, totalQuantity, totalPrice;
	vector<Book> vecResult;
	Book* ptrResult = nullptr;
	string id;
	Customer customer;

	if (activeUser == UserAccess::owner || activeUser == UserAccess::operation) {
		cout << "How many operation you will do ? ";
		cin >> numOfOperations;

		cout << "list of borrowed items (enter 0)" << endl;
		cout << "search by id (enter 1)" << endl;
		cout << "search by Name, Author, Category, Price Range or PageCount  (enter 2)" << endl;
		cout << "process sales (enter 3)" << endl;
		cout << "get customer data (enter 4)" << endl;
		if (activeUser == UserAccess::owner && activeUser != UserAccess::operation) {
			cout << "list of all items (enter 5)" << endl;
			cout << "add items (enter 6)" << endl;
			cout << "show inventory quantity (enter 7)" << endl;
			cout << "show inventory price (enter 8)" << endl;
		}

		while (numOfOperations > 0) {
			cout << "Choose function number: ";
			cin >> funNum;
			switch (funNum) {
			case 0:
				vecResult = getListOfBorrowedItem(&myInventory);
				for (auto& ele : vecResult) {
					cout << "name: " << ele.name << ", id: " << ele.id << ", author: " << ele.author << endl;
					cout << ", category: " << ele.category << ", quantity: " << ele.quantity << ", borrow price by day: " << ele.borrowPriceByDay << endl;
					cout << ", sell price: " << ele.sellPrice << ", status: " << ele.status << ", return date: " << ele.returnDate << endl;
				}
				--numOfOperations;
				break;
			case 1:
				cout << "please enter id :";
				getline(cin >> ws, id);

				ptrResult = searchById(id, &myInventory);
				--numOfOperations;
				break;
			case 2:
				vecResult = searchBook(&myInventory);
				--numOfOperations;
				break;
			case 3:
				period = proccessSales(salesStatus::available, &myInventory);
				--numOfOperations;
				break;
			case 4:
				getCustomerData(customer);
				--numOfOperations;
				break;
			case 5:
				vecResult = getListOfInventory(&myInventory);
				for (auto& ele : vecResult) {
					cout << "name: " << ele.name << ", id: " << ele.id << ", author: " << ele.author << endl;
					cout << ", category: " << ele.category << ", quantity: " << ele.quantity << ", borrow price by day: " << ele.borrowPriceByDay << endl;
					cout << ", sell price: " << ele.sellPrice << ", status: " << ele.status << ", return date: " << ele.returnDate << endl;
				}
				--numOfOperations;
				break;
			case 6:
				addItem(&myInventory);
				--numOfOperations;
				break;
			case 7:
				totalQuantity = inventoryTotalQuantity(&myInventory);
				cout << "total quantity : " << totalQuantity << endl;
				--numOfOperations;
				break;
			case 8:
				totalPrice = inventoryTotalPrice(&myInventory);
				cout << "total price : " << totalPrice << endl;
				--numOfOperations;
				break;
			default:
				cout << "Invalid Input " << endl;
				--numOfOperations;
				break;
			}
		}
	}
	else {
		cout << "search by Name, Author, Category, Price Range or PageCount  (enter 0)" << endl;
		cout << "search by id (enter 1) " << endl;
		cin >> funNum;

		if (funNum) {
			cout << "please enter id :";
			getline(cin >> ws, id);

			searchById(id, &myInventory);

		}
		else {
			searchBook(&myInventory);

		}
	}




	return 0;
}






// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
