#pragma once
#include <iostream>
#include <iomanip>
#include "Global.h"
#include "ClsDate.h"
using namespace std;
class ClsScreen
{
private:
    static void _PrinRegistrationData()
    {
        ClsDate Date;
        cout << "\t\t\t\t\tUsername       : " << CurrentUser.GetUserName() << endl;
        cout << "\t\t\t\t\tTime           : " << Date.TimeString()        << endl;
        cout << "\t\t\t\t\tDate           : " << Date.PrintDate()        << endl;
        cout << "\t\t\t\t\tDay            : " << Date.DayShortName()       << endl;
        cout << "\t\t\t\t\tMonth          : " << Date.MonthShortName()      << endl;
        cout << "\t\t\t\t\tYear           : " << Date.Year      << endl;
    }
protected:
	static void _DrawScreenHeader(const string& Title, const string& SubTitle = "")
	{
        ClsDate Date;
		cout << "\t\t\t\t\t________________________________________";
		cout << "\n\n\t\t\t\t\t\t\t" << Title;
		if (SubTitle != "")
		{
			cout << "\n\t\t\t\t\t\t\t" << SubTitle;
		}
		cout << "\n\t\t\t\t\t________________________________________\n";
        _PrinRegistrationData();
	}

    static bool CheckAccessRights(ClsBankUsers::enPermissions Permission)
    {

        if (!CurrentUser.IsPermitted(Permission))
        {
            ClsDate Date;
            cout << "\t\t\t\t\t______________________________________";
            cout << "\n\n\t\t\t\t\t  Access Denied! Contact your Admin.";
            cout << "\n\t\t\t\t\t________________________________________";
            cout << "\n\n\t\t\t\t\tUsername: " << CurrentUser.GetUserName();
            cout << "\n\t\t\t\t\tDate: " << Date.PrintDate() << "\n\n";
            return false;
        }
        else
        {
            return true;
        }

    }

};

