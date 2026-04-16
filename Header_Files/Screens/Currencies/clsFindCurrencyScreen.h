#pragma once
#include <iostream>
#include "../../Core/clsCurrency.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsFindCurrencyScreen : protected clsScreen
{
	static void _PrintCurrencyInfo(clsCurrency Currency)
	{
		cout << "\n---------------Currency Card---------------\n";
		cout << "Country    :" << Currency.Country() << endl;
		cout << "Code       :" << Currency.CurrencyCode() << endl;
		cout << "Name       :" << Currency.CurrencyName() << endl;
		cout << "Rate/(1$)  :" << Currency.CurrencyRate() << endl;
		cout << "-------------------------------------------\n";
	}

	static void _ShowResult(clsCurrency Currency)
	{
		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency Found :-)\n";
		}
		else
		{
			cout << "\nCurrency was NOT Found :-(\n";
		}
	}

public:
	static void FindCurrency()
	{
		clsScreen::DrawHeaderScreen("\t\t  Find Currency Screen");

		cout << "Find By [1] CurrencyCode or [2] Country :";
		short Choice = clsInputValidate::ReadIntNumber();
		if (Choice == 1)
		{
			string CurrencyCode = clsInputValidate::ReadString("Enter the currency code :");
			clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
			_ShowResult(Currency);
			_PrintCurrencyInfo(Currency);
		}
		else
		{
			string Country = clsInputValidate::ReadString("Enter the country name :");
			clsCurrency Currency = clsCurrency::FindByCountry(Country);
			_ShowResult(Currency);
			_PrintCurrencyInfo(Currency);
		}
	}
};
