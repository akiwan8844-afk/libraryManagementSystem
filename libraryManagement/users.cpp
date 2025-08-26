#include "users.h"
#include <iostream>
#include<string>
using namespace std;

void insertDummyUserData(User* owner, User* operation) {
	owner->access = UserAccess::owner;
	owner->email = "owner@mylibrary.com";
	owner->name = "ahmed";
	owner->password = "123456";

	operation->access = UserAccess::operation;
	operation->email = "operation@mylibrary.com";
	operation->name = "mohamed";
	operation->password = "123456789";
}

int login() {

	// get login data from user
	string email, password, person;
	//set the user access by default customer
	int userStatus = UserAccess::customer;

	cout << "Are you customer, owner or operation ?";
	getline(cin >> ws, person);

	if (person == "owner" || person == "operation") {

		cout << "please insert your email: ";
		getline(cin >> ws, email);

		cout << "please insert your password: ";
		getline(cin >> ws, password);

		int attempts = 3;
		while (attempts > 0) {
			//check it is owner's email
			if (email == "owner@mylibrary.com" && password == "123456") {
				userStatus = UserAccess::owner;
				return userStatus;
			}
			//check it is operation's email
			else if (email == "operation@mylibrary.com" && password == "123456789") {
				userStatus = UserAccess::operation;
				return userStatus;
			}
			else {
				attempts--;
				if (attempts > 0) {
					cout << "your password is incorrect.please, try again.you have " << attempts << "attempts left." << endl;

					cout << "please insert your email: ";
					getline(cin >> ws, email);

					cout << "please insert your password: ";
					getline(cin >> ws, password);
				}
				else {
					cout << "you entered wrong password 3 times.if you forget your password Please,reset it." << endl;
					User user;
					user.name = person;
					user.email = email;
					user.password = password;
					resetPassWord(&user);
				}
			}
		}
	}
	else {
		userStatus = UserAccess::customer;
	}

	return userStatus;
}

string resetPassWord(User* user) {

	string newPassword, confirmPassword;

	cout << "Please, Enter your new password: ";
	getline(cin >> ws, newPassword);

	cout << "Please, Confirm your new password: ";
	getline(cin >> ws, confirmPassword);

	if (newPassword == confirmPassword) {
		user->password = confirmPassword;
		cout << "Password changed successfully!" << endl;
	}
	else {
		cout << "Passwords do not match. Please try again." << endl;
	}
	return user->password;
}