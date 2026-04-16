#pragma once
#include <iostream>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsWithdrawScreen : protected clsScreen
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

	static string _ReadAccountNumber(string message = "")
	{
		return clsInputValidate::ReadString(message);
	}

public:

	static void WithdrawScreen()
	{
		clsScreen::DrawHeaderScreen("\t\t    Withdraw Screen");

		string AccountNumber = _ReadAccountNumber("Enter the account number :");

		while (!clsBankClient::IsClientExist(AccountNumber))
		{
			cout << "Account number is not found,choose another :";
			AccountNumber = _ReadAccountNumber();
		}


		clsBankClient Client = clsBankClient::Find(AccountNumber);
		_PrintClientInfo(Client);

		cout << "\n\nEnter the amount you want to Withdraw :";
		double Amount = clsInputValidate::ReadDblNumber();

		char AskToWithdraw = 'n';
		cout << "\nAre you sure to porform this transaction ?";
		cin >> AskToWithdraw;

		if (tolower(AskToWithdraw) == 'y')
		{
			if(Client.WithDraw(Amount))
           {
			cout<<"\nSuccessfull withdrawing :-)"<<endl;
			cout<<"New Balance = "<<Client.AccountBalance()<<endl;
		   }
		   else
		   {
             cout<<"\nInsufficient Amount !"<<endl;
			 cout<<"Amount = "<<Amount<<endl;
			 cout<<"Client's Balance = "<<Client.AccountBalance()<<endl;

		   }
		}
		else
		{
			cout<<"\nOperation was canceled!\n";
		}

	}
};
