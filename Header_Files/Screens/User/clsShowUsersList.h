#pragma once
#include <iostream>
#include "../../Core/clsUser.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsUsersListScreen : protected clsScreen
{

	static void PrintUserData(clsUser User)
	{

		cout << "| " << setw(16) << left << User.Username();
		cout << "| " << setw(30) << left << User.FullName();
		cout << "| " << setw(40) << left << User.Email();
		cout << "| " << setw(20) << left << User.PhoneNumber();
		cout << "| " << setw(11) << left << User.Password();
		cout << "| " << setw(20) << left << User.Permissions();
		cout << endl;
	}

public:
	static void ShowUsersList()
	{
		vector<clsUser> Users = clsUser::GetUsersList();

		cout << setw(8) << left;
		clsScreen::DrawHeaderScreen("\t\t\tUsers List", "\t\t\t(" + to_string(Users.size()) + ") User(s)");

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
		cout << "\t";

		cout << "| " << setw(16) << left << "Username";
		cout << "| " << setw(30) << left << "User's Name";
		cout << "| " << setw(40) << left << "User's Email";
		cout << "| " << setw(20) << left << "User's Phone";
		cout << "| " << setw(11) << left << "Password";
		cout << "| " << setw(20) << left << "Permissions";
		cout << endl;

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;

		if (Users.size() == 0)
		{
			cout << "\t";

			cout << "\t\t\t\t\t\tList is Empty! there is no User available currently\n\t\t\t\t\t\tAdd Users and repeat." << endl;
		}
		else
		{
			for (clsUser &User : Users)
			{

				cout << "\t";

				PrintUserData(User);
			}
		}
		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
	}
};
