#pragma once
#include <iostream>
#include "../../Core/clsCurrency.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
using namespace std;

class clsUpdateCurrencyRateScreen : protected clsScreen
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

	static float _ReadRate()
	{
		float NewRate;
		cout << "Enter the currency's new rate :";
		NewRate = clsInputValidate::ReadDblNumber();

		return NewRate;
	}

public:
	static void UpdateCurrencyRate()
	{
		clsScreen::DrawHeaderScreen("\t\t  Update Rate Screen");

		string CurrencyCode = clsInputValidate::ReadString("Enter the currency code :");

		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "Currency Code not found,choose another :";
			CurrencyCode = clsInputValidate::ReadString();
		}

		clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

		_PrintCurrencyInfo(Currency);
		char AskToUpdate = 'n';
		cout << "\nAre you sure you want to update this Currency's Rate?";
		cin >> AskToUpdate;

		if (tolower(AskToUpdate) == 'y')
		{
			cout << "\nUpdating Currency Rate :" << endl;
			cout << "________________________"<<endl;

			Currency.UpdateCurrencyRate(_ReadRate());
			cout<<"\nCurrency's rate Updated Successfully :-)"<<endl;
		    _PrintCurrencyInfo(Currency);

		}
	}
};
