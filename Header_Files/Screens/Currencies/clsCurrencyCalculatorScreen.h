#pragma once
#include <iostream>
#include "../../Core/clsCurrency.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"

using namespace std;

class clsCurrencyCalculatorScreen : protected clsScreen
{

private:
	static void _PrintCurrencyInfo(clsCurrency Currency, string Header)
	{
		cout << Header;
		cout << "\n-------------------------------------------\n";
		cout << "Country    :" << Currency.Country() << endl;
		cout << "Code       :" << Currency.CurrencyCode() << endl;
		cout << "Name       :" << Currency.CurrencyName() << endl;
		cout << "Rate/(1$)  :" << Currency.CurrencyRate() << endl;
		cout << "-------------------------------------------\n";
	}

	static string _ReadCurrencyCode(string message = "Enter the currency code :")
	{
		string CurrencyCode = clsInputValidate::ReadString(message);

		while (!clsCurrency::IsCurrencyExist(CurrencyCode))
		{
			cout << "Currency Code not found,choose another :";
			CurrencyCode = clsInputValidate::ReadString();
		}

		return CurrencyCode;
	}

public:
	static void ShowCurrencyCalculatorScreen()
	{
		clsScreen::DrawHeaderScreen("\t\tCurrency Calculator Screen");

		string CurrencyFrom_Code = _ReadCurrencyCode("Enter the currency code 1 :");
		string CurrencyTo_Code = _ReadCurrencyCode("\nEnter the currency code 2 :");

		cout << "\n\nEnter the amount to exchange :";
		float Amount = clsInputValidate::ReadDblNumber();

		clsCurrency Currency1 = clsCurrency::FindByCode(CurrencyFrom_Code);
        float AmountInDollar;

        if(clsString::UpperLettersOfstring(CurrencyFrom_Code)=="USD")
		{
			AmountInDollar=Amount;
		}
        else
		{

			_PrintCurrencyInfo(Currency1, "\nFrom :");

			AmountInDollar = Currency1.ConvertToDollar(Amount);

			cout << "\n\n"
				 << Amount << " " << Currency1.CurrencyCode() << " = " << AmountInDollar << " USD\n"
				 << endl;
		}

		if (clsString::UpperLettersOfstring(CurrencyTo_Code) != "USD")
		{
			cout << "\nConverting From USD To :\n";

			clsCurrency Currency2 = clsCurrency::FindByCode(CurrencyTo_Code);

			_PrintCurrencyInfo(Currency2, "\nTo :");

			cout << "\n\n"
				 << Amount << " " << Currency1.CurrencyCode() << " = " << Currency1.ConvertDollarTo(AmountInDollar, Currency2.CurrencyRate()) << " " << Currency2.CurrencyCode() << endl;
		}
	}
};
