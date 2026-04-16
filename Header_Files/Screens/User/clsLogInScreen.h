#pragma once
#include <iostream>
#include "../../Global.h"

#include "../../Core/clsUser.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
#include "../clsMainScreen.h"
#include "../../Lib/clsUtil.h"
#include "../../Lib/clsDate.h"
#include <fstream>

using namespace std;

class clsLogInScreen : protected clsScreen
{




	static void _LogIn()
	{
		string Username,
			password;

		bool IsFailed;

		do
		{

			Username = clsInputValidate::ReadString("\nEnter The Username :");
			password = clsInputValidate::ReadString("Enter The Password :");

			CurrentUser = clsUser::Find(Username, password);
			IsFailed = CurrentUser.IsEmpty();

			if (IsFailed)
			{
				cout << "\nInvalid Username/Password!" << endl;
				--CountFailedTries;
				if (CountFailedTries > 0)
					cout << "\nYou Have " << CountFailedTries << " Trial(s) Before You Will Be locked!" << endl;
			}

		} while (IsFailed && CountFailedTries > 0);
	}

public:

	static void LogInScreen()
	{
		do
		{
			system("clear");
			clsScreen::DrawHeaderScreen("\t\t\tLogin Screen");
			_LogIn();

			if (CountFailedTries <= 0)
			{
				cout << "\nYou are locked after 3 failed trials.\n";
				break;
			}

            CurrentUser.RegisterLogIn();
			clsMainScreen::PerformeMainMenuChoices();
			clsUtil::PauseScreen();
		} while (true);
	}
};
