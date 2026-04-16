#pragma once
#include <iostream>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
#include "../../Lib/clsString.h"

using namespace std;

class clsTransferLogScreen : protected clsScreen
{

	static void PrintTransferLogLineData(vector<string> TransferLogLine)
	{

		cout << "| " << setw(40) << left << TransferLogLine[0];
		cout << "| " << setw(15) << left << TransferLogLine[1];
		cout << "| " << setw(15) << left << TransferLogLine[2];
		cout << "| " << setw(15) << left << TransferLogLine[3];
		cout << "| " << setw(15) << left << TransferLogLine[4];
		cout << "| " << setw(15) << left << TransferLogLine[5];
		cout << "| " << setw(15) << left << TransferLogLine[6];

		cout << endl;
	}

public:
	static void ShowTransferLogregister()
	{
		vector<string> TransfersLog = clsBankClient::GetTransfersLog();

		cout << setw(8) << left;
		clsScreen::DrawHeaderScreen("\t\t     Transfers Log Screen");

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
		cout << "\t";

		cout << "| " << setw(40) << left << "Date-Time";
		cout << "| " << setw(15) << left << "s.Acct";
		cout << "| " << setw(15) << left << "d.Acct";
		cout << "| " << setw(15) << left << "Amount";
		cout << "| " << setw(15) << left << "s.Balance";
		cout << "| " << setw(15) << left << "d.Balance";
		cout << "| " << setw(15) << left << "User";

		cout << endl;

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;

		for (string &TransferLogLine : TransfersLog)
		{

			cout << "\t";

			PrintTransferLogLineData(clsString::Split(TransferLogLine, "#//#"));
		}

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
	}
};
