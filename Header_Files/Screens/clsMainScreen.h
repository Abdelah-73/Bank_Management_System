#pragma once
#include <iostream>
#include <cmath>
#include <iomanip>
#include "../Lib/clsInputValidate.h"
#include "../Lib/clsUtil.h"
#include "./clsScreen.h"
#include "./Client/clsShowClientsListScreen.h"
#include "./Client/clsAddnewClientScreen.h"
#include "./Client/clsDeleteClientScreen.h"
#include "./Client/clsUpdateClientScreen.h"
#include "./Client/clsFindClientScreen.h"
#include "./Client/clsTransactionsMenu.h"
#include "./User/clsManageUsersScreen.h"
#include "./User/clsShowLoginRegisterScreen.h"
#include "./Currencies/clsCurrencyExchangeMenuScreen.h"



using namespace std;

class clsMainScreen : protected clsScreen
{

	enum enMainMenuChoices
	{
		_enShowClientsList = 1,
		_enAddNewClient = 2,
		_enDeleteClient = 3,
		_enUpdateClient = 4,
		_enFindClient = 5,
		_enTransactions = 6,
		_enManageUsers = 7,
		_enShowLoginRegisterScreen=8,
		_enCurrencyExchangeScreen=9,
		_enLogout = 10
	};

	static enMainMenuChoices _ReadMainMenuChoice()
	{
		cout << "\t\t\t\t\t\tChoose what you want to do? [1-10] :";
		int Choice = clsInputValidate::ReadIntNumberBetween(1, 10, "Choice out of range,enter a number between [ 1 & 10 ] : ");
		return (enMainMenuChoices)Choice;
	}

	static bool _IsChoiceAbleToAccess(short Choice, short Permission)
	{
		if (Permission == -1 || Choice == 9)
			return 1;

		return ((short)pow(2, Choice - 1) & Permission);
	}

	static void _BackTomainMenu()
	{
		ShowMainMenuScreen();
	}

	static void _ShowClientsListScreen()
	{
		if (!clsScreen::CheckAccessRight(clsUser::enPermissions::enShowClientList))
			return;


		clsClientsListScreen::ShowClientsList();
	}

	static void _AddNewClientScreen()
	{
		if (!clsScreen::CheckAccessRight(clsUser::enPermissions::enAddNewClient))
			return;
		clsAddNewClientScreen::AddClient();
	}

	static void _DeleteClientScreen()
	{
		if (!clsScreen::CheckAccessRight(clsUser::enPermissions::enDeleteClient))
			return;
		clsDeleteClientScreen::DeleteClient();
	}

	static void _UpdateClientScreen()
	{
		if (!clsScreen::CheckAccessRight(clsUser::enPermissions::enUpdateClient))
			return;
		clsUpdateClientScreen::UpdateClient();
	}

	static void _FindClientScreen()
	{
		if (!clsScreen::CheckAccessRight(clsUser::enPermissions::enFindClient))
			return;
		// cout<<"Find Client Screen will be here"<<endl;
		clsFindClientScreen::FindClient();
	}

	static void _TransactionsScreen()
	{
		if (!clsScreen::CheckAccessRight(clsUser::enPermissions::enTransactions))
			return;
		// cout<<"Transactions Screen will be here"<<endl;
		clsTransactionsMenuScreen::PerformTransactions();
	}

	static void _ManageUsersScreen()
	{
		if (!clsScreen::CheckAccessRight(clsUser::enPermissions::enManageUsers))
			return;
		// cout<<"Manage Users Screen will be here"<<endl;
		clsMangeUsersMenuScreen::PerformeManageUsersMenuChoices();
	}

    static void _ShowLoginRegisterScreen()
	{
		if (!clsScreen::CheckAccessRight(clsUser::enPermissions::enShowLoginRegister))
			return;


		clsLoginRegisterScreen::ShowLoginRegister();
	}


	static void _CurrencyExchangeScreen()
	{
		if (!clsScreen::CheckAccessRight(clsUser::enPermissions::enCurrencyExchange))
			return;

		clsCurrencyExchangeMenuScreen::PerformeCurrencyExchangeMenuChoices();
	}

	static void _LogOutScreen()
	{
	    CurrentUser = clsUser::Find("", "");
        CountFailedTries=3;
		cout << "Going Back To Login Screen..." << endl;
	}

public:
	static void ShowMainMenuScreen()
	{
		clsScreen::DrawHeaderScreen("\t\t\tMain Screen");

		cout << "\t\t\t\t\t\t=======================================================\n";
		cout << "\t\t\t\t\t\t                        Main Menu                      \n";
		cout << "\t\t\t\t\t\t=======================================================\n";
		cout << "\t\t\t\t\t\t             [1] Show Clients List.\n";
		cout << "\t\t\t\t\t\t             [2] Add New Client.\n";
		cout << "\t\t\t\t\t\t             [3] Delete Client.\n";
		cout << "\t\t\t\t\t\t             [4] Update Client.\n";
		cout << "\t\t\t\t\t\t             [5] Find Client.\n";
		cout << "\t\t\t\t\t\t             [6] Transactions.\n";
		cout << "\t\t\t\t\t\t             [7] Manage Users.\n";
		cout << "\t\t\t\t\t\t             [8] Show Login Register.\n";
		cout << "\t\t\t\t\t\t             [9] Currency Exchange.\n";
		cout << "\t\t\t\t\t\t             [10] Logout.\n";
		cout << "\t\t\t\t\t\t=======================================================\n";
	}

	static void PerformeMainMenuChoices(/*short Permission*/)
	{
		enMainMenuChoices choice;
		// bool IsItAbleToAccess;

		do
		{
			system("clear");

			ShowMainMenuScreen();
			choice = _ReadMainMenuChoice();

			// do
			// {
			// 	ShowMainMenuScreen();
			// 	choice = _ReadMainMenuChoice();

			// 	if (!(IsItAbleToAccess = _IsChoiceAbleToAccess(choice, Permission)))
			// 	{
			// 		system("clear");
			// 		cout << "\n-------------------------------------\n";
			// 		cout << "Access Denied," << endl;
			// 		cout << "You don't have permission to do this." << endl;
			// 		cout << "Please contact your admin." << endl;
			// 		cout << "-------------------------------------\n";
			// 		clsUtil::PauseScreen();
			// 		system("clear");
			// 	}

			// } while (!IsItAbleToAccess);

			system("clear");

			switch (choice)
			{
			case _enShowClientsList:
			{
				_ShowClientsListScreen();
				break;
			}
			case _enAddNewClient:
			{
				_AddNewClientScreen();
				break;
			}
			case _enDeleteClient:
			{
				_DeleteClientScreen();
				break;
			}
			case _enUpdateClient:
			{
				_UpdateClientScreen();
				break;
			}
			case _enFindClient:
			{
				_FindClientScreen();
				break;
			}
			case _enTransactions:
			{
				_TransactionsScreen();
				break;
			}
			case _enManageUsers:
			{
				_ManageUsersScreen();
				break;
			}
			case _enShowLoginRegisterScreen:
			{
				_ShowLoginRegisterScreen();
				break;
			}
			case _enCurrencyExchangeScreen:
			{
				_CurrencyExchangeScreen();
				break;
			}
			case _enLogout:
			{
				_LogOutScreen();
				break;
			}
			}

			if (choice <= 9)
			{
				clsUtil::PauseScreen("\n\tpress any key to go back main menu...");
			}

		} while (choice < 10);
	}
};
