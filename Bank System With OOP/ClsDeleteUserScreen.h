#pragma once
class ClsDeleteUserScreen : protected ClsScreen
{
private:
	static string  _ReadUserName()
	{
		cout << "Please enter the Username for user you want to deleted : ";
		string UserName = ClsInputValidate<string>::ReadString();

		while (!ClsBankUsers::IsUserExist(UserName))
		{
			cout << "This user is not exist Please enter another username : ";
			UserName = ClsInputValidate<string>::ReadString();
		}

		return UserName;
	}
	static void _PrintUserCard(ClsBankUsers User)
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
public:

	static void DeleteUserScreen()
	{
		_DrawScreenHeader("Delete User");

		string UserName = _ReadUserName();

		ClsBankUsers User = ClsBankUsers::Find(UserName);

		_PrintUserCard(User);

		char Q;
		cout << "Are you sure you want to delete this user? [y/n] : ";
		cin >> Q;

		if (Q == 'y' || Q == 'Y')
		{
			if (User.Delete())
			{
				cout << "The user Deleted Successfully...." << endl;
				_PrintUserCard(User);
			}
			else
			{
				cout << "\nError User Was not Deleted\n";
			}
		}
		else
		{
			cout << "\nThe event has been canceled..\n";
		}
	}
};

