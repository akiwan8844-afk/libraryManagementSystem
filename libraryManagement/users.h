#pragma once
#include <string>
using namespace std;

enum UserAccess
{
	customer,
	owner,
	operation

};

struct User
{
	string name = "customer";
	string email;
	string password;
	int access = 0;
};

void insertDummyUserData(User* owner, User* operation);



int login();
string resetPassWord(User* user);