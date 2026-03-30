#pragma once
#include "ClsPerson.h"
#include "ClsString.h"
#include <vector>
#include <string>
#include <fstream>
class ClsBankClient : public ClsPerson
{
public:
    struct StTransfersData;
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNew = 2 };
    enMode _ClientMode;
    string _AccountNumber;
    string _PinCode;
    double _AccountBalance;
    bool _MarkedForDelete = false;

    static ClsBankClient _ConvertLinetoClientObject(string Line, string Seperator = "#//#")
    {
        vector<string> vClientData = ClsString::SplitString(Line, Seperator);

        return ClsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3], vClientData[4], vClientData[5], stof(vClientData[6]));
    }

    static string _ConvertClientObjectToLine(ClsBankClient& Client, string Seperator = "#//#")
    {
        string Line = "";

        Line += Client.FirstName + Seperator;
        Line += Client.LastName + Seperator;
        Line += Client.Email + Seperator;
        Line += Client.Phone + Seperator;
        Line += Client.GetAccountNumber() + Seperator;
        Line += Client.PinCode + Seperator;
        Line += to_string(Client.AccountBalance);

        return Line;
    }

    static vector<ClsBankClient> _LoadDataFromFile()
    {
        fstream ClientsFile;

        vector<ClsBankClient> VClientsData;
        ClientsFile.open("Client.txt", ios::in);

        if (ClientsFile.is_open())
        {
            string Line;

            while (getline(ClientsFile, Line))
            {
                ClsBankClient Client = _ConvertLinetoClientObject(Line);

                VClientsData.push_back(Client);
            }

            ClientsFile.close();
        }

        return VClientsData;
    }

    static void _SaveClientDataToFile(vector <ClsBankClient>& VClientsData)
    {
        fstream ClientsFile;

        ClientsFile.open("Client.txt", ios::out);

        if (ClientsFile.is_open())
        {
            string Line;

            for (ClsBankClient& Client : VClientsData)
            {
                if (!Client._MarkedForDelete)
                {
                    Line = _ConvertClientObjectToLine(Client);
                    ClientsFile << Line << endl;
                }

            }

            ClientsFile.close();
        }
    }

    void _AddDataLineToFile(string ClientData)
    {
        fstream ClientsFile;

        ClientsFile.open("Client.txt", ios::app);

        if (ClientsFile.is_open())
        {
            ClientsFile << ClientData << endl;

            ClientsFile.close();
        }
    }

    void _UpDate()
    {
        vector<ClsBankClient> VClientsData;

        VClientsData = _LoadDataFromFile();

        for (ClsBankClient& C : VClientsData)
        {
            if (C.GetAccountNumber() == GetAccountNumber())
            {
                C = *this;
                break;
            }
        }

        _SaveClientDataToFile(VClientsData);

    }

    void _AddNewClient()
    {
        _AddDataLineToFile(_ConvertClientObjectToLine(*this));
    }

    static ClsBankClient _GetEmptyClientObject()
    {
        return ClsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static ClsBankClient _GetNewClientObject()
    {
        return ClsBankClient(enMode::UpdateMode, "", "", "", "", "", "", 0);
    }

    string _TransfersRecord(double Amount, ClsBankClient DestinationClient, string& Username, string Seperator = "#//#")
    {
        string Line = "";

        Line += ClsDate::GetSystemDateTimeString() + Seperator;
        Line += _AccountNumber + Seperator;
        Line += DestinationClient.GetAccountNumber() + Seperator;
        Line += to_string(Amount) + Seperator;
        Line += to_string(AccountBalance) + Seperator;
        Line += to_string(DestinationClient.AccountBalance) + Seperator;
        Line += Username;

        return Line;

    }

    void  _TransferRegister(double Amount,const ClsBankClient& DestinationClient,string& Username)
    {
        fstream TransfersLogFile;

        TransfersLogFile.open("TransfersLog.txt" , ios::app);

        if (TransfersLogFile.is_open())
        {
            string TransfersLine = _TransfersRecord(Amount, DestinationClient,Username);

            TransfersLogFile << TransfersLine << endl;

            TransfersLogFile.close();
        }
    }

    static StTransfersData _ConvertStringToStruct(string Line, string Seperator = "#//#")
    {
        StTransfersData VData;
        vector <string> VString = ClsString::SplitString(Line, Seperator);

        VData.DateTime = VString[0];
        VData.SAccountNumber = VString[1];
        VData.DeAccountNumber = VString[2];
        VData.Amount = stod(VString[3]);
        VData.SAccountBalance= stoi(VString[4]);
        VData.DeAccountBalance = stoi(VString[5]);
        VData.Username = VString[6];

        return VData;
    }

public:
    struct StTransfersData
    {
        string DateTime;
        string SAccountNumber;
        string DeAccountNumber;
        double Amount;
        int SAccountBalance;
        int DeAccountBalance;
        string Username;
    };
    ClsBankClient(enMode ClientMode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance)
        : ClsPerson(FirstName, LastName, Email, Phone),
        _ClientMode(ClientMode),
        _AccountNumber(AccountNumber),
        _PinCode(PinCode),
        _AccountBalance(AccountBalance)
    {};
    string GetAccountNumber() const
    {
        return _AccountNumber;
    }
    void SetPinCode(const string& PinCode)
    {
        _PinCode = PinCode;
    }
    string GetPinCode() const
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;
    void SetAccountBalance(double AccountBalance)
    {
        _AccountBalance = AccountBalance;
    }
    double GetAccountBalance() const
    {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) double AccountBalance;
    bool IsEmpty() const
    {
        return (_ClientMode == enMode::EmptyMode);
    }
    static ClsBankClient Find(const string& AccountNumber, const string& PinCode = "")
    {
        fstream ClientsFile("Client.txt", ios::in);
        if (!ClientsFile.is_open()) return _GetEmptyClientObject();

        string Line;
        while (getline(ClientsFile, Line))
        {
            ClsBankClient Client = _ConvertLinetoClientObject(Line);
            if (Client.GetAccountNumber() == AccountNumber &&
                (PinCode == "" || Client.GetPinCode() == PinCode))
            {
                ClientsFile.close();
                return Client;
            }
        }

        ClientsFile.close();
        return _GetEmptyClientObject();
    }
    static bool IsClientExist(const string& AccountNumber)
    {
        ClsBankClient Client = ClsBankClient::Find(AccountNumber);

        return (!Client.IsEmpty());
    }
    enum enSaveResult { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2 };
    static ClsBankClient GetNewClientObject(string AccountNumber)
    {
        return ClsBankClient(enMode::AddNew, "", "", "", "", AccountNumber, "", 0);
    }
    enSaveResult Save()
    {
        switch (_ClientMode)
        {
            case enMode::EmptyMode:
            {
                return enSaveResult::svFaildEmptyObject;
                break;
            }
            case enMode::UpdateMode:
            {
                _UpDate();
                return enSaveResult::svSucceeded;
                break;
            }
            case enMode::AddNew:
            {
                if (IsClientExist(_AccountNumber))
                {
                    return enSaveResult::svFaildAccountNumberExists;
                    break;
                }

                _AddNewClient();
                _ClientMode = enMode::UpdateMode;
                return enSaveResult::svSucceeded;
                break;
            }
        }

        return enSaveResult::svSucceeded;
    }
    void Delete()
    {
        
        fstream ClientsFile;

        vector<ClsBankClient> VClientsData;
        VClientsData = _LoadDataFromFile();


            for (ClsBankClient& Client : VClientsData)
            {
                if (Client.GetAccountNumber() == _AccountNumber)
                {
                    Client._MarkedForDelete = true;
                    break;
                }
            }

            _SaveClientDataToFile(VClientsData);
        *this = _GetEmptyClientObject();
    }
    static vector <ClsBankClient> GetClientsList()
    {
            return _LoadDataFromFile();
    }
    static double GetTotalBalances()
    {
        vector<ClsBankClient> VClints = GetClientsList();

        double TotalBalances = 0;

        for (ClsBankClient& Clients : VClints)
        {
            TotalBalances += Clients.AccountBalance;
        }

        return TotalBalances;
    }
    void Deposit(double Amount)
    {
        _AccountBalance += Amount;
        Save();
    }
    bool Withdraw(double Amount)
    {
        if (Amount > _AccountBalance || Amount < 0)
        {
            return false;
        }
        else
        {
            _AccountBalance -= Amount;
            Save();
            return true;
        }

    }
    bool Transfer(double Amount, ClsBankClient& DestinationClient, string Username)
    {
        if (!Withdraw(Amount))
        {
            return false;
        }
        else
        {
            DestinationClient.Deposit(Amount);
            _TransferRegister(Amount,DestinationClient, Username);
            return true;
        }
    }
    static vector <StTransfersData> GetTransfersDataList()
    {
        vector <StTransfersData> VTransfersData;
        fstream TransfersDataFile;
        TransfersDataFile.open("TransfersLog.txt", ios::in);

        if (TransfersDataFile.is_open())
        {
            string Line;
            StTransfersData Transfer;
            while (getline(TransfersDataFile, Line))
            {

                Transfer = _ConvertStringToStruct(Line);
                VTransfersData.push_back(Transfer);
            }

            TransfersDataFile.close();
        }

        return VTransfersData;
    }
};