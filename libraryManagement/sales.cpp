#include"sales.h"
#include"users.h"
#include <iostream>
#include<string>
double proccessSales(int salesStatus, Inventory* myInventory) {
	int Period;
	string id;
	double totalPrice;
	Customer customer;
	Book* BookSale = nullptr;
	//check credentials if owner or operation or customer
	int userStatus = login();

	// if opertion or owner
	if (userStatus == UserAccess::operation || userStatus == UserAccess::owner) {
		//borrow or buy?
		cout << "what do you need (buy or borrow) ? (buy enter 0 , borrow enter 1)";
		cin >> salesStatus;

		cout << "please enter id : ";
		cin >> id;
		// borrow
		if (salesStatus) {
			//a.searchBookById	b.Book Quantity--; 	c.Get period d.Calculate total price e.Get customer data f.Store the return date

			BookSale = searchById(id, myInventory);

			BookSale->status = salesStatus::borrow;

			--BookSale->quantity;

			cout << "please enter the period by day: ";
			cin >> Period;
			BookSale->returnDate = Period;

			totalPrice = BookSale->borrowPriceByDay * Period;
			cout << " total price : " << totalPrice << endl;

			getCustomerData(customer);

			return Period;

		}
		//buy
		else {
			BookSale = searchById(id, myInventory);

			BookSale->status = salesStatus::buy;

			--BookSale->quantity;

			getCustomerData(customer);

			return BookSale->sellPrice;

		}
	}
	//if customer
	else {
		cout << "You have no access " << endl;
		return -1;
	}

}

void getCustomerData(Customer& customer) {
	cout << "Please, Enter your name: ";
	getline(cin >> ws, customer.name);

	cout << "Please, Enter your phone number: ";
	getline(cin >> ws, customer.phoneNumber);

	cout << "Please, Enter your ID: ";
	getline(cin >> ws, customer.nationalId);
}