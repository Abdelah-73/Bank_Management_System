#pragma once
#include <iostream>
#include "../../Core/clsCurrency.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
#include "../../Lib/clsString.h"


using namespace std;

class clsCurrenciesListScreen : protected clsScreen
{

	static void PrintCurrencyData(clsCurrency Currency)
	{

		cout << "| " << setw(40) << left << Currency.Country();
		cout << "| " << setw(30) << left << Currency.CurrencyCode();
		cout << "| " << setw(40) << left << Currency.CurrencyName();
		cout << "| " << setw(20) << left << Currency.CurrencyRate();
		cout << endl;
	}

public:

	static void ShowCurrenciesList()
	{
		vector<clsCurrency> Currencies = clsCurrency::GetCurrenciesList();

		cout << setw(8) << left;
		clsScreen::DrawHeaderScreen("\t\t     Currencies List");

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
		cout << "\t";

		cout << "| " << setw(40) << left << "Country";
		cout << "| " << setw(30) << left << "Code";
		cout << "| " << setw(40) << left << "Name";
		cout << "| " << setw(20) << left << "Rate/(1$)";
		cout << endl;

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;

			for (clsCurrency &Currency : Currencies)
			{


				cout << "\t";

				PrintCurrencyData(Currency);
			}

		cout << "\t________________________________________________________________________________________________________________________________________________\n"
			 << endl;
	}
};
