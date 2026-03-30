#pragma once
class ClsAddNewClientsScreen : protected ClsScreen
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
	static void _ReadClientInfo(ClsBankClient& Client)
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
	static void _ReadNewClientInfo()
	{
		string AccountNumber;
		cout << "Enter Account number: ";
		AccountNumber = ClsInputValidate<string>::ReadString();

		while (ClsBankClient::IsClientExist(AccountNumber))
		{
			cout << "The Account Number is already exist, Please enter another number: ";
			AccountNumber = ClsInputValidate<string>::ReadString();
		}


		ClsBankClient Client = ClsBankClient::GetNewClientObject(AccountNumber);
		_ReadClientInfo(Client);
		Client.Save();


		ClsBankClient::enSaveResult SaveResult;
		SaveResult = Client.Save();


		switch (SaveResult)
		{
		case  ClsBankClient::enSaveResult::svSucceeded:
		{
			cout << "\nAccount Addeded Successfully :-)\n";
			_PrintClient(Client);
			break;
		}
		case ClsBankClient::enSaveResult::svFaildEmptyObject:
		{
			cout << "\nError account was not saved because it's Empty";
			break;

		}
		case ClsBankClient::enSaveResult::svFaildAccountNumberExists:
		{
			cout << "\nError account was not saved because account number is used!\n";
			break;

		}
		}
	}
public:

	static void _AddNewClientInfo()
	{
		if (!CheckAccessRights(ClsBankUsers::enPermissions::pAddNewClient))
		{
			return;
		}
		_DrawScreenHeader("Add new client");
		_ReadNewClientInfo();
	}
};

