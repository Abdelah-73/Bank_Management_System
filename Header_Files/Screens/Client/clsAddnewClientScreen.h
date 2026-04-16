#pragma once
#include <iostream>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsAddNewClientScreen:protected clsScreen
{
    static void _PrintClientInfo(clsBankClient Client)
	{
		cout << "\n----------------Client Card----------------\n";
		cout << "First Name      :" <<Client.FirstName() << endl;
		cout << "Last Name       :" <<Client.LastName() << endl;
		cout << "Full Name       :" <<Client.FullName() << endl;
		cout << "Account Number  :" << Client.AccountNumber() << endl;
		cout << "Pin Code        :" << Client.PinCode()<< endl;
		cout << "Email           :" <<Client.Email() << endl;
		cout << "Phone Number    :" <<Client.PhoneNumber() << endl;
		cout << "Account Balance :" << Client.AccountBalance() << endl;
		cout << "-------------------------------------------\n";
	}

	static void _ReadClientInfo(clsBankClient & Client)
	{
		Client.SetFirstName(clsInputValidate::ReadString("Enter the first name :\n"));
		Client.SetLastName(clsInputValidate::ReadString("Enter the last name :\n"));
		Client.SetPinCode(clsInputValidate::ReadString("Enter the pin code :\n"));
		Client.SetEmail(clsInputValidate::ReadString("Enter the email :\n"));
		Client.SetPhone(clsInputValidate::ReadString("Enter the phone :\n"));
		cout << "Enter the account balance" << endl;
		Client.SetAccountBalance(clsInputValidate::ReadDblNumber());
	}

public:

	static void AddClient()
	{
		clsScreen::DrawHeaderScreen("\t\t  Adding Clients Screen");
		string AccountNumber = clsInputValidate::ReadString("Enter the account number :");

		while (clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "Account number already exist,choose another :";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client = clsBankClient::GetObjectWithAddNewMode(AccountNumber);

		cout << "\nAdding new Client Info " << endl;
		cout << "-----------------------" << endl;

		_ReadClientInfo(Client);

		clsBankClient::enSaveResults SaveState;
		SaveState = Client.Save();

		if (SaveState == clsBankClient::SucceedSave)
		{
			cout << "\nClient's Account Added successfully :-)" << endl;
			_PrintClientInfo(Client);
		}
		else if (SaveState == clsBankClient::FailedSaveExistObj)
		{
			cout << "Error,Account was not saved because it's already Exist :-(" << endl;
		}
		else
		{
			cout << "Error,Account was not saved because it's an Empty object :-(" << endl;
		}
	}
};
