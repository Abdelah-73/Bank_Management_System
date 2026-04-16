#pragma once
#include <iostream>
#include <iomanip>
#include "../../Core/clsBankClient.h"
#include "../clsScreen.h"
#include "../../Lib/clsInputValidate.h"
#include "../../Lib/clsUtil.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsShowBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"






using namespace std;

class clsTransactionsMenuScreen : protected clsScreen
{

	enum enTransactionsMenuChoices
	{
		_enDepositAmount = 1,
		_enWithDrawAmount = 2,
		_enShowBalances = 3,
		_enTransfer=4,
		_enTransferLog=5,
		_enLogout = 6
	};

	static enTransactionsMenuChoices _ReadTransactionsMenuChoice()
	{
		cout << "\t\t\t\t\t\tChoose what you want to do? [1-6] :";
		int Choice = clsInputValidate::ReadIntNumberBetween(1, 6, "Choice out of range,enter a number between [ 1 & 6 ] : ");
		return (enTransactionsMenuChoices)Choice;
	}

	static void _BackTotransactionsMenu()
	{
		ShowTransactionsMenuScreen();
	}

	static void _ShowBalancesScreen()
	{
		//cout << "Show Balances Screen will be here" << endl;
        clsShowbalancesScreen::ShowClientsBalances();
	}

	static void _DepositScreen()
	{
		//cout << "Deposit Screen will be here" << endl;
	    clsDepositScreen::DepositScreen();
	}

	static void _WithDrawScreen()
	{
		//cout << "WithDraw Screen will be here" << endl;
	    clsWithdrawScreen::WithdrawScreen();

	}

	static void _TransferScreen()
	{
       clsTransferScreen::TransferScreen();
	}

	static void _TransferLogScreen()
	{
		clsTransferLogScreen::ShowTransferLogregister();
	}
public:
	static void ShowTransactionsMenuScreen()
	{
		clsScreen::DrawHeaderScreen("\t\t Transactions Screen");

		cout << "\t\t\t\t\t\t=======================================================\n";
		cout << "\t\t\t\t\t\t                  Transactions Menu                    \n";
		cout << "\t\t\t\t\t\t=======================================================\n";
		cout << "\t\t\t\t\t\t             [1] Deposit.\n";
		cout << "\t\t\t\t\t\t             [2] Withdraw.\n";
		cout << "\t\t\t\t\t\t             [3] Total Balances.\n";
		cout << "\t\t\t\t\t\t             [4] Transfer.\n";
		cout << "\t\t\t\t\t\t             [5] Transfer Log.\n";
		cout << "\t\t\t\t\t\t             [6] Main Menu.\n";
		cout << "\t\t\t\t\t\t=======================================================\n";
	}

	static void PerformTransactions()
	{
		enTransactionsMenuChoices Transactionchoice ;
		do
		{
			ShowTransactionsMenuScreen();
			Transactionchoice = _ReadTransactionsMenuChoice();
			system("clear");
			switch (Transactionchoice)
			{
				case _enDepositAmount:
				{
					_DepositScreen();
					break;
				}
				case _enWithDrawAmount:
				{
					_WithDrawScreen();
					break;
				}
				case _enShowBalances:
				{
					_ShowBalancesScreen();
					break;
				}
				case _enTransfer:
				{
					_TransferScreen();
					break;
				}
				case _enTransferLog:
				{
					_TransferLogScreen();
					break;
				}
			}

			if (Transactionchoice < 6)
			{
				clsUtil::PauseScreen("\n\tpress any key to go back Transaction Menu...");
    			system("clear");
			}
		} while (Transactionchoice < 6);
	}

};
