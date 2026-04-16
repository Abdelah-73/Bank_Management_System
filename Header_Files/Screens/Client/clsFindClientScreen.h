#pragma once
#include <iostream>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsFindClientScreen : protected clsScreen
{
	static void _PrintClientInfo(clsBankClient Client)
	{
		cout << "\n----------------Client Card----------------\n";
		cout << "First Name      :" << Client.FirstName() << endl;
		cout << "Last Name       :" << Client.LastName() << endl;
		cout << "Full Name       :" << Client.FullName() << endl;
		cout << "Account Number  :" << Client.AccountNumber() << endl;
		cout << "Pin Code        :" << Client.PinCode() << endl;
		cout << "Email           :" << Client.Email() << endl;
		cout << "Phone Number    :" << Client.PhoneNumber() << endl;
		cout << "Account Balance :" << Client.AccountBalance() << endl;
		cout << "-------------------------------------------\n";
	}

public:

	static void FindClient()
	{
		clsScreen::DrawHeaderScreen("\t\t  Find Client Screen");

		string AccountNumber = clsInputValidate::ReadString("Enter the account number :");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "\nAccount number is not found,choose another :";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		if(!Client.IsEmpty())
		{
			cout<<"\nClient Found :-)\n";
		}
		else
		{
			cout<<"\nClient was NOT Found :-(\n";
		}

		_PrintClientInfo(Client);

	}
};
