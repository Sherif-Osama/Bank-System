#pragma once
class ClsDeleteClientScreen : protected ClsScreen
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
	static string  _ReadAccountNumber()
	{
		cout << "Please enter the number of AccountNumber you want to delete : ";
		string AccountNumber = ClsInputValidate<string>::ReadString();
		while (!ClsBankClient::IsClientExist(AccountNumber))
		{
			cout << "The account with number " << AccountNumber << "is not exist, Please enter anothe account number : ";
			AccountNumber = ClsInputValidate<string>::ReadString();
		}

		return AccountNumber;
	}
public:


	static void DeleteClient()
	{
		if (!CheckAccessRights(ClsBankUsers::enPermissions::pDeleteClient))
		{
			return;
		}
		_DrawScreenHeader("Delete Client");
		string AccountNumber = _ReadAccountNumber();
		ClsBankClient Client = ClsBankClient::Find(AccountNumber);
		char Q = ' ';
		_PrintClient(Client);

		cout << "Do you want to delete this client? [y/n] ";
		cin >> Q;

		if (Q == 'y' || Q == 'Y')
		{
			Client.Delete();
			cout << "\nAccount dalated Successfully....." << endl;
			_PrintClient(Client);
		}
	};
};

