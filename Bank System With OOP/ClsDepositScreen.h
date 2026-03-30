#pragma once
class ClsDepositScreen : protected ClsScreen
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

	static void DepositScreen()
	{
		_DrawScreenHeader("Deposit Screen");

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
		cout << "Please enter the amount you want to deposit: ";
		Amount = ClsInputValidate<double>::ReadNumber();

		cout << "Are you sure you want to perform this transaction? [Y/N] ";
		cin >> Q;

		if (Q == 'y' || Q == 'Y')
		{
			Client.Deposit(Amount);
			cout << "\n\nThe amount deposited successfully" << endl;
			cout << "new balance is " << Client.AccountBalance << endl;
		}
		else
		{
			cout << "\nThat transaction has been cancelled...." << endl;
		}
	}
};

