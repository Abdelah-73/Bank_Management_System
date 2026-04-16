#pragma once
#include <iostream>
#include "../../Core/clsUser.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsUpdateUserScreen : protected clsScreen
{

	static short _CalculatePermission()
    {
        short Permission = 0;

        char AskToGiveAccess = 'n';
        cout << "\nDo you want To Give This User Full Access?(Y/N)";
        cin >> AskToGiveAccess;

        if (toupper(AskToGiveAccess) == 'Y')
            Permission = clsUser::enALL;
        else
        {
            cout << "\nDo you want to give access to :" << endl;

            cout << "\nShow Client List ?(Y/N)";
            cin >> AskToGiveAccess;
            if (toupper(AskToGiveAccess) == 'Y')
                Permission += clsUser::enShowClientList;

            cout << "\nAdd New Client ?(Y/N)";
            cin >> AskToGiveAccess;
            if (toupper(AskToGiveAccess) == 'Y')
                Permission += clsUser::enAddNewClient;

            cout << "\nDelete Client ?(Y/N)";
            cin >> AskToGiveAccess;
            if (toupper(AskToGiveAccess) == 'Y')
                Permission += clsUser::enUpdateClient;

            cout << "\nUpdate Client ?(Y/N)";
            cin >> AskToGiveAccess;
            if (toupper(AskToGiveAccess) == 'Y')
                Permission += clsUser::enDeleteClient;

            cout << "\nFind Client ?(Y/N)";
            cin >> AskToGiveAccess;
            if (toupper(AskToGiveAccess) == 'Y')
                Permission += clsUser::enFindClient;

            cout << "\nTransactions ?(Y/N)";
            cin >> AskToGiveAccess;
            if (toupper(AskToGiveAccess) == 'Y')
                Permission += clsUser::enTransactions;

            cout << "\nManage Users ?(Y/N)";
            cin >> AskToGiveAccess;
            if (toupper(AskToGiveAccess) == 'Y')
                Permission += clsUser::enManageUsers;


            cout << "\nShow Login Register ?(Y/N)";
            cin >> AskToGiveAccess;
            if (toupper(AskToGiveAccess) == 'Y')
                Permission += clsUser::enShowLoginRegister;

        }
          return Permission;

    }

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

	static void _ReadUserInfo(clsUser & User)
	{
		User.SetFirstName(clsInputValidate::ReadString("Enter the first name :\n"));
		User.SetLastName(clsInputValidate::ReadString("Enter the last name :\n"));
		User.SetPassword(clsInputValidate::ReadString("Enter the password :\n"));
		User.SetEmail(clsInputValidate::ReadString("Enter the email :\n"));
		User.SetPhone(clsInputValidate::ReadString("Enter the phone :\n"));
		User.SetPermissions(_CalculatePermission());
	}


public:
	static void UpdateUser()
	{
		clsScreen::DrawHeaderScreen("\t\t  Update User Screen");

		string Username = clsInputValidate::ReadString("Enter the Username :");

		while (!clsUser::IsUserExist(Username))
		{
			cout << "Username is not found,choose another :";
			Username = clsInputValidate::ReadString();
		}

		clsUser User = clsUser::Find(Username);

		_PrintUserInfo(User);
		char AskToUpdate = 'n';
		cout << "\nAre you sure you want to update this user?";
		cin >> AskToUpdate;

		if (tolower(AskToUpdate) == 'y')
		{
			cout << "\nUpdating  User  Info " << endl;
			cout << "----------------------" << endl;

			_ReadUserInfo(User);

			clsUser::enSaveResults SaveState;
			SaveState = User.Save();

			if (SaveState == clsUser::SucceedSave)
			{
				cout << "\nUser updated successfully :-)" << endl;
				_PrintUserInfo(User);
			}
			else
			{
				cout << "Error,User was not saved because it's an Empty object :-(" << endl;
			}
		}
	}
};
