#pragma once
#include "ClsListUsersScreen.h"
#include "ClsBankUsers.h"
#include "ClsAddNewUser.h"
#include "ClsDeleteUserScreen.h"
#include "ClsUpdateUserScreen.h"
#include "ClsFindUserScreen.h"
class ClsManageUsersScreen : protected ClsScreen
{
private:
    enum enManageUsersMenueOptions {
        eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3,
        eUpdateUser = 4, eFindUser = 5, eMainMenue = 6
    };
    static void _GoBackToManageUsersMenue()
    {
        cout << "\n\nPress any key to go back to Manage Users Menue...";
        system("pause>0");
        ShowManageUsersMenue();
    }
    static void _ShowListUsersScreen()
    {
        ClsListUsersScreen::ShowUsersList();

    }
    static void _ShowAddNewUserScreen()
    {
        ClsAddNewUser::_AddNewUserInfo();
    }
    static void _ShowDeleteUserScreen()
    {
        ClsDeleteUserScreen::DeleteUserScreen();
    }
    static void _ShowUpdateUserScreen()
    {
        ClsUpdateUserScreen::UpdateUserScreen();

    }
    static void _ShowFindUserScreen()
    {
        ClsFindUserScreen::FindUserScreen();
    }
    static short ReadManageUsersMenueOption()
    {
        cout << "\t\t\t\t\tPlease enter choice Bettwin [1:6] ";
        short OptionsNumber = ClsInputValidate<short>::ReadNumberBetween(1, 8);

        return OptionsNumber;
    }
    static void _PerformManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOption)
    {

        switch (ManageUsersMenueOption)
        {
        case enManageUsersMenueOptions::eListUsers:
        {
            system("cls");
            _ShowListUsersScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eAddNewUser:
        {
            system("cls");
            _ShowAddNewUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eDeleteUser:
        {
            system("cls");
            _ShowDeleteUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eUpdateUser:
        {
            system("cls");
            _ShowUpdateUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eFindUser:
        {
            system("cls");

            _ShowFindUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eMainMenue:
        {
            //do nothing here the main screen will handle it :-) ;
        }
        }
    }
public:
    static void ShowManageUsersMenue()
    {
        system("cls");
        if (!CheckAccessRights(ClsBankUsers::enPermissions::pManageUsers))
        {
            return;
        }
        _DrawScreenHeader("Manage Users Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tManage Users\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Users.\n";
        cout << setw(37) << left << "" << "\t[2] Add New User.\n";
        cout << setw(37) << left << "" << "\t[3] Delete User.\n";
        cout << setw(37) << left << "" << "\t[4] Update User.\n";
        cout << setw(37) << left << "" << "\t[5] Find User.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";
        _PerformManageUsersMenueOption((enManageUsersMenueOptions)ReadManageUsersMenueOption());
    }
};

