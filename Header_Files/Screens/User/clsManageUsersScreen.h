#pragma once
#include <iostream>
#include <iomanip>
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
#include "../../Lib/clsUtil.h"
#include "clsShowUsersList.h"
#include "clsAddUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"






using namespace std;

class clsMangeUsersMenuScreen : protected clsScreen
{

	enum enManageUsersMenuChoices
	{
		_enShowUsersList = 1,
		_enAddNewUser = 2,
		_enDeleteUser = 3,
		_enUpdateUser = 4,
		_enFindUser = 5,
		_enLogout = 6
	};

	static enManageUsersMenuChoices _ReadManageUsersMenuChoice()
	{
		cout << "\t\t\t\t\t\tChoose what you want to do? [1-6] :";
		int Choice = clsInputValidate::ReadIntNumberBetween(1, 6, "Choice out of range,enter a number between [ 1 & 6 ] : ");
		return (enManageUsersMenuChoices)Choice;
	}

	static void _BackToManageUsersMenu()
	{
		ShowManageUsersMenuScreen();
	}

	static void _ShowUsersListScreen()
	{
		//cout << "Show Users List Screen will be here" << endl;
		clsUsersListScreen::ShowUsersList();
	}

	static void _AddNewUserScreen()
	{
		//cout << "Add New User Screen will be here" << endl;
		clsAddUserScreen::AddUser();
	}

	static void _DeleteUserScreen()
	{
		//cout << "Delete User Screen will be here" << endl;
	    clsDeleteUserScreen::DeleteUser();
	}

	static void _UpdateUserScreen()
	{
		//cout << "Update User Screen will be here" << endl;
		clsUpdateUserScreen::UpdateUser();
	}

	static void _FindUserScreen()
	{
		//cout << "Find User Screen will be here" << endl;
		clsFindUserScreen::FindUser();
	}

	static void _LogOutScreen()
	{
		cout << "Log Out Screen will be here" << endl;
	}

public:
	static void ShowManageUsersMenuScreen()
	{
		clsScreen::DrawHeaderScreen("\t\t  Manage Users Screen");

		cout << "\t\t\t\t\t\t=======================================================\n";
		cout << "\t\t\t\t\t\t                  Manage Users Menu                    \n";
		cout << "\t\t\t\t\t\t=======================================================\n";
		cout << "\t\t\t\t\t\t             [1] Users' List.\n";
		cout << "\t\t\t\t\t\t             [2] Add New User.\n";
		cout << "\t\t\t\t\t\t             [3] Delete User.\n";
		cout << "\t\t\t\t\t\t             [4] Update User.\n";
		cout << "\t\t\t\t\t\t             [5] Find User.\n";
		cout << "\t\t\t\t\t\t             [6] Main Menu.\n";
		cout << "\t\t\t\t\t\t=======================================================\n";
	}

	static void PerformeManageUsersMenuChoices()
	{
		enManageUsersMenuChoices choice;

		do
		{
			ShowManageUsersMenuScreen();
			choice = _ReadManageUsersMenuChoice();
			system("clear");

			switch (choice)
			{
			case _enShowUsersList:
			{
				_ShowUsersListScreen();
				break;
			}
			case _enAddNewUser:
			{
				_AddNewUserScreen();
				break;
			}
			case _enDeleteUser:
			{
				_DeleteUserScreen();
				break;
			}
			case _enUpdateUser:
			{
				_UpdateUserScreen();
				break;
			}
			case _enFindUser:
			{
				_FindUserScreen();
				break;
			}
			}

			if (choice < 6)
			{
				clsUtil::PauseScreen("\n\tpress any key to go back Manage Users menu...");
				system("clear");
			}

		} while (choice < 6);
	}
};
