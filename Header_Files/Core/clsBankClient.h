#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include "clsPerson.h"
#include "../Lib/clsString.h"
#include "../Lib/clsDate.h"


using namespace std;

class clsBankClient : public clsPerson
{

private:
	string _AccountNumber, _PinCode;
	float _AccountBalance;
	bool _MarkedToDelete = false;
	enum enMode
	{
		EmptyMode,
		UpdateMode,
		AddnewMode
	};

	enMode _Mode;

	static clsBankClient _ConvertLineToClientObject(string Line, string Delim = "#//#")
	{
		vector<string> vecStrings;
		vecStrings = clsString::Split(Line, Delim);
		return clsBankClient(enMode::UpdateMode, vecStrings[0], vecStrings[1], vecStrings[2], vecStrings[3], vecStrings[4], vecStrings[5], stod(vecStrings[6]));
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static string _ConvertClientObjectToLine(clsBankClient Client, string Delim = "#//#")
	{
		string line = Client.FirstName();
		line += (Delim + Client.LastName());
		line += (Delim + Client.Email());
		line += (Delim + Client.PhoneNumber());
		line += (Delim + Client.AccountNumber());
		line += (Delim + Client.PinCode());
		line += (Delim + to_string(Client.AccountBalance()));

		return line;
	}

	static vector<clsBankClient> _LoadClientsDataFromFile(string FileName)
	{
		vector<clsBankClient> vecClients;
		fstream file;
		file.open(FileName, ios::in);

		if (file.is_open())
		{
			string fline;
			while (getline(file, fline))
			{
				clsBankClient Client = _ConvertLineToClientObject(fline);
				vecClients.push_back(Client);
			}

			file.close();
		}
		return vecClients;
	}

	static vector<string> _LoadTransfersLogDataFromFile(string FileName)
	{
		vector<string> TransfersLog;
		fstream file;
		file.open(FileName, ios::in);

		if (file.is_open())
		{
			string fline;
			while (getline(file, fline))
			{
				TransfersLog.push_back(fline);
			}

			file.close();
		}
		return TransfersLog;
	}

	static void _AddDataLineToFile(string FileName, string Line)
	{
		fstream StdFile;

		StdFile.open(FileName, ios::out | ios::app);

		if (StdFile.is_open())
		{
			StdFile << Line << endl;

			StdFile.close();
		}
	}

	static void _SaveClientsInFile(string Fname, vector<clsBankClient> &vecClients)
	{
		fstream ClientsFile;

		ClientsFile.open(Fname, ios::out);

		if (ClientsFile.is_open())
		{
			for (clsBankClient &Client : vecClients)
			{
				if (!Client.MarkedToDelete())
				{
					string ClientLine = _ConvertClientObjectToLine(Client, "#//#");
					ClientsFile << ClientLine << endl;
				}
			}

			ClientsFile.close();
		}
	}

	void _Update()
	{
		vector<clsBankClient> Clients = _LoadClientsDataFromFile("Clients.txt");

		for (clsBankClient &Client : Clients)
		{
			if (Client.AccountNumber() == _AccountNumber)
			{
				Client = *this;
				break;
			}
		}
		_SaveClientsInFile("../Data/Clients.txt", Clients);
	}

	void _Add()
	{
		_AddDataLineToFile("../Data/Clients.txt", _ConvertClientObjectToLine(*this));
	}

	bool _MarkClientForDelete(vector<clsBankClient> &vecClients)
	{
		for (clsBankClient &vecClientsElem : vecClients)
		{
			if (vecClientsElem.AccountNumber() == _AccountNumber)
			{
				vecClientsElem._MarkedToDelete = true;
				return true;
			}
		}

		return false;
	}

	string _PrepareTransferLogRecord(clsBankClient ToClient, double Amount, string Username, string Delim = "#//#")
	{
		string CurrentTime = clsDate::GetSystemDateTime();

		return CurrentTime + Delim + _AccountNumber + Delim + ToClient.AccountNumber() + Delim + to_string(Amount) + Delim + to_string(_AccountBalance) + Delim + to_string(ToClient.AccountBalance()) + Delim + Username;
	}

	void _RegisterTransferLog(clsBankClient ToClient, double Amount, string Username)
	{
		string Line = _PrepareTransferLogRecord(ToClient, Amount, Username);

		fstream TransfersFile;

		TransfersFile.open("../Data/TransferLogRegister.txt", ios::out | ios::app);
		if (TransfersFile.is_open())
		{
			TransfersFile << Line << endl;
			TransfersFile.close();
		}
	}

public:
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	string AccountNumber()
	{
		return _AccountNumber;
	}

	void SetAccountNumber(string AccountNumber)
	{
		_AccountNumber = AccountNumber;
	}

	string PinCode()
	{
		return _PinCode;
	}

	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}

