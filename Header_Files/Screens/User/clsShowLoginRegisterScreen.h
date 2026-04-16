#pragma once
#include <iostream>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
#include "../../Lib/clsString.h"

using namespace std;

class clsLoginRegisterScreen : protected clsScreen
{

	static void PrintLogInRegisterLineData(vector<string> LoginLine)
	{

		cout << "| " << setw(40) << left << LoginLine[0];
		cout << "| " << setw(30) << left << LoginLine[1];
		cout << "| " << setw(40) << left << clsUtil::DecryptText(LoginLine[2],2);
		cout << "| " << setw(20) << left << LoginLine[3];
		cout << endl;
	}

public:

	static void ShowLoginRegister()
	{
		vector<string> Logins = clsUser::GetLoginRegister();

		cout << setw(8) << left;
		clsScreen::DrawHeaderScreen("\t\t     Login Register");

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
		cout << "\t";

		cout << "| " << setw(40) << left << "Date-Time";
		cout << "| " << setw(30) << left << "Username";
		cout << "| " << setw(40) << left << "Password";
		cout << "| " << setw(20) << left << "Permissions";
		cout << endl;

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;

			for (string &LoginLine : Logins)
			{


				cout << "\t";

				PrintLogInRegisterLineData(clsString::Split(LoginLine,"#//#"));
			}

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
	}
};
