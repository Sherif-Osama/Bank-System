#pragma once
class ClsFindUserScreen : protected ClsScreen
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
        cout << "\nUserName    : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________\n";

    }
public:

	static void FindUserScreen()
	{
		_DrawScreenHeader("Find user");

		cout << "Please enter username : ";
		string Username = ClsInputValidate<string>::ReadString();

		while (!ClsBankUsers::IsUserExist(Username))
		{
			cout << "The user does not Exist, Please enter another username: ";
			Username = ClsInputValidate<string>::ReadString();
		}

        ClsBankUsers User = ClsBankUsers::Find(Username);

        if (!User.IsEmpty())
        {
            cout << "\nUser Found :-)\n";
        }
        else
        {
            cout << "\nUser Was not Found :-(\n";
        }

        _PrintUser(User);

	}



};

