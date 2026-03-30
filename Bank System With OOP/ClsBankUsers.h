#pragma once
#include "ClsPerson.h"
#include "ClsString.h"
#include <vector>
#include <string>
#include <fstream>
#include "ClsUtility.h"
#include "ClsDate.h"
class ClsBankUsers : public ClsPerson
{
public:
	struct  stLoginRegisterRecord;
private:
	enum enUserMode { enEmpty = 0, enUpdate = 1, enAddNew = 2 };
	enUserMode _Mode;
	string _UserName;
	string _Password;
	int _Permissions;
	bool _MarkedForDelete = false;

	static ClsBankUsers _ConvertLinetoUserObject(string& Line, const string& Seperator = "#//#")
	{
		vector<string> vUserData;
		vUserData = ClsString::SplitString(Line, Seperator);
		if (vUserData.size() != 7)
		{
			return _GetEmptyUserObject();
		}
		return ClsBankUsers(enUserMode::enUpdate, vUserData[0], vUserData[1], vUserData[2], vUserData[3], vUserData[4], ClsUtility::DecryptText(vUserData[5],20), stoi(vUserData[6]));
	}

	static ClsBankUsers _GetEmptyUserObject()
	{
		return ClsBankUsers(enUserMode::enEmpty, "", "", "", "", "", "", 0);
	}

	static  vector <ClsBankUsers> _LoadUsersDataFromFile()
	{

		vector <ClsBankUsers> vUsers;

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				ClsBankUsers User = _ConvertLinetoUserObject(Line);

				vUsers.push_back(User);
			}

