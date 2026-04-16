#pragma once
#include <iostream>
#include "../../Core/clsUser.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsDeleteUserScreen : protected clsScreen
{
	 static void _PrintUserInfo(clsUser User)
	{
		cout << "\n----------------User Card----------------\n";
		cout << "First Name      :" <<User.FirstName() << endl;
		cout << "Last Name       :" <<User.LastName() << endl;
		cout << "Full Name       :" <<User.FullName() << endl;
		cout << "Username        :" << User.Username() << endl;
		cout << "Password        :" << User.Password()<< endl;
		cout << "Email           :" <<User.Email() << endl;
		cout << "Phone Number    :" <<User.PhoneNumber() << endl;
		cout << "Permissions     :" << User.Permissions() << endl;
		cout << "-----------------------------------------\n";
	}

public:

	static bool DeleteUser()
	{
		clsScreen::DrawHeaderScreen("\t\t  Deleting User Screen");

		string Username = clsInputValidate::ReadString("Enter the Username :");

		while (!clsUser::IsUserExist(Username))
		{
			cout << "Username is not found,choose another :";
			Username = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(Username);

		_PrintUserInfo(User);
		char AskToDelete = 'n';
		cout << "\nAre you sure you want to delete this user?";
		cin >> AskToDelete;

		if (tolower(AskToDelete) == 'y')
		{
			if (User.Delete())
			{
				cout << "\nUser With Username (" << Username << ") Deleted Successfuly." << endl;
				cout << endl;
				_PrintUserInfo(User);
				return true;
			}
			else
			{
				cout<<"\nError,User was not deleted because it's not found!"<<endl;
			}
		}

		return false;
	}
};