	float AccountBalance()
	{
		return _AccountBalance;
	}

	void SetAccountBalance(float Accountbalance)
	{
		_AccountBalance = Accountbalance;
	}

	// void Print()
	// {
	// 	cout << "\n----------------Client Card----------------\n";
	// 	cout << "First Name      :" << FirstName() << endl;
	// 	cout << "Last Name       :" << LastName() << endl;
	// 	cout << "Full Name       :" << FullName() << endl;
	// 	cout << "Account Number  :" << _AccountNumber << endl;
	// 	cout << "Pin Code        :" << _PinCode << endl;
	// 	cout << "Email           :" << Email() << endl;
	// 	cout << "Phone Number    :" << PhoneNumber() << endl;
	// 	cout << "Account Balance :" << _AccountBalance << endl;
	// 	cout << "-------------------------------------------\n";
	// }

	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}

	bool MarkedToDelete()
	{
		return _MarkedToDelete;
	}

	static clsBankClient Find(string AccountNumber)
	{
		fstream ClientsFile;

		ClientsFile.open("../Data/Clients.txt", ios::in);

		if (ClientsFile.is_open())
		{
			string Line;
			while (getline(ClientsFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line, "#//#");

				if (Client.AccountNumber() == AccountNumber)
				{
					ClientsFile.close();
					return Client;
				}
			}

			ClientsFile.close();
		}

		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber, string PinCode)
	{
		fstream ClientsFile;

		ClientsFile.open("../Data/Clients.txt", ios::in);

		if (ClientsFile.is_open())
		{
			string Line;
			while (getline(ClientsFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line, "#//#");

				if (Client.AccountNumber() == AccountNumber && Client.PinCode() == PinCode)
				{
					ClientsFile.close();
					return Client;
				}
			}

			ClientsFile.close();
		}

		return _GetEmptyClientObject();
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	enum enSaveResults
	{
		FailedSaveEmptyObj,
		SucceedSave,
		FailedSaveExistObj
	};

	enSaveResults Save()
	{
		if (_Mode == UpdateMode)
		{
			_Update();
			return enSaveResults::SucceedSave;
		}
		else if (_Mode == AddnewMode)
		{
			if (!IsClientExist(_AccountNumber))
			{
				_Add();
				_Mode = UpdateMode;
				return enSaveResults::SucceedSave;
			}
			else
				return enSaveResults::FailedSaveExistObj;
		}

		return enSaveResults::FailedSaveEmptyObj;
	}

	static clsBankClient GetObjectWithAddNewMode(string AccountNumber)
	{
		return clsBankClient(AddnewMode, "", "", "", "", AccountNumber, "", 0);
	}

	bool Delete()
	{
		vector<clsBankClient> Clients = _LoadClientsDataFromFile("../Data/Clients.txt");
		bool IsMarked = _MarkClientForDelete(Clients);
		if (IsMarked)
		{
			_SaveClientsInFile("../Data/Clients.txt", Clients);
			*this = _GetEmptyClientObject();
		}

		return IsMarked;
	}

	static vector<clsBankClient> GetClientsList()
	{
		return _LoadClientsDataFromFile("../Data/Clients.txt");
	}

	static double CalculateTotalBalance(vector<clsBankClient> &Clients)
	{
		double TotalBalance = 0;
		for (clsBankClient &vecClient : Clients)
			TotalBalance += vecClient.AccountBalance();
		return TotalBalance;
	}

	void Deposit(double Amount)
	{
		_AccountBalance += Amount;
		Save();
	}

	bool WithDraw(double Amount)
	{
		if (_AccountBalance >= Amount)
		{
			_AccountBalance -= Amount;
			Save();
			return true;
		}
		return false;
	}

	bool Transfer(double Amount, clsBankClient &DestinationClient, string Username)
	{
		if (!WithDraw(Amount))
		{
			return false;
		}

		DestinationClient.Deposit(Amount);
		_RegisterTransferLog(DestinationClient, Amount, Username);
		return true;
	}

	static vector<string> GetTransfersLog()
	{
		return _LoadTransfersLogDataFromFile("../Data/TransferLogRegister.txt");
	}
};
