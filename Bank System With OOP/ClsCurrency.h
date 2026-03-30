#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "ClsString.h"
using namespace std;
class ClsCurrency
{
private:
	enum enMode { EmptyMode = 0, UpdateMode = 1 };

	enMode _Mode;
	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	double _Rate;

	static string  _ConvertCurrencyObjectToLine(const ClsCurrency& Currency, string Seperator = "#//#")
	{
		string stCurrencyRecord = "";
		stCurrencyRecord += Currency.GetCountry() + Seperator;
		stCurrencyRecord += Currency.GetCurrencyCode() + Seperator;
		stCurrencyRecord += Currency.GetCurrencyName() + Seperator;
		stCurrencyRecord += to_string(Currency._Rate);
		return stCurrencyRecord;
	}
	static void _SaveCurrenciesDataToFile(vector <ClsCurrency>& VCurrency)
	{
		fstream CurrenciesFile;
		CurrenciesFile.open("Currencies.txt", ios::out);

		if (CurrenciesFile.is_open())
		{
			string Line;

			for (ClsCurrency& C : VCurrency)
			{
				Line = _ConvertCurrencyObjectToLine(C);

				CurrenciesFile << Line << endl;
			}
			CurrenciesFile.close();
		}

	}

	static ClsCurrency  _ConvertLinetoCurrencyObject(const string& Line, string Seperator = "#//#")
	{
		vector <string> VCurrency = ClsString::SplitString(Line, Seperator);

		if (VCurrency.size() != 4) return _GetEmptyCurrencyObject();

		return ClsCurrency(enMode::UpdateMode, VCurrency[0], VCurrency[1], VCurrency[2], stod(VCurrency[3]));
	}

	static vector <ClsCurrency> _LoadCurrenciesDataFromFile()
	{
		vector <ClsCurrency> VCurrency;

		fstream CurrenciesFile;
		CurrenciesFile.open("Currencies.txt", ios::in);


		if (CurrenciesFile.is_open())
		{
			string Line;
			
			while (getline(CurrenciesFile, Line))
			{
				ClsCurrency Currency = _ConvertLinetoCurrencyObject(Line);
				VCurrency.push_back(Currency);

			}

			CurrenciesFile.close();
		}

		return VCurrency;
	}
	void _Update()
	{

		vector <ClsCurrency> VCurrency = _LoadCurrenciesDataFromFile();

		for (ClsCurrency& C : VCurrency)
		{
			if (C.GetCountry() == _Country)
			{
				C = *this;
			}
		}

		_SaveCurrenciesDataToFile(VCurrency);
	}
	static ClsCurrency _GetEmptyCurrencyObject()
	{
		return ClsCurrency(enMode::EmptyMode, "", "", "", 0);
	}
public:

	ClsCurrency(enMode Mode, const string& Country, const string& CurrencyCode, const string& CurrencyName, double Rate)
	{
		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}
	bool IsEmpty()
	{
		return (_Mode == enMode::EmptyMode);
	}
	string GetCountry()  const
	{
		return _Country;
	}
	string GetCurrencyCode() const
	{
		return _CurrencyCode;
	}
	string GetCurrencyName() const
	{
		return _CurrencyName;
	}
	void UpdateRate(const double NewRate)
	{
		_Rate = NewRate;
		_Update();
	}
	double GetRate() const
	{
		return _Rate;
	}
	static ClsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = ClsString::UpperAllString(CurrencyCode);
		fstream CurrenciesFile;
		CurrenciesFile.open("Currencies.txt", ios::in);

		if (CurrenciesFile.is_open())
		{
			string Line;
			while (getline(CurrenciesFile, Line))
			{
				ClsCurrency Currency = _ConvertLinetoCurrencyObject(Line);

				if (ClsString::UpperAllString(Currency.GetCurrencyCode()) == CurrencyCode)
				{
					return Currency;
				}
			}

			CurrenciesFile.close();
		}

		return _GetEmptyCurrencyObject();
	}
	static ClsCurrency FindByCountry(string Country)
	{
		Country = ClsString::UpperAllString(Country);
		fstream CurrenciesFile;
		CurrenciesFile.open("Currencies.txt", ios::in);

		if (CurrenciesFile.is_open())
		{
			string Line;
			while (getline(CurrenciesFile, Line))
			{
				ClsCurrency Currency = _ConvertLinetoCurrencyObject(Line);

				if (ClsString::UpperAllString(Currency.GetCountry()) == Country)
				{
					return Currency;
				}
			}

			CurrenciesFile.close();
		}

		return _GetEmptyCurrencyObject();
	}
	static  bool IsCurrencyExist(string CurrencyCode)
	{
		ClsCurrency C = FindByCode(CurrencyCode);


		return(!C.IsEmpty());
	}
	static vector <ClsCurrency> GetCurrenciesList()
	{
		return _LoadCurrenciesDataFromFile();
	}
	double ConvertToUSD(double Amount)
	{
		return Amount / GetRate();
	}
	double ConvertToOtherCurrency(double Amount, ClsCurrency Currency2)
	{
		double AmountInUSD = ConvertToUSD(Amount);

		if (Currency2.GetCurrencyCode() == "USD")
		{
			return AmountInUSD;
		}

		return (AmountInUSD * Currency2.GetRate());
	}
};

