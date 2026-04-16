#pragma once
#include <iostream>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
#include "../../Global.h"
using namespace std;

class clsTransferScreen : protected clsScreen
{
	static void _PrintClientInfo(clsBankClient Client)
	{
		cout << "\n----------------Client Card----------------\n";
		cout << "Full Name       :" << Client.FullName() << endl;
		cout << "Account Number  :" << Client.AccountNumber() << endl;
		cout << "Account Balance :" << Client.AccountBalance() << endl;
		cout << "-------------------------------------------\n";
	}

	static string _ReadAccountNumber(string message = "")
	{
		string AccountNumber = clsInputValidate::ReadString(message);
		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "Account number is not found,choose another :";
			AccountNumber = clsInputValidate::ReadString();
		}
		return AccountNumber;
	}



public:
	static void TransferScreen()
	{
		clsScreen::DrawHeaderScreen("\t\t     Transfer Screen");

		clsBankClient FromClient = clsBankClient::Find(_ReadAccountNumber("Enter the account number to transfer from:"));
		_PrintClientInfo(FromClient);

		clsBankClient ToClient = clsBankClient::Find(_ReadAccountNumber("\nEnter the account number to transfer to:"));
		_PrintClientInfo(ToClient);

		cout << "\n\nEnter the amount you want to transfer :";
		double Amount = clsInputValidate::ReadDblNumberBetween(0, FromClient.AccountBalance(), "\nAmount exceeds the available balance,Enter Another: ");

		char AskToTransfer = 'n';
		cout << "\nAre you sure to porform this transaction ?";
		cin >> AskToTransfer;

		if (tolower(AskToTransfer) == 'y')
		{
			if (FromClient.Transfer(Amount, ToClient,CurrentUser.Username()))
			{
				cout << "\nTransfer Succeed :-)" << endl;
			}
			else
			{
				cout << "\nTransfer Failed :-)" << endl;
			}

			_PrintClientInfo(FromClient);
			cout << endl;
			_PrintClientInfo(ToClient);
		}
		else
		{
			cout << "\nOperation was canceled!\n";
		}
	}


};
