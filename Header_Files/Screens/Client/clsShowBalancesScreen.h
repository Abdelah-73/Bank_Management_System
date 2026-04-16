#pragma once
#include <iostream>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsUtil.h"
using namespace std;

class clsShowbalancesScreen : protected clsScreen
{
	static void _PrintClientBalance(clsBankClient Client)
	{
		cout << "| " << setw(20) << left << Client.AccountNumber();
		cout << "| " << setw(45) << left << Client.FullName();
		cout << "| " << setw(20) << left << Client.AccountBalance();
		cout << endl;
	}

public:

	static void ShowClientsBalances()
	{
		vector<clsBankClient> Clients = clsBankClient::GetClientsList();
		double TotalBalance = clsBankClient::CalculateTotalBalance(Clients);

		clsScreen::DrawHeaderScreen("\t\t\tBalances Screen", "\t\t\t("+to_string(Clients.size())+ ") Client(s)");

		cout << "\t\t_______________________________________________________________________________________________________________\n"
			 << endl;
		cout <<"\t\t";
		cout << "| " << setw(20) << left << "Account Number";
		cout << "| " << setw(45) << left << "Client Name";
		cout << "| " << setw(20) << left << "Account Balance";
		cout << endl;
		cout << "\t\t_______________________________________________________________________________________________________________\n"
			 << endl;

		if (Clients.size() == 0)
		{
			cout << "\t\t";

			cout << "\t\t\t\t\t\tList is Empty! there is no client available currently\n\t\t\t\t\t\tAdd Clients and repeat." << endl;
		}
		else
		{
			for (clsBankClient &Client : Clients)
			{
				cout << "\t\t";

				_PrintClientBalance(Client);
			}
		}
		cout << "\t\t_______________________________________________________________________________________________________________\n"
			 << endl;
		cout << "\t\t\t\t\t\t\tTotal Balance = " << TotalBalance << endl
			 << endl;
		cout << "\t\t\t\t\t\t\t( " << clsUtil::NumberToText(TotalBalance) << " )\n"
			 << endl;
	}
};
