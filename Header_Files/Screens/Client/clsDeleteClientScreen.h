#pragma once
#include <iostream>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsDeleteClientScreen : protected clsScreen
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

	static bool DeleteClient()
	{
		clsScreen::DrawHeaderScreen("\t\t  Deleting Client Screen");

		string AccountNumber = clsInputValidate::ReadString("Enter the account number :");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "Account number is not found,choose another :";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::Find(AccountNumber);

		_PrintClientInfo(Client);
		char AskToDelete = 'n';
		cout << "\nAre you sure you want to delete this client?";
		cin >> AskToDelete;

		if (tolower(AskToDelete) == 'y')
		{
			if (Client.Delete())
			{
				cout << "\nClient With Account Number (" << AccountNumber << ") Deleted Successfuly." << endl;
				cout << endl;
				_PrintClientInfo(Client);
				return true;
			}
			else
			{
				cout<<"\nError,Client was not deleted because it's not found!"<<endl;
			}
		}

		return false;
	}
};
