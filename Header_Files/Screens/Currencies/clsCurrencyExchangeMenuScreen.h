#include <iostream>
#include "../../Lib/clsInputValidate.h"
#include "clsShowCurrenciesList.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRate.h"
#include "clsCurrencyCalculatorScreen.h"




using namespace std;

class clsCurrencyExchangeMenuScreen : protected clsScreen
{
private:
	enum enCurrencyExchangeMenuChoices
	{
		_enShowCurrenciesList = 1,
		_enFindCurrency = 2,
		_enUpdateRate = 3,
		_enCurrencyCalculator = 4,
		_enMainMenu = 5
	};

	static enCurrencyExchangeMenuChoices _ReadCurrencyExchangeMenuChoice()
	{
		cout << "\t\t\t\t\t\tChoose what you want to do? [1-5] :";
		int Choice = clsInputValidate::ReadIntNumberBetween(1, 5, "Choice out of range,enter a number between [ 1 & 5 ] : ");
		return (enCurrencyExchangeMenuChoices)Choice;
	}

	static void _ShowCurrenciesListScreen() {
		//cout << "Currencies List Screen will be here" << endl;
	    clsCurrenciesListScreen::ShowCurrenciesList();
	}
	static void _FindCurrencyScreen() {
		// cout << "Find Currency Screen will be here" << endl;
	    clsFindCurrencyScreen::FindCurrency();
	}
	static void _UpdateRateScreen() {
		//cout << "Update rate Screen will be here" << endl;
	    clsUpdateCurrencyRateScreen::UpdateCurrencyRate();
	}
	static void _CurrencyCalculatorScreen() {
		//cout << "Currency Calculator Screen will be here" << endl;
		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
	}

public:
	static void ShowCurrencyExchangeMenuScreen()
	{
		clsScreen::DrawHeaderScreen("\t\tCurrency Exchange Screen");

		cout << "\t\t\t\t\t\t=======================================================\n";
		cout << "\t\t\t\t\t\t              Currency Exchange Menu                   \n";
		cout << "\t\t\t\t\t\t=======================================================\n";
		cout << "\t\t\t\t\t\t             [1] List Currencies.\n";
		cout << "\t\t\t\t\t\t             [2] Find Currency.\n";
		cout << "\t\t\t\t\t\t             [3] Update Rate.\n";
		cout << "\t\t\t\t\t\t             [4] Currency Calculator.\n";
		cout << "\t\t\t\t\t\t             [5] Main Menu.\n";
		cout << "\t\t\t\t\t\t=======================================================\n";
	}

	static void PerformeCurrencyExchangeMenuChoices(/*short Permission*/)
	{
		enCurrencyExchangeMenuChoices choice;
		// bool IsItAbleToAccess;

		do
		{
			system("clear");

			ShowCurrencyExchangeMenuScreen();
			choice = _ReadCurrencyExchangeMenuChoice();

			system("clear");

			switch (choice)
			{
			case _enShowCurrenciesList:
			{
				_ShowCurrenciesListScreen();
				break;
			}
			case _enFindCurrency:
			{
				_FindCurrencyScreen();
				break;
			}
			case _enUpdateRate:
			{
				_UpdateRateScreen();
				break;
			}
			case _enCurrencyCalculator:
			{
				_CurrencyCalculatorScreen();
				break;
			}
			}

			if (choice <= 4)
			{
				clsUtil::PauseScreen("\n\tpress any key to go back Currency Exchange menu...");
			}

		} while (choice < 5);
	}
};
