#pragma once
#include "ClsScreen.h"
#include "ClsMainScreen.h"
#include "Global.h"
class ClsLoginScreen : protected ClsScreen
{
private:
	static bool _Login()
	{

		short TrialsNumber = 3;
		bool LoginFaild = false;
		string Username, Password;
		do
		{
			
			if (LoginFaild)
			{
				TrialsNumber--;
				cout << "\nInvlaid username/password\n";
				cout << "You have " << TrialsNumber << "to login" << endl;

			}
			if (TrialsNumber == 0)
			{
				cout << "\nyou are locked after 3 trials";
				return false;
			}

			cout << "\nPlease enter a username : ";
			cin >> Username;

			cout << "Please enter a password : ";
			cin >> Password;

			CurrentUser = ClsBankUsers::Find(Username, Password);

			LoginFaild = CurrentUser.IsEmpty();

		} while (LoginFaild);

		CurrentUser.RegisterLogins();

		ClsMainScreen::ShowMainMenue();

		return true;
	}
public:
	static bool LoginScreen()
	{
		system("cls");
		_DrawScreenHeader("Login");
		return _Login();
	}
};

