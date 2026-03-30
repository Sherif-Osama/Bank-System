#pragma once
class ClsWithdrawScreen : protected ClsScreen
{
private:
	static void _PrintClient(ClsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << Client.FirstName;
		cout << "\nLastName    : " << Client.LastName;
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nEmail       : " << Client.Email;
		cout << "\nPhone       : " << Client.Phone;
		cout << "\nAcc. Number : " << Client.GetAccountNumber();
		cout << "\nPassword    : " << Client.PinCode;
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";
	}
public:

	static void WithdrawScreen()
	{
		_DrawScreenHeader("Withdraw Screen");

		cout << "Please enter the Account Number: ";
		string AccountNumber = ClsInputValidate<string>::ReadString();

		while (!ClsBankClient::IsClientExist(AccountNumber))
		{
			cout << "the Account with number , " << AccountNumber << " does not Exist, Please enter another account : ";
			AccountNumber = ClsInputValidate<string>::ReadString();
		}

		ClsBankClient Client = ClsBankClient::Find(AccountNumber);
		_PrintClient(Client);
		double Amount = 0;
		char Q = ' ';
		cout << "Please enter the amount you want to Withdraw: ";
		Amount = ClsInputValidate<double>::ReadNumber();

		if (Client.Withdraw(Amount))
		{
			cout << "Are you sure you want to perform this transaction? [Y/N] ";
			cin >> Q;
			if (Q == 'y' || Q == 'y')
			{
				cout << "\n\nThe amount Withdrawn successfully" << endl;
				cout << "new balance is " << Client.AccountBalance << endl;
			}
			else
			{
				cout << "\nThat transaction has been cancelled...." << endl;
			}
		}
		else
		{
			cout << "\nCannot withdraw, Insuffecient Balance!\n";
			cout << "\nAmout to withdraw is: " << Amount;
			cout << "\nYour Balance is: " << Client.AccountBalance;
		}
	}
};