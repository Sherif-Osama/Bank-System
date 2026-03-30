#pragma once
class ClsUpdateClientScreen : protected ClsScreen
{
private:
	static void _PrintClient(ClsBankClient& Client)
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
	static string _ReadAccountNumber()
	{
		string AccountNumber;
		cout << "Please enter the number of account you want to update : ";
		AccountNumber = ClsInputValidate<string>::ReadString();

		while (!ClsBankClient::IsClientExist(AccountNumber))
		{
			cout << "The account number is not exist, enter anothe account number";
			AccountNumber = ClsInputValidate<string>::ReadString();
		}

		return AccountNumber;
	}
	static void _ReadNewClientData(ClsBankClient& Client)
	{
		cout << "Enter your first name: ";
		Client.FirstName = ClsInputValidate<string>::ReadString();

		cout << "Enter your lost name: ";
		Client.LastName = ClsInputValidate<string>::ReadString();

		cout << "Enter your email: ";
		Client.Email = ClsInputValidate<string>::ReadString();

		cout << "Enter your phone number: ";
		Client.Phone = ClsInputValidate<string>::ReadString();

		cout << "Enter password: ";
		Client.PinCode = ClsInputValidate<string>::ReadString();

		cout << "Enter account balance: ";
		Client.AccountBalance = ClsInputValidate<double>::ReadNumber();

	}
public:


	static void UpdateClientData()
	{
		if (!CheckAccessRights(ClsBankUsers::enPermissions::pUpdateClients))
		{
			return;
		}
		_DrawScreenHeader("Update Client Data");

		string AccountNumber = _ReadAccountNumber();

		ClsBankClient Client = ClsBankClient::Find(AccountNumber);

		_PrintClient(Client);

		char Q;
		cout << "Do you want to updata this client? [y/n] ";
		cin >> Q;
		_ReadNewClientData(Client);
		if (Q == 'y' || Q == 'Y')
		{
			Client.Save();
			cout << "\nAccount updated Successfully....." << endl;
			_PrintClient(Client);
		}
		
	}
};

