#pragma once
#include <iostream>
#include "ClsDate.h"
#include "ClsUtility.h"
template <class T>
class ClsInputValidate
{
public:
	//Check if the number is between two numbers;
	static bool IsNumberBetween(T Number, T FromNumber, T ToNumber)
	{
		return (Number >= FromNumber && Number <= ToNumber);
	}
	//Check if the Date is between two Dates
	static bool IsDateBetween(ClsDate Date, ClsDate DateFrom, ClsDate DateTo)
	{
		if (!ClsDate::IsBefore(DateFrom, DateTo))
		{
			ClsDate::SwappingDates(DateFrom, DateTo);
		}


		return ((ClsDate::IsBefore(Date, DateTo) || ClsDate::IsDate1EqualDate2(Date, DateTo))
			&&
			(ClsDate::IsDate1AfterThenDate2(Date, DateFrom) || ClsDate::IsDate1EqualDate2(Date, DateFrom)));
	}
	static T ReadNumber(string ErrorMessage = "\nInvalid Number, Enter again: ")
	{
		T Number;
		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}
	//Read Number Between 2 Numbrs
	static T ReadNumberBetween(T From, T To, string ErrorMessage = "Number is not within range, Enter again: \n")
	{
		if (From > To)
		{
			ClsUtility::Swap(From, To);
		}
		T Number;
		while (!(cin >> Number) || !IsNumberBetween(Number, From, To))
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << ErrorMessage;
		}
		return Number;
	}
	//Chack if Date is Valide or not 
	static bool IsValideDate(ClsDate Date)
	{
		if (Date.Month < 1 || Date.Month > 12 || Date.Day < 1 || Date.Day > ClsDate::NumberOfDaysInMonth(Date.Year, Date.Month) || (Date.Year < 1))
		{
			return false;
		}

		return true;
	}
	//Read string from screen
	static string ReadString()
	{
		string  S1 = "";

		getline(cin >> ws, S1);

		return S1;
	}
};

