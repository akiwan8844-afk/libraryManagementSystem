#pragma once
#include<string>
#include "inventory.h"
using namespace std;
enum salesStatus
{
	available,
	buy,
	borrow

};
struct Customer
{
	string name;
	string nationalId;
	string phoneNumber;


};
double proccessSales(int salesStatus, Inventory* myInventory);
void getCustomerData(Customer& customer);