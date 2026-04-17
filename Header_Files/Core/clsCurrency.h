#pragma once
#include <iostream>
#include <vector>
#include <fstream>

#include "../Lib/clsString.h"
using namespace std;

class clsCurrency
{
	enum enMode
	{
		EmptyMode = 0,
		UpdateMode = 1
	};

	enMode _Mode;
	string _Country;
	string _CurrencyName;
	string _CurrencyCode;
	float _CurrencyRate;

	static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Delim)
	{
		return Currency._Country + Delim + Currency._CurrencyCode + Delim + Currency._CurrencyName + Delim + to_string(Currency._CurrencyRate);
	}

	static clsCurrency _ConvertLineToCurrencyObject(string line, string Delim)
	{
		vector<string> CurrencysData = clsString::Split(line, Delim);
		return clsCurrency(UpdateMode, CurrencysData[0], CurrencysData[2], CurrencysData[1], stof(CurrencysData[3]));
	}

	static vector<clsCurrency> _LoadCurrencysDataFromFile(string FileName)
	{
		vector<clsCurrency> CurrenciesData;

		fstream CurrenciesFile;
		CurrenciesFile.open(FileName, ios::in);

		if (CurrenciesFile.is_open())
		{
			string Line;
			while (getline(CurrenciesFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line, "#//#");
				CurrenciesData.push_back(Currency);
			}

			CurrenciesFile.close();
		}

		return CurrenciesData;
	}

	static void _SaveCurrencyDataToFile(vector<clsCurrency> CurrenciesData)
	{
		fstream CurrenciesFile;
		CurrenciesFile.open("../Data/Currencies.txt", ios::out);

		if (CurrenciesFile.is_open())
		{
			string Line;
			for (clsCurrency &Currency : CurrenciesData)
			{
				Line = _ConvertCurrencyObjectToLine(Currency, "#//#");
				CurrenciesFile << Line << endl;
			}

			CurrenciesFile.close();
		}
	}

	void _Update()
	{
		vector<clsCurrency> CurrenciesData = _LoadCurrencysDataFromFile("../Data/Currencies.txt");
		for (clsCurrency &Currency : CurrenciesData)
		{
			if (Currency.CurrencyCode() == _CurrencyCode)
			{
				Currency = *this;
				break;
			}
		}
		_SaveCurrencyDataToFile(CurrenciesData);
	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(EmptyMode, "", "", "", 0);
	}

public:
	clsCurrency(enMode Mode, string Country, string CurrencyName, string CurrencyCode, float Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyName = CurrencyName;
		_CurrencyCode = CurrencyCode;
		_CurrencyRate = Rate;
	}

	bool IsEmpty()
	{
		return (_Mode == EmptyMode);
	}

	string Country()
	{
		return _Country;
	}

	string CurrencyName()
	{
		return _CurrencyName;
	}

	string CurrencyCode()
	{
		return _CurrencyCode;
	}

	void UpdateCurrencyRate(float newRate)
	{
		_CurrencyRate = newRate;
		_Update();
	}

	float CurrencyRate()
	{
		return _CurrencyRate;
	}

	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UpperLettersOfstring(CurrencyCode);

		fstream CurrenciesFile;
		CurrenciesFile.open("../Data/Currencies.txt", ios::in);

		if (CurrenciesFile.is_open())
		{
			string Line;
			while (getline(CurrenciesFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line, "#//#");
				if (CurrencyCode == clsString::UpperLettersOfstring(Currency.CurrencyCode()))
				{
					CurrenciesFile.close();
					return Currency;
				}
			}
			CurrenciesFile.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UpperLettersOfstring(Country);

		fstream CurrenciesFile;
		CurrenciesFile.open("../Data/Currencies.txt", ios::in);

		if (CurrenciesFile.is_open())
		{
			string Line;
			while (getline(CurrenciesFile, Line))
			{
				clsCurrency Currency = _ConvertLineToCurrencyObject(Line, "#//#");
				if (Country == clsString::UpperLettersOfstring(Currency.Country()))
				{
					CurrenciesFile.close();
					return Currency;
				}
			}
			CurrenciesFile.close();
		}
		return _GetEmptyCurrencyObject();
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency Currency = FindByCode(CurrencyCode);
		return (!Currency.IsEmpty());
	}

	static vector<clsCurrency> GetCurrenciesList()
	{
		return _LoadCurrencysDataFromFile("../Data/Currencies.txt");
	}

	float ConvertToDollar( float Amount,float CurrencyRate=0)
	{
		if(CurrencyRate==0)
		CurrencyRate=_CurrencyRate;

		return Amount / CurrencyRate;
	}

	float ConvertDollarTo(float AmountInDollar,float CurrencyRate=0)
	{
		if(CurrencyRate==0)
		CurrencyRate=_CurrencyRate;

		return AmountInDollar * CurrencyRate;
	}
};
