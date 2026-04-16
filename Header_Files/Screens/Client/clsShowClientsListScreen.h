#pragma once
#include <iostream>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsClientsListScreen : protected clsScreen
{

	static void PrintClientData(clsBankClient Client)
	{

		cout << "| " << setw(16) << left << Client.AccountNumber();
		cout << "| " << setw(30) << left << Client.FullName();
		cout << "| " << setw(40) << left << Client.Email();
		cout << "| " << setw(20) << left << Client.PhoneNumber();
		cout << "| " << setw(11) << left << Client.PinCode();
		cout << "| " << setw(20) << left << Client.AccountBalance();
		cout << endl;
	}

public:
	static void ShowClientsList()
	{
		vector<clsBankClient> Clients = clsBankClient::GetClientsList();

		cout << setw(8) << left;
		clsScreen::DrawHeaderScreen("\t\t\tClients List", "\t\t\t(" + to_string(Clients.size()) + ") Client(s)");

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
		cout << "\t";

		cout << "| " << setw(16) << left << "AccountNumber";
		cout << "| " << setw(30) << left << "Client's Name";
		cout << "| " << setw(40) << left << "Client's Email";
		cout << "| " << setw(20) << left << "Client's Phone";
		cout << "| " << setw(11) << left << "Pin Code";
		cout << "| " << setw(20) << left << "Account Balance";
		cout << endl;

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;

		if (Clients.size() == 0)
		{
			cout << "\t";

			cout << "\t\t\t\t\t\tList is Empty! there is no client available currently\n\t\t\t\t\t\tAdd Clients and repeat." << endl;
		}
		else
		{
			for (clsBankClient &Client : Clients)
			{

				cout << "\t";

				PrintClientData(Client);
			}
		}
		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
	}
};