			MyFile.close();

		}

		return vUsers;
	}

	static string _ConvertUserObjectToLine(ClsBankUsers& User, string Seperator = "#//#")
	{

		string UserRecord = "";
		UserRecord += User.FirstName + Seperator;
		UserRecord += User.LastName + Seperator;
		UserRecord += User.Email + Seperator;
		UserRecord += User.Phone + Seperator;
		UserRecord += User.UserName + Seperator;
		UserRecord += ClsUtility::EncryptText(User.Password,20) + Seperator;
		UserRecord += to_string(User.Permissions);

		return UserRecord;

	}

	static void _SaveUsersDataToFile(vector <ClsBankUsers> vUsers)
	{

		fstream MyFile;
		MyFile.open("Users.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (ClsBankUsers U : vUsers)
			{
				if (U._MarkedForDelete == false)
				{
					//we only write records that are not marked for delete.  
					DataLine = _ConvertUserObjectToLine(U);
					MyFile << DataLine << endl;

				}

			}

			MyFile.close();

		}

	}

	void _Update()
	{
		vector <ClsBankUsers> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (ClsBankUsers& U : _vUsers)
		{
			if (U.UserName == UserName)
			{
				U = *this;
				break;
			}

		}

		_SaveUsersDataToFile(_vUsers);

	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	string _PrepareLogInRecord(string Separator = "#//#")
	{
		string LoginData = "";

		LoginData += ClsDate::GetSystemDateTimeString() + Separator;

		LoginData += UserName + Separator;
		LoginData += ClsUtility::EncryptText(Password, 20)+Separator;
		LoginData += to_string(Permissions);

		return LoginData;

	}

	static stLoginRegisterRecord _ConvertStringToStruct(string Line, string Seperator = "#//#")
	{
		stLoginRegisterRecord VData;
		vector <string> VString = ClsString::SplitString(Line, Seperator);

		VData.DateTime = VString[0];
		VData.Username = VString[1];
		VData.Password = ClsUtility::DecryptText(VString[2], 20);
		VData.Permissions = stoi(VString[3]);
		return VData;
	}

public:
	struct  stLoginRegisterRecord
	{
		string DateTime;
		string Username;
		string Password;
		int Permissions;
	};

	enum enPermissions {
		eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
		pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pLogRegister = 64, pManageUsers = 128
	};

	ClsBankUsers(enUserMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName, string Password, int Permissions) :
		ClsPerson(FirstName, LastName, Email, Phone),
		_Mode(Mode),
		_UserName(UserName),
		_Password(Password),
		_Permissions(Permissions)
	{};

	string GetUserName()const
	{
		return _UserName;
	}

	void SetUserName(const string& UserName)
	{
		_UserName = UserName;
	}

	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;
	void SetPassword(const string& Password)
	{
		_Password = Password;
	}

	string GetPassword()
	{
		return _Password;
	}
	__declspec(property(get = GetPassword, put = SetPassword)) string Password;
	void SetPermissions(const int Permissions)
	{
		_Permissions = Permissions;
	}

	int GetPermissions()
	{
		return _Permissions;
	}
	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;
	bool IsEmpty()
	{
		return (_Mode == enUserMode::enEmpty);
	}

	static ClsBankUsers Find(const string& UserName, string Password = "")
	{
		fstream UserFile;
		UserFile.open("Users.txt", ios::in);

		if (UserFile.is_open())
		{
			string Line;
			while (getline(UserFile, Line))
			{
				ClsBankUsers User = _ConvertLinetoUserObject(Line);
				if (User.GetUserName() == UserName && (Password == "" || User.GetPassword() == Password))
				{
					UserFile.close();
					return User;
				}
			}

			UserFile.close();
		}

		return _GetEmptyUserObject();
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };
	enSaveResults Save()
	{

		switch (_Mode)
		{
		case enUserMode::enEmpty:
		{
			if (IsEmpty())
			{
				return enSaveResults::svFaildEmptyObject;
			}

			break;
		}

		case enUserMode::enUpdate:
		{
			_Update();
			return enSaveResults::svSucceeded;
		}

		case enUserMode::enAddNew:
		{
			//This will add new record to file or database
			if (ClsBankUsers::IsUserExist(_UserName))
			{
				return enSaveResults::svFaildUserExists;
			}
			else
			{
				_AddNew();
				//We need to set the mode to update after add new
				_Mode = enUserMode::enUpdate;
				return enSaveResults::svSucceeded;
			}

			break;
		}
		}
		return enSaveResults::svFaildUserExists;
	}

	static bool IsUserExist(string UserName)
	{

		ClsBankUsers User = ClsBankUsers::Find(UserName);
		return (!User.IsEmpty());
	}

	bool Delete()
	{
		vector <ClsBankUsers> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (ClsBankUsers& U : _vUsers)
		{
			if (U.UserName == _UserName)
			{
				U._MarkedForDelete = true;
				break;
			}

		}

		_SaveUsersDataToFile(_vUsers);

		*this = _GetEmptyUserObject();

		return true;

	}

	static ClsBankUsers GetAddNewUserObject(string UserName)
	{
		return ClsBankUsers(enUserMode::enAddNew, "", "", "", "", UserName, "", 0);
	}

	static vector <ClsBankUsers> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	bool IsPermitted(enPermissions Permission)
	{
		if (Permissions == enPermissions::eAll)
		{
			return true;
		}

		if ((Permissions & Permission) == Permission)
		{
			return true;
		}

		return false;
	}

	void  RegisterLogins()
	{
		fstream RegisterLoginsFile;

		RegisterLoginsFile.open("RegisterLogins.txt", ios::app);

		if (RegisterLoginsFile.is_open())
		{
			string LoginData = _PrepareLogInRecord();

			RegisterLoginsFile << LoginData << endl;
			RegisterLoginsFile.close();
		}
	}

	static vector <stLoginRegisterRecord> GetLoginRegisterList()
	{
		fstream RegisterLoginsFile;
		vector <stLoginRegisterRecord> VRegisterLogins;
		RegisterLoginsFile.open("RegisterLogins.txt", ios::in);

		if (RegisterLoginsFile.is_open())
		{
			string Line;
			stLoginRegisterRecord StRegisterData;
			while (getline(RegisterLoginsFile, Line))
			{
				StRegisterData = _ConvertStringToStruct(Line);
				VRegisterLogins.push_back(StRegisterData);
			}

			RegisterLoginsFile.close();
		}

		return VRegisterLogins;
	}
};