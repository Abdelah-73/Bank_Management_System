#pragma once
#include <iostream>
#include "../../Core/clsUser.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsFindUserScreen : protected clsScreen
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

	static void FindUser()
	{
		clsScreen::DrawHeaderScreen("\t\t  Find User Screen");

		string Username = clsInputValidate::ReadString("Enter the Username :");

		while (!clsUser::IsUserExist(Username))
		{
			cout << "\nUsername is not found,choose another :";
			Username = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(Username);

		if(!User.IsEmpty())
		{
			cout<<"\nUser Found :-)\n";
		}
		else
		{
			cout<<"\nUser was NOT Found :-(\n";
		}

		_PrintUserInfo(User);

	}
};
