#include"inventory.h"
#include"sales.h"
#include"users.h"
#include <iostream>


Book* searchById(string id, Inventory* myInventory) {
	for (auto& element : myInventory->myBooks) {
		if (id == element.id && element.quantity > 0) {
			cout << "The Book Name: " << element.name << endl;
			cout << "The Book Author: " << element.author << endl;
			cout << "The Book with id: " << element.id << endl;
			cout << "The Book Category: " << element.category << endl;
			return &element;
		}
		else if (id == element.id && element.quantity == 0) {
			cout << "Already Borrowed and the return date is " << element.returnDate << endl;
			return nullptr;
		}
	}
	cout << "Not Found " << endl << "Add To Wishlist" << endl;
	return nullptr;
}

vector<Book> searchBook(Inventory* myInventory) {
	//What to use to search

	int search;
	string searchString;
	double searchDouble;
	int searchInt;
	bool found = false;

	vector<Book> searchBooks;
	cout << "How to Search: name: 0,author: 1,category: 2,status: 3,quantity: 4,returnDate: 5, sellPrice: 6,borrowPriceByDay: 7 ";
	cin >> search;

	cout << "Enter the search term:";

	switch (search) {
	case searchFactor::author:
		getline(cin >> ws, searchString);
		for (auto& element : myInventory->myBooks) {
			if (searchString == element.author && element.quantity > 0) {
				found = true;
				searchBooks.push_back(element);
				cout << "The Book with id: " << element.id << endl;
				cout << "The Book Name: " << element.name << endl;
				cout << "The Book Author: " << element.author << endl;
				cout << "The Book Category: " << element.category << endl;
				break;
			}
			else if (searchString == element.author && element.quantity == 0) {
				found = true;
				cout << "Already Borrowed " << endl;
			}
		}
		break;
	case searchFactor::category:
		getline(cin >> ws, searchString);
		for (auto& element : myInventory->myBooks) {
			if (searchString == element.category && element.quantity > 0) {
				found = true;
				searchBooks.push_back(element);
				cout << "The Book with id: " << element.id << endl;
				cout << "The Book Name: " << element.name << endl;
				cout << "The Book Author: " << element.author << endl;
				cout << "The Book Category: " << element.category << endl;
				break;
			}
			else if (searchString == element.category && element.quantity == 0) {
				found = true;
				cout << "Already Borrowed " << endl;
			}
		}
		break;
	case searchFactor::name:
		getline(cin >> ws, searchString);
		for (auto& element : myInventory->myBooks) {
			if (searchString == element.name && element.quantity > 0) {
				found = true;
				searchBooks.push_back(element);
				cout << "The Book with id: " << element.id << endl;
				cout << "The Book Name: " << element.name << endl;
				cout << "The Book Author: " << element.author << endl;
				cout << "The Book Category: " << element.category << endl;
				break;
			}
			else if (searchString == element.name && element.quantity == 0) {
				found = true;
				cout << "Already Borrowed " << endl;
			}
		}
		break;
	case searchFactor::status:
		cin >> searchInt;
		for (auto& element : myInventory->myBooks) {
			if (searchInt == element.status && element.quantity > 0) {
				found = true;
				searchBooks.push_back(element);
				cout << "The Book with id: " << element.id << endl;
				cout << "The Book Name: " << element.name << endl;
				cout << "The Book Author: " << element.author << endl;
				cout << "The Book Category: " << element.category << endl;
				break;
			}
			else if (searchInt == element.status && element.quantity == 0) {
				found = true;
				cout << "Already Borrowed " << endl;
			}
		}
		break;
	case searchFactor::sellPrice:
		cin >> searchDouble;
		for (auto& element : myInventory->myBooks) {
			if (searchDouble == element.sellPrice && element.quantity > 0) {
				found = true;
				searchBooks.push_back(element);
				cout << "The Book with id: " << element.id << endl;
				cout << "The Book Name: " << element.name << endl;
				cout << "The Book Author: " << element.author << endl;
				cout << "The Book Category: " << element.category << endl;
				break;
			}
			else if (searchDouble == element.sellPrice && element.quantity == 0) {
				found = true;
				cout << "Already Borrowed " << endl;
			}
		}
		break;
	default:
		cout << "wrong input";
	}
	if (!found) {
		cout << "not found" << endl;
	}

	return searchBooks;

}

vector<Book> getListOfInventory(Inventory* myInventory) {
	//check credentials if owner or operation or customer
	int userStatus = login();
	vector<Book> searchBooks;
	// if owner -> he can access
	if (userStatus == UserAccess::owner) {
		searchBooks = myInventory->myBooks;
	}
	//if operation or customer -> no access 
	else {
		cout << " You have no access " << endl;
	}
	return searchBooks;
}

vector<Book> getListOfBorrowedItem(Inventory* myInventory) {
	vector<Book> borrowedBooks;
	//check credentials if owner or operation or customer
	int userStatus = login();

	// if owner or operation -> they can access
	if (userStatus == UserAccess::owner || userStatus == UserAccess::operation) {
		for (auto& ele : myInventory->myBooks) {
			if (ele.status == BookStatus::borrowed) {
				borrowedBooks.push_back(ele);
			}
		}
	}//if customer -> no access 
	else {
		cout << " You have no access " << endl;
	}
	return borrowedBooks;
}

double inventoryTotalQuantity(Inventory* myInventory) {
	myInventory->totalQuantity = 0;
	//check credentials if owner or operation or customer
	int userStatus = login();

	// if owner -> he can access
	if (userStatus == UserAccess::owner) {
		for (auto& ele : myInventory->myBooks) {
			myInventory->totalQuantity += ele.quantity;
		}
		return myInventory->totalQuantity;
	}
	//if operation or customer -> no access 
	else {
		cout << " You have no access " << endl;
		return -1;
	}
}

double inventoryTotalPrice(Inventory* myInventory) {
	myInventory->totalPrice = 0;
	//check credentials if owner or operation or customer
	int userStatus = login();

	// if owner -> he can access
	if (userStatus == UserAccess::owner) {
		for (auto& ele : myInventory->myBooks) {
			myInventory->totalPrice += (ele.quantity * ele.sellPrice);
		}
		return myInventory->totalPrice;
	}
	//if operation or customer -> no access 
	else {
		cout << " You have no access " << endl;
		return -1;
	}

}

void addItem(Inventory* myInventory) {
	Book newBook;
	int userStatus = login();

	if (userStatus == UserAccess::owner) {
		cout << "Please enter the book ID: ";
		cin >> newBook.id;

		cout << "Enter book name: ";
		getline(cin >> ws, newBook.name);

		cout << "Enter Author: ";
		getline(cin >> ws, newBook.author);

		cout << "Enter Category: ";
		getline(cin >> ws, newBook.category);

		cout << "Enter Quantity: ";
		cin >> newBook.quantity;

		cout << "Enter Sell Price: ";
		cin >> newBook.sellPrice;

		cout << "Enter Borrow Price per Day: ";
		cin >> newBook.borrowPriceByDay;

		newBook.status = BookStatus::exists;
		newBook.returnDate = 0;

		myInventory->myBooks.push_back(newBook);

		cout << "Book added successfully!\n";
	}
	else {
		cout << " You have no access " << endl;
	}
}