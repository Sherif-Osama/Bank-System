#pragma once
#include <iostream>
#include <iomanip>
#include "ClsInputValidate.h"
#include "ClsScreen.h"
#include "ClsListClientsScreen.h"
#include "ClsAddNewClientsScreen.h"
#include "ClsDeleteClientScreen.h"
#include "ClsUpdateClientScreen.h"
#include "ClsFindClientScreen.h"
#include "ClsTransactionsMenue.h"
#include "ClsManageUsersScreen.h"
#include "ClsBankUsers.h"
#include "ClsLoginRegisterScreen.h"
#include "ClsCurrencyExchangeScreen.h"
#include "Global.h"
using namespace std;
class ClsMainScreen : protected ClsScreen
{
private:
    enum enMainMenueOptions {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7, eLoginRegister = 8 , eCurrencyExchange = 9, eExit = 10
    };
    static short _ReadMainMenueOption()
    {
        cout << "\t\t\t\t\tPlease enter choice Bettwin [1:10] ";
        short OptionsNumber = ClsInputValidate<short>::ReadNumberBetween(1, 10);

        return OptionsNumber;
    }
    static  void _GoBackToMainMenue()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

        system("pause>0");
        ShowMainMenue();
    }
    static void _ShowAllClientsScreen()
    {
        ClsListClientsScreen::ShowClientList();
    }
    static void _ShowAddNewClientsScreen()
    {

        ClsAddNewClientsScreen::_AddNewClientInfo();
    }
    static void _ShowDeleteClientScreen()
    {
        ClsDeleteClientScreen::DeleteClient();

    }
    static void _ShowUpdateClientScreen()
    {
        ClsUpdateClientScreen::UpdateClientData();

    }
    static void _ShowFindClientScreen()
    {
        ClsFindClientScreen::FindClient();

    }
    static void _ShowTransactionsMenue()
    {
        ClsTransactionsMenue::ShowTransactionsMenue();
    }
    static void _ShowManageUsersMenue()
    {
        ClsManageUsersScreen::ShowManageUsersMenue();
    }
    static void _ShowLoginRegisterScreen()
    {
        ClsLoginRegisterScreen::ShowLoginRegisterScreen();

    }
    static void _CurrencyExchangeScreen()
    {
        ClsCurrencyExchangeMainScreen::ShowCurrenciesMenue();
    }
    static void _Logout()
    {
        CurrentUser = ClsBankUsers::Find("", "");
    }
    static void _PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case enMainMenueOptions::eListClients:
        {
            system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenueOptions::eAddNewClient:
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eDeleteClient:
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eUpdateClient:
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eFindClient:
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eShowTransactionsMenue:
            system("cls");
            _ShowTransactionsMenue();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eManageUsers:
            system("cls");
            _ShowManageUsersMenue();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eLoginRegister:
            system("cls");
            _ShowLoginRegisterScreen();
            _GoBackToMainMenue();
            break;
        case enMainMenueOptions::eCurrencyExchange:
            system("cls");
            _CurrencyExchangeScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eExit:
            system("cls");
            _Logout();
            break;
        }

    }
public:
        static void ShowMainMenue()
        {

            system("cls");
            _DrawScreenHeader("Main Screen");

            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t\t\tMain Menue\n";
            cout << setw(37) << left << "" << "===========================================\n";
            cout << setw(37) << left << "" << "\t[1] Show client list.\n";
            cout << setw(37) << left << "" << "\t[2] Add new client.\n";
            cout << setw(37) << left << "" << "\t[3] Delete client.\n";
            cout << setw(37) << left << "" << "\t[4] Update client Info.\n";
            cout << setw(37) << left << "" << "\t[5] Find client.\n";
            cout << setw(37) << left << "" << "\t[6] Transactions.\n";
            cout << setw(37) << left << "" << "\t[7] Manage users.\n";
            cout << setw(37) << left << "" << "\t[8] Login register.\n";
            cout << setw(37) << left << "" << "\t[9] Currency exchange.\n";
            cout << setw(37) << left << "" << "\t[10] Logout.\n";
            cout << setw(37) << left << "" << "===========================================\n";

            _PerfromMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
        }
};

