#pragma once
class ClsFindClientScreen : protected ClsScreen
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
public:

	static void FindClient()
	{
		if (!CheckAccessRights(ClsBankUsers::enPermissions::pFindClient))
		{
			return;
		}
		_DrawScreenHeader("Find Client");
		string AccountNumber;
		cout << "Please enter account number : ";
		AccountNumber = ClsInputValidate<string>::ReadString();

		while (!ClsBankClient::IsClientExist(AccountNumber))
		{
			cout << "this Account number is not exist, Please enter account number: ";
			AccountNumber = ClsInputValidate<string>::ReadString();
		}

		ClsBankClient Client = ClsBankClient::Find(AccountNumber);


		ClsBankClient Client1 = ClsBankClient::Find(AccountNumber);

		if (!Client1.IsEmpty())
		{
			cout << "\nClient Found :-)\n";
		}
		else
		{
			cout << "\nClient Was not Found :-(\n";
		}


		_PrintClient(Client);

	}
};

