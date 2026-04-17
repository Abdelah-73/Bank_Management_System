#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include "clsPerson.h"
#include "../Lib/clsString.h"
#include "../Lib/clsUtil.h"

#include "../Lib/clsDate.h"


using namespace std;

class clsUser : public clsPerson
{

private:
	string _UserName, _Password;
	short _Permissions;
	bool _MarkedToDelete = false;

	enum enMode
	{
		EmptyMode,
		UpdateMode,
		AddnewMode
	};

	enMode _Mode;

	string _PrepareLoginRecord(string Delim="#//#")
	{
		string CurrentTime=clsDate::GetSystemDateTime();

		return CurrentTime+ Delim + _UserName +Delim+clsUtil::EncryptText(_Password,2) + Delim + to_string(_Permissions);

	}

	static vector<string> _LoadLoginsDataFromFile(string FileName)
	{
		vector<string> Logins;
		fstream file;
		file.open(FileName, ios::in);

		if (file.is_open())
		{
			string fline;
			while (getline(file, fline))
			{
				Logins.push_back(fline);
			}

			file.close();
		}
		return Logins;
	}

	static clsUser _ConvertLineToUserObject(string Line, string Delim = "#//#")
	{
		vector<string> vecStrings;
		vecStrings = clsString::Split(Line, Delim);
		return clsUser(enMode::UpdateMode, vecStrings[0], vecStrings[1], vecStrings[2], vecStrings[3], vecStrings[4], clsUtil::DecryptText(vecStrings[5],2), stoi(vecStrings[6]));
	}

	static clsUser _GetEmptyUserObject()
	{
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

	static string _ConvertUserObjectToLine(clsUser User, string Delim = "#//#")
	{
		string line = User.FirstName();
		line += (Delim + User.LastName());
		line += (Delim + User.Email());
		line += (Delim + User.PhoneNumber());
		line += (Delim + User.Username());
		line += (Delim + clsUtil::EncryptText(User.Password(),2));
		line += (Delim + to_string(User.Permissions()));

		return line;
	}

	static vector<clsUser> _LoadUsersDataFromFile(string FileName)
	{
		vector<clsUser> vecUsers;
		fstream file;
		file.open(FileName, ios::in);

		if (file.is_open())
		{
			string fline;
			while (getline(file, fline))
			{
				clsUser User = _ConvertLineToUserObject(fline);
				vecUsers.push_back(User);
			}

			file.close();
		}
		return vecUsers;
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

	static void _SaveUsersInFile(string Fname, vector<clsUser> &vecUsers)
	{
		fstream UsersFile;

		UsersFile.open(Fname, ios::out);

		if (UsersFile.is_open())
		{
			for (clsUser &User : vecUsers)
			{
				if (!User.MarkedToDelete())
				{
					string UserLine = _ConvertUserObjectToLine(User, "#//#");
					UsersFile << UserLine << endl;
				}
			}

			UsersFile.close();
		}
	}

	void _Update()
	{
		vector<clsUser> Users = _LoadUsersDataFromFile("../Data/Users.txt");

		for (clsUser &User : Users)
		{
			if (User.Username() == _UserName)
			{
				User = *this;
				break;
			}
		}
		_SaveUsersInFile("../Data/Users.txt", Users);
	}

	void _Add()
	{
		_AddDataLineToFile("../Data/Users.txt", _ConvertUserObjectToLine(*this));
	}

	bool _MarkUserForDelete(vector<clsUser> &vecUsers)
	{
		for (clsUser &vecUsersElem : vecUsers)
		{
			if (vecUsersElem.Username() == _UserName)
			{
				vecUsersElem._MarkedToDelete = true;
				return true;
			}
		}

		return false;
	}

public:
	enum enPermissions
	{
		enALL = -1,
		enShowClientList = 1,
		enAddNewClient = 2,
		enUpdateClient = 4,
		enDeleteClient = 8,
		enFindClient = 16,
		enTransactions = 32,
		enManageUsers = 64,
		enShowLoginRegister = 128,
		enCurrencyExchange=256

	};

	clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string Username, string Password, short Permissions)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;
		_UserName = Username;
		_Password = Password;
		_Permissions = Permissions;
	}

	string Username()
	{
		return _UserName;
	}

	void SetUsername(string Username)
	{
		_UserName = Username;
	}

	string Password()
	{
		return _Password;
	}

	void SetPassword(string Password)
	{
		_Password = Password;
	}

	short Permissions()
	{
		return _Permissions;
	}

	void SetPermissions(short Permissions)
	{
		_Permissions = Permissions;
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

	static clsUser Find(string Username)
	{
		fstream UsersFile;

		UsersFile.open("../Data/Users.txt", ios::in);

		if (UsersFile.is_open())
		{
			string Line;
			while (getline(UsersFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line, "#//#");

				if (User.Username() == Username)
				{
					UsersFile.close();
					return User;
				}
			}

			UsersFile.close();
		}

		return _GetEmptyUserObject();
	}

	static clsUser Find(string Username, string Password)
	{
		fstream UsersFile;

		UsersFile.open("../Data/Users.txt", ios::in);

		if (UsersFile.is_open())
		{
			string Line;
			while (getline(UsersFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line, "#//#");

				if (User.Username() == Username && User.Password() == Password)
				{
					UsersFile.close();
					return User;
				}
			}

			UsersFile.close();
		}

		return _GetEmptyUserObject();
	}

	static bool IsUserExist(string Username)
	{
		clsUser User = Find(Username);
		return (!User.IsEmpty());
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
			if (!IsUserExist(_UserName))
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

	static clsUser GetObjectWithAddNewMode(string Username)
	{
		return clsUser(AddnewMode, "", "", "", "", Username, "", 0);
	}

	bool Delete()
	{
		vector<clsUser> Users = _LoadUsersDataFromFile("../Data/Users.txt");
		bool IsMarked = _MarkUserForDelete(Users);
		if (IsMarked)
		{
			_SaveUsersInFile("../Data/Users.txt", Users);
			*this = _GetEmptyUserObject();
		}

		return IsMarked;
	}

	static vector<clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile("../Data/Users.txt");
	}

	bool CheckAccessPermission(enPermissions Permission)
	{
		if (this->_Permissions == enPermissions::enALL)
			return true;

		if ((Permission & this->_Permissions) == Permission)
			return true;

		return false;
	}

    void RegisterLogIn()
	{
		string Line=_PrepareLoginRecord();

		fstream LoginsFile;

		LoginsFile.open("../Data/LoginsRegister.txt", ios::out | ios::app);
		if (LoginsFile.is_open())
		{
			LoginsFile << Line <<endl;
			LoginsFile.close();
		}
	}

    static vector<string> GetLoginRegister()
	{
		return _LoadLoginsDataFromFile("../Data/LoginsRegister.txt");

	}

};
