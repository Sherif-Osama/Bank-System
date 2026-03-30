#pragma once
#include "ClsScreen.h"
class ClsTransferScreen : protected ClsScreen
{
private:
	static void _PrintClientInfo(const ClsBankClient& Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nAcc. Number : " << Client.GetAccountNumber();
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";
	}
	static double _ReadAmount(const ClsBankClient& SourceClient)
	{
		double Amount = 0;
		cout << "\nEnter transfer amount: ";
		Amount = ClsInputValidate<double>::ReadNumber();

		while (Amount > SourceClient.AccountBalance || Amount < 0)
		{
			cout << "Amount exceeds the available balance, enter another amount: ";
			Amount = ClsInputValidate<double>::ReadNumber();
		}
		return Amount;
	}
	static string _ReadAccountNumber(string Prompt, string NumberOfDestinationAccount = " ")
	{
		string AccountNumber = "";
		cout << Prompt;
		AccountNumber = ClsInputValidate<string>::ReadString();

		while (!ClsBankClient::IsClientExist(AccountNumber) || AccountNumber == NumberOfDestinationAccount)
		{
			if (AccountNumber == NumberOfDestinationAccount)
				cout << "\nYou can't transfer to the same account. Enter a different one: ";
			else
				cout << "\nAccount does not exist. Enter another account: ";

			AccountNumber = ClsInputValidate<string>::ReadString();
		}


		return AccountNumber;
	}
public:

	static void ShowTransferScreen()
	{
		_DrawScreenHeader("Transfer");

		string From = "Please enter the Account number to Transfer from: ";
		ClsBankClient SourceClient = ClsBankClient::Find(_ReadAccountNumber(From));
		_PrintClientInfo(SourceClient);



		string To = "Please enter the Account number to Transfer to: ";
		ClsBankClient DestinationClient = ClsBankClient::Find(_ReadAccountNumber(To, SourceClient.GetAccountNumber()));
		_PrintClientInfo(DestinationClient);


		double Amount = _ReadAmount(SourceClient);
		char Answer = 'n';
		cout << "Are you sure you want to perform this operation?[y/n] : ";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			if (SourceClient.Transfer(Amount, DestinationClient, CurrentUser.UserName))
			{

				cout << "\nTransfer done successfully\n";
			}
			else
			{
				cout << "\nTransfer Failed \n";
			}
		}
		else
		{
			cout << "\nThis transaction has been cancelled....\n";
		}

		_PrintClientInfo(SourceClient);
		_PrintClientInfo(DestinationClient);
	}
};