#pragma once
class ClsAddNewUser : protected ClsScreen
{
private:
	static void _PrintUser(ClsBankUsers User)
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << User.FirstName;
		cout << "\nLastName    : " << User.LastName;
		cout << "\nFull Name   : " << User.FullName();
		cout << "\nEmail       : " << User.Email;
		cout << "\nPhone       : " << User.Phone;
		cout << "\nUser Name   : " << User.UserName;
		cout << "\nPassword    : " << User.Password;
		cout << "\nPermissions : " << User.Permissions;
		cout << "\n___________________\n";

	}
	static int _ReadPermissionsToSet()
	{

		int Permissions = 0;
		char Answer = 'n';


		cout << "\nDo you want to give full access? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			return -1;
		}

		cout << "\nDo you want to give access to : \n ";

		cout << "\nShow Client List? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{


			Permissions += ClsBankUsers::enPermissions::pListClients;
		}

		cout << "\nAdd New Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += ClsBankUsers::enPermissions::pAddNewClient;
		}

		cout << "\nDelete Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += ClsBankUsers::enPermissions::pDeleteClient;
		}

		cout << "\nUpdate Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += ClsBankUsers::enPermissions::pUpdateClients;
		}

		cout << "\nFind Client? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += ClsBankUsers::enPermissions::pFindClient;
		}

		cout << "\nTransactions? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += ClsBankUsers::enPermissions::pTranactions;
		}

		cout << "\nManage Users? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += ClsBankUsers::enPermissions::pManageUsers;
		}

		cout << "\nShow Login Register? y/n? ";
		cin >> Answer;
		if (Answer == 'y' || Answer == 'Y')
		{
			Permissions += ClsBankUsers::enPermissions::pLogRegister;
		}
		return Permissions;

	}
	static void _ReadUserInfo(ClsBankUsers& User)
	{
		cout << "\nEnter FirstName: ";
		User.FirstName = ClsInputValidate<string>::ReadString();

		cout << "\nEnter LastName: ";
		User.LastName = ClsInputValidate<string>::ReadString();

		cout << "\nEnter Email: ";
		User.Email = ClsInputValidate<string>::ReadString();

		cout << "\nEnter Phone: ";
		User.Phone = ClsInputValidate<string>::ReadString();

		cout << "\nEnter Password: ";
		User.Password = ClsInputValidate<string>::ReadString();

		cout << "\nEnter Permission: ";
		User.Permissions = _ReadPermissionsToSet();
	}
	static void _ReadNewUserInfo()
	{
		string UserName;
		cout << "Enter userName: ";
		UserName = ClsInputValidate<string>::ReadString();

		while (ClsBankUsers::IsUserExist(UserName))
		{
			cout << "The userName is already exist, Please enter another userName: ";
			UserName = ClsInputValidate<string>::ReadString();
		}


		ClsBankUsers User = ClsBankUsers::GetAddNewUserObject(UserName);
		_ReadUserInfo(User);
		User.Save();


		ClsBankUsers::enSaveResults SaveResult;
		SaveResult = User.Save();


		switch (SaveResult)
		{
		case  ClsBankUsers::enSaveResults::svSucceeded:
		{
			cout << "\nUser Addeded Successfully :-)\n";
			_PrintUser(User);
			break;
		}
		case ClsBankUsers::enSaveResults::svFaildEmptyObject:
		{
			cout << "\nError account was not saved because it's Empty";
			break;

		}
		case ClsBankUsers::enSaveResults::svFaildUserExists:
		{
			cout << "\nError user was not saved because username is used!\n";
			break;

		}
		}
	}
public:

	static void _AddNewUserInfo()
	{
		_DrawScreenHeader("Add new user");
		_ReadNewUserInfo();
	}
};

