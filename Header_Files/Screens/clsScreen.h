#pragma once
#include <iostream>
#include "../Core/clsUser.h"
#include "../Global.h"
#include "../Lib/clsDate.h"


using namespace std;

class clsScreen
{
public:
	static void DrawHeaderScreen(string Title = "", string SubTitle = "")
	{
		cout << "\t\t\t\t\t\t-------------------------------------------------------" << endl;
		cout << "\t\t\t\t\t\t" << Title << endl;

		if (SubTitle != "")
		{

			cout << "\t\t\t\t\t\t" << SubTitle << endl;
		}

		cout << "\t\t\t\t\t\t-------------------------------------------------------" << endl
			 << endl;

		cout<<"\t\t\t\t\t\tUser :"<<CurrentUser.Username()<<endl;
		cout<<"\t\t\t\t\t\tDate :"<<clsDate::DateToString(clsDate())<<endl<<endl;

	}

	static bool CheckAccessRight(clsUser::enPermissions Permission)
	{
		if (!CurrentUser.CheckAccessPermission(Permission))
		{
			cout << "\t\t\t\t\t\t-------------------------------------------------------" << endl;
			cout << "\t\t\t\t\t\t           Access Denide,Contact Your Admin."<<endl;
			cout << "\t\t\t\t\t\t-------------------------------------------------------" << endl
				 << endl;
			return false;
		}

		return true;
	}
};
