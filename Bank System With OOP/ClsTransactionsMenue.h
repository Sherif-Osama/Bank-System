#pragma once
#include "ClsDepositScreen.h"
#include "ClsWithdrawScreen.h"
#include "ClsTotalBalancesScreen.h"
#include "ClsTransferScreen.h"
#include "ClsTransfersLogScreen.h"
class ClsTransactionsMenue : protected ClsScreen
{
private:
    enum enTransactionsMenueOptions {
        eDeposit = 1, eWithdraw = 2,
        eShowTotalBalance = 3, eTransfer = 4, eTransfersLog = 5 ,eShowMainMenue = 6
    };
    static short _ReadTransactionsMenueOption()
    {
        cout << "\t\t\t\t\tPlease enter choice Bettwin [1:6] ";
        short OptionsNumber = ClsInputValidate<short>::ReadNumberBetween(1, 6);

        return OptionsNumber;
    }
    static void _ShowDepositScreen()
    {
        ClsDepositScreen::DepositScreen();
    }
    static void _ShowWithdrawScreen()
    {
        ClsWithdrawScreen::WithdrawScreen();
    }
    static void _ShowTotalBalancesScreen()
    {
        ClsTotalBalancesScreen::TotalBalancesScreen();
    }
    static void _TransferScreen()
    {
        ClsTransferScreen::ShowTransferScreen();
    }
    static void _TransfersLogScreen()
    {
        ClsTransfersLogScreen::ShowTransfersLogScreen();
    }
    static void _GoBackToTransactionsMenue()
    {
        cout << "\n\nPress any key to go back to Transactions Menue...";
        system("pause>0");
        ShowTransactionsMenue();
    }
    static void _PerfromTransactionsMenue(enTransactionsMenueOptions TransactionsMenueOption)
    {
        switch (TransactionsMenueOption)
        {
        case enTransactionsMenueOptions::eDeposit:
        {
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionsMenue();
            break;
        }

        case enTransactionsMenueOptions::eWithdraw:
        {
            system("cls");
            _ShowWithdrawScreen();
            _GoBackToTransactionsMenue();
            break;
        }

        case enTransactionsMenueOptions::eShowTotalBalance:
        {
            system("cls");
            _ShowTotalBalancesScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eTransfer:
        {
            system("cls");
            _TransferScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eTransfersLog:
        {
            system("cls");
            _TransfersLogScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eShowMainMenue:
        {
            //do nothing here the main screen will handle it :-) ;
        }
        }
    }
public:
    static void ShowTransactionsMenue()
    {
        system("cls");
        if (!CheckAccessRights(ClsBankUsers::enPermissions::pTranactions))
        {
            return;
        }
        _DrawScreenHeader("Transactions screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t Transactions menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balances.\n";
        cout << setw(37) << left << "" << "\t[4] Transfer.\n";
        cout << setw(37) << left << "" << "\t[5] Transfers Log.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromTransactionsMenue((enTransactionsMenueOptions)_ReadTransactionsMenueOption());
    }
};

