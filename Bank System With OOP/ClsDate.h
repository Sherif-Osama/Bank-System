#pragma warning(disable : 4996)
#pragma once
#include "ClsString.h"
#include <string>
#include <iostream>
using namespace std;

class ClsDate
{
private:
	short _Year;
	short _Month;
	short _Day;
public:
	// Default constructor: Initializes object to current system date
	ClsDate()
	{
		time_t SystemTime = time(0); //Get time New
		tm* localeTime = localtime(&SystemTime);

		_Year = localeTime->tm_year + 1900;
		_Month = localeTime->tm_mon + 1;
		_Day = localeTime->tm_mday;

	}
	ClsDate(int Year, short NumberOfDays)
	{
		*this = ClsDate::GetDateFromDayOrderInYear(Year,NumberOfDays);
		
	}
	ClsDate(string Date)
	{
		*this = StringToDate(Date);
		if (_Month < 1 || _Month > 12 || _Day < 1 || _Day > NumberOfDaysInMonth(_Year, _Month) || (_Year < 1))
		{
			throw invalid_argument("Invalid date");
		}
	}
	ClsDate(short Day, short Month, short Year)
	{
		if (Month < 1 || Month > 12 || Day < 1 || Day > NumberOfDaysInMonth(Year, Month) || (Year < 1))
		{
			throw invalid_argument("Invalid date");
		}

		_Year = Year;
		_Month = Month;
		_Day = Day;
	}
	void SetDay(short Day)
	{
		if (Day < 1 || Day > NumberOfDaysInMonth(Year, Month))
		{
			throw invalid_argument("Invalid date");
		}
		_Day = Day;
	}
	short GetDay() {
		return _Day;
	}
	__declspec(property(get = GetDay, put = SetDay)) short Day;
	void SetMonth(short Month) {
		if (Month < 1 || Month > 12)
		{
			throw invalid_argument("Invalid date");
		}
		_Month = Month;
	}
	short GetMonth() {
		return _Month;
	}
	__declspec(property(get = GetMonth, put = SetMonth)) short Month;
	void SetYear(short Year) {
		if ((Year < 1))
		{
			throw invalid_argument("Invalid date");
		}
		_Year = Year;
	}
	short GetYear() {
		return _Year;
	}
	__declspec(property(get = GetYear, put = SetYear)) short Year;
	//Print Date
	string PrintDate()
	{
		return DateToString();
	}
	//Check If Leap Year or Not
	static bool IsLeapYear(short Year)
	{
		return ((Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0));
	}
	bool IsLeapYear()
	{
		return IsLeapYear(_Year);
	}
	//Calculate The Number Of Days In A Year
	static short NumberOfDaysInYear(short Year)
	{
		if (Year < 1)
		{
			throw invalid_argument("Invalid date");
		}
		return IsLeapYear(Year) ? 366 : 365;
	}
	short NumberOfDaysInYear()
	{
		return NumberOfDaysInYear(_Year);
	}
	//Calculate The Number Of Hours In A Year
	static short NumberOfHoursInYear(short Year)
	{
		return (NumberOfDaysInYear(Year) * 24);
	}
	short NumberOfHoursInYear()
	{
		return NumberOfHoursInYear(_Year);
	}
	//Calculate The Number Of minutes In A Year
	static int NumberOfMinutesInYear(short Year)
	{
		return (NumberOfHoursInYear(Year) * 60);
	}
	int NumberOfMinutesInYear()
	{
		return NumberOfMinutesInYear(_Year);
	}
	//Calculate The Number Of seconds In A Year
	static int NumberOfSecondsInYear(short Year)
	{
		return (NumberOfMinutesInYear(Year) * 60);
	}
	int NumberOfSecondsInYear()
	{
		return NumberOfSecondsInYear(_Year);
	}
	//Number of days in a specific month
	static short NumberOfDaysInMonth(short Year, short Month)
	{
		if (Month < 1 || Month > 12 || Year <= 0)
		{
			throw invalid_argument("Invalid date");
		}
		short ArrayDaysOfMonths[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

		return (Month == 2) ? (IsLeapYear(Year) ? 29 : 28) : ArrayDaysOfMonths[Month - 1];
	}
	short NumberOfDaysInMonth()
	{
		return NumberOfDaysInMonth(_Year, _Month);
	}
	//Number of Hours in a specific month
	static short NumberOfHoursInMonth(short Year, short Month)
	{
		return (NumberOfDaysInMonth(Year, Month) * 24);
	}
	short NumberOfHoursInMonth()
	{
		return NumberOfHoursInMonth(_Year, _Month);
	}
	//Number of Minutes in a specific month
	static int NumberOfMinutesInMonth(short Year, short Month)
	{
		return (NumberOfHoursInMonth(Year, Month) * 60);
	}
	int NumberOfMinutesInMonth()
	{
		return NumberOfMinutesInMonth(_Year, _Month);
	}
	//Number of seconds in a specific month
	static int NumberOfSecondsInMonth(short Year, short Month)
	{
		return (NumberOfMinutesInMonth(Year, Month) * 60);
	}
	int NumberOfSecondsInMonth()
	{
		return NumberOfSecondsInMonth(_Year, _Month);
	}
	//Day of the week order 
	static short DayOfWeekOrder(short Year, short Month, short Day)
	{
		if (Month < 1 || Month > 12 || Day < 1 || Day > NumberOfDaysInMonth(Year, Month) || (Year < 1))
		{
			throw invalid_argument("Invalid date");
		}
		short A = ((14 - Month) / 12);
		short Y = Year - A;
		short M = (Month + (12 * A) - 2);

		return ((Day + Y + (Y / 4) - (Y / 100) + (Y / 400) + (31 * M / 12)) % 7);
	}
	short DayOfWeekOrder()
	{
		return DayOfWeekOrder(_Year, _Month, _Day);
	}
	//Returns the short name of the day in order of its order in the week
	static string  DayShortName(short Year, short Month, short Day)
	{
		string DaysShortNameArray[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };

		return DaysShortNameArray[DayOfWeekOrder(Year, Month, Day)];
	}
	string  DayShortName()
	{

		return DayShortName(_Year, _Month, _Day);
	}
	//Returns the short name of the Month
	static string  MonthShortName(short Month)
	{
		if (Month < 1 || Month > 12)
		{
			throw invalid_argument("Invalid date");
		}
		string MonthShortNameArray[] = {
	"Jan", "Feb", "Mar", "Apr", "May", "Jun",
	"Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
		};

		return  MonthShortNameArray[Month - 1];
	}
	string  MonthShortName()
	{
		return MonthShortName(_Month);
	}
	//Print Month Calendar
	static void PrintMonthCalendar(short Year, short Month)
	{

		short NumberOfDays = NumberOfDaysInMonth(Year, Month);
		short counter = DayOfWeekOrder(Year, Month, 1);

		cout << "\t_______________________[" << MonthShortName(Month) << "]_______________________\n";
		cout << "\tSun" << "\tMon" << "\tTue" << "\tWed" << "\tThu" << "\tFri" << "\tSat" << endl;

		for (short i = 0; i < counter; i++)
		{
			cout << "\t";
		}
		for (short i = 1; i <= NumberOfDays; i++)
		{
			cout << "\t " << i;
			counter++;
			if (counter == 7)
			{
				cout << endl;
				counter = 0;
			}
		}
		cout << "\n\t___________________________________________________\n";
	
	}
	void PrintMonthCalendar()
	{
		PrintMonthCalendar(_Year, _Month);
	}
	//Print Year Calendar
	static void PrintYearCalendar(short Year)
	{
		cout << "\n\t___________________________________________________\n";
		cout << "\n\t\t\t  Calendar-" << Year;
		cout << "\n\t___________________________________________________\n";
		for (short i = 1; i <= 12; i++)
		{
			PrintMonthCalendar(Year,i);
		}
	}
	void PrintYearCalendar()
	{
		PrintYearCalendar(_Year);
	}
	//Number of Days from beginning of year
	static short DaysSinceStartOfYear(short Year, short Month, short Days)
	{
		if (Month < 1 || Month > 12 || Days < 1 || Days > NumberOfDaysInMonth(Year, Month) || (Year < 1))
		{
			throw invalid_argument("Invalid date");
		}
		short NumbersOfDaysInLeapYear[] = { 31, 60,91, 121,151,182,213,244,275,305,336,366 };
		short NumbersOfDaysInYear[] = { 31, 59,90, 120,150,182,212,243,274,304,335,365 };

		if (Month == 1)
			return Days;
		else
			return IsLeapYear(Year) ? NumbersOfDaysInLeapYear[Month - 2] + Days : NumbersOfDaysInYear[Month - 2] + Days;
	}
	short DaysSinceStartOfYear()
	{
		return DaysSinceStartOfYear(_Year, _Month, _Day);
	}
	//Get Date From Day Order In a Year
	static ClsDate GetDateFromDayOrderInYear(int Year, int NumberOfDays)
	{
		ClsDate Date;
		Date._Month = 1;
		Date._Year = Year;
		short DaysOfTheMonth;
		int Numberofdaysremaining = NumberOfDays;

		while (Numberofdaysremaining > (DaysOfTheMonth = NumberOfDaysInMonth(Date._Year, Date._Month)))
		{
			Numberofdaysremaining -= DaysOfTheMonth;

			Date._Month++;
			if (Date._Month > 12)
			{
				Date._Month = 1;
				Date._Year++;
			}
		}

		Date._Day = Numberofdaysremaining;

		return Date;

	}
	void GetDateFromDayOrderInYear(int NumberOfDays)
	{
		*this = GetDateFromDayOrderInYear(_Year, NumberOfDays);
	}
	//Add day for date
	static ClsDate AddDays(int AddedDays, ClsDate& Date)
	{
		AddedDays += DaysSinceStartOfYear(Date._Year, Date._Month, Date._Day);
		Date = GetDateFromDayOrderInYear(Date._Year, AddedDays);

		return Date;
	}
	void AddDays(int AddedDays)
	{
		AddDays(AddedDays, *this);
	}
	//Check if Date1 is equal to Date2
	static bool IsDate1EqualDate2(const ClsDate& Date1, const ClsDate& Date2)
	{
		return (Date1._Year == Date2._Year &&
			Date1._Month == Date2._Month &&
			Date1._Day == Date2._Day);
	}
	bool IsDate1EqualDate2(ClsDate Date2)
	{
		return IsDate1EqualDate2(*this, Date2);
	}
	//Chack if Date1 Before This Date2
	static bool IsBefore(const ClsDate& Date1, const ClsDate& Date2)
	{
		if (Date1._Year != Date2._Year)
		{
			return (Date1._Year < Date2._Year);
		}
		if (Date1._Month != Date2._Month)
		{
			return (Date1._Month < Date2._Month);
		}

		return (Date1._Day < Date2._Day);
	}
	bool IsBefore(const ClsDate& Date2)
	{
		return IsBefore(*this, Date2);
	}
	//Chack if Date1 after This Date2
	static bool IsDate1AfterThenDate2(const ClsDate& Date1, const ClsDate& Date2)
	{
		return (!IsBefore(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
	}
	bool IsDate1AfterThenDate2(const ClsDate& Date2)
	{
		return IsDate1AfterThenDate2(*this, Date2);
	}
	//Chack if Day is a last day in month
	static bool IsLastDayInMonth(ClsDate& Date)
	{
		return Date._Day == NumberOfDaysInMonth(Date._Year, Date._Month);
	}
	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}
	static bool IsLastMonthInYear(const ClsDate& Date)
	{
		return (Date._Month == 12);
	}
	bool IsLastMonthInYear()
	{
		return IsLastMonthInYear(*this);
	}
	//	//Increase the date by one month.
	static ClsDate IncreaseOneMonth(ClsDate& Date)
	{
		Date._Month++;
		if (Date._Month > 12)
		{
			Date._Month = 1;
			Date._Year++;
		}
		if (Date._Day > NumberOfDaysInMonth(Date._Year, Date._Month))
		{
			Date._Day = NumberOfDaysInMonth(Date._Year, Date._Month);
		}
		return Date;
	}
	void IncreaseOneMonth()
	{
		IncreaseOneMonth(*this);
	}
	//Increase the date by a specific number of Months chosen by the user.
	static ClsDate IncreaseByXMonth(int AddedMonths, ClsDate& Date)
	{
		if (AddedMonths < 0)
		{
			throw invalid_argument("Invalid date");
		}
		int totalMonths = Date._Month + AddedMonths;

		Date._Year += totalMonths / 12;
		Date._Month = ((totalMonths - 1) % 12) + 1;


		short DaysInMonth = NumberOfDaysInMonth(Date._Year, Date._Month);
		if (Date._Day > DaysInMonth)
			Date._Day = DaysInMonth;

		return Date;
	}
	void IncreaseByXMonth(int AddedMonth)
	{
		IncreaseByXMonth(AddedMonth, *this);
	}
	//Increase the date by a specific number of weeks chosen by the user.
	static ClsDate IncreaseByXWeeks(int AddedWeeks, ClsDate& Date)
	{
		return AddDays((AddedWeeks * 7), Date);;
	}
	void IncreaseByXWeeks(int AddedWeeks)
	{
		IncreaseByXWeeks(AddedWeeks, *this);
	}
	//Increase the date by a specific number of Years chosen by the user.
	static ClsDate IncreaseByXYears(int AddedYears, ClsDate& Date)
	{
		Date._Year += AddedYears;

		return Date;
	}
	void IncreaseByXYears(int AddedYears)
	{
		IncreaseByXYears(AddedYears, *this);
	}
	//Swapping Dates
	static void SwappingDates(ClsDate& Date1, ClsDate& Date2)
	{
		ClsDate TempDate;

		TempDate = Date1;
		Date1 = Date2;
		Date2 = TempDate;
	}	
	//Count Leap Years
	static int CountLeapYears(int Year) {
		return (Year / 4) - (Year / 100) + (Year / 400);
	}
	//Calculate difference between 2 dates (should Date1 be Befor then Date2)
	static int DifferenceBetweenTwoDates(const ClsDate& Date1, const ClsDate& Date2, bool IncludeEndDay = false)
	{
		//Number of days in Date1 
		int Days1 = Date1._Year * 365 + CountLeapYears(Date1._Year - 1);
		Days1 += DaysSinceStartOfYear(Date1._Year, Date1._Month, Date1._Day);

		//Number of days in Date2
		int Days2 = Date2._Year * 365 + CountLeapYears(Date2._Year - 1);
		Days2 += DaysSinceStartOfYear(Date2._Year, Date2._Month, Date2._Day);

		//difference (absolute value)
		int Diff = abs(Days1 - Days2);

		return IncludeEndDay ? Diff + 1 : Diff;
	}
	int DifferenceBetweenTwoDates(ClsDate Date2)
	{
		return DifferenceBetweenTwoDates(*this, Date2);
	};
	//Calculate your age in Days
	static int yourAgeInDays(const ClsDate& BirthDay)
	{
		ClsDate TimeNew;

		return  DifferenceBetweenTwoDates(BirthDay, TimeNew);

	}
	int yourAgeInDays()
	{
		return yourAgeInDays(*this);
	}
	//Chacl if Date is end of week or not 
	static bool IsEndOfWeek(const ClsDate& Date)
	{
		short DayOrderInWeek = DayOfWeekOrder(Date._Year, Date._Month, Date._Day);
		return (DayOrderInWeek == 5);
	}
	bool IsEndOfWeek()
	{
		return IsEndOfWeek(*this);
	}
	//Chacl if Date is weekend or not 
	static bool IsWeekend(const ClsDate& Date)
	{
		short DayOrderInWeek = DayOfWeekOrder(Date._Year, Date._Month, Date._Day);
		return (DayOrderInWeek == 5 || DayOrderInWeek == 6);
	}
	bool IsWeekend()
	{
		return IsWeekend(*this);
	}
	//Chacl if Date is A Business Day or not 
	static bool IsBusinessDay(const ClsDate& Date)
	{
		return (!IsWeekend(Date));
	}
	bool IsBusinessDay()
	{
		return IsBusinessDay(*this);
	}
	//Calculate the actual vacation days From Date1 To Date2 (Weekends are excluded)
	static int VacationDays(ClsDate& DateFrom, ClsDate& DateTo)
	{
		int TotalVacationDays = 0;
		if (!IsBefore(DateFrom, DateTo))
		{
			SwappingDates(DateFrom, DateTo);
		}
		while (!IsDate1EqualDate2(DateFrom, DateTo))
		{

			if (!IsWeekend(DateFrom))
			{
				TotalVacationDays++;
			}
			AddDays(1,DateFrom);
		}
		return TotalVacationDays;
	}
	//Calculate the vacation and return date (Weekends are excluded)
	static ClsDate VacationEndDate(ClsDate DateFrom, int VacationDays)
	{

		while (VacationDays > 0)
		{
			AddDays(1, DateFrom);

			if (!IsWeekend(DateFrom))
			{
				VacationDays--;
			}
		}

		while (IsWeekend(DateFrom))
		{
			AddDays(1, DateFrom);;
		}

		return DateFrom;
	}
	ClsDate VacationEndDate(int VacationDays)
	{
		return VacationEndDate(*this, VacationDays);
	}
	//Compare Dates
	enum enDateCompare { Before = -1, Equal = 0, After = 1 };
	static enDateCompare CompareDates(const ClsDate& Date1, ClsDate Date2)
	{
		if (IsBefore(Date1, Date2))
		{
			return enDateCompare::Before;
		}
		if (IsDate1EqualDate2(Date1, Date2))
		{
			return enDateCompare::Equal;
		}
			
		return enDateCompare::After;

	}
	//Convert String To Date (dd/mm/yyyy)
	static ClsDate StringToDate(string SDate)
	{
		ClsDate Date;
		vector <string> VDate;
		VDate = ClsString::SplitString(SDate, "/");

		if (VDate.size() != 3)
		{
			throw invalid_argument("Invalid date format");
		}

		Date._Day = stoi(VDate[0]);
		Date._Month = stoi(VDate[1]);
		Date._Year = stoi(VDate[2]);

		return Date;
	}
	//Convert Date To String (dd/mm/yyyy)
	static string DateToString(const ClsDate& Date, string Separator = "/")
	{
		string SDate = "";

		SDate += to_string(Date._Year) + Separator;
		SDate += to_string(Date._Month) + Separator;
		SDate += to_string(Date._Day);

		return SDate;
	}
	string DateToString(string Separator = "/")
	{
		return  DateToString(*this, Separator);
	}
	//Formatting Date (dd/mm/yyyy)
	static string FormattingDate(const ClsDate& Date, string format)
	{
		string SDate = "";

		SDate = ClsString::ReplaceWordInString(format, "dd", to_string(Date._Day));
		SDate = ClsString::ReplaceWordInString(format, "mm", to_string(Date._Month));
		SDate = ClsString::ReplaceWordInString(format, "yyyy", to_string(Date._Year));

		return SDate;
	}
	string FormattingDate(string format)
	{
		return FormattingDate(*this, format);
	}
	//Get system Date Time as string 
	static string GetSystemDateTimeString()
	{
		time_t SystemTime = time(0); //Get time New
		tm* localeTime = localtime(&SystemTime);

		int Hour = localeTime->tm_hour;
		int Minutes = localeTime->tm_min;
		int Seconds = localeTime->tm_sec;
		string DataTime = "";
		DataTime = DateToString(ClsDate());

		return (DataTime + "-" + to_string(Hour) + ":" + to_string(Minutes)+  ":" + to_string(Seconds));
	}
	static string TimeString()
	{
		time_t SystemTime = time(0); //Get time New
		tm* localeTime = localtime(&SystemTime);

		int Hour = localeTime->tm_hour;
		int Minutes = localeTime->tm_min;
		int Seconds = localeTime->tm_sec;

		return (to_string(Hour) + ":" + to_string(Minutes)+  ":" + to_string(Seconds));
	}
};