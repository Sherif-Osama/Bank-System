#pragma once
class ClsTransfersLogScreen : protected ClsScreen
{
    static void PrintTransferLogRecordLine(const ClsBankClient::StTransfersData& TransferLogRecord)
    {

        cout << setw(8) << left << "" << "| " << setw(23) << left << TransferLogRecord.DateTime;
        cout << "| " << setw(8) << left << TransferLogRecord.SAccountNumber;
        cout << "| " << setw(8) << left << TransferLogRecord.DeAccountNumber;
        cout << "| " << setw(8) << left << TransferLogRecord.Amount;
        cout << "| " << setw(10) << left << TransferLogRecord.SAccountBalance;
        cout << "| " << setw(10) << left << TransferLogRecord.DeAccountBalance;
        cout << "| " << setw(8) << left << TransferLogRecord.Username;


    }
public:

	static void ShowTransfersLogScreen()
	{
		_DrawScreenHeader("Transfers Log Screen");

		vector <ClsBankClient::StTransfersData> TransfersData = ClsBankClient::GetTransfersDataList();

        string Title = "\tTransfer Log List Screen";
        string SubTitle = "\t    (" + to_string(TransfersData.size()) + ") Record(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(8) << "s.Acct";
        cout << "| " << left << setw(8) << "d.Acct";
        cout << "| " << left << setw(8) << "Amount";
        cout << "| " << left << setw(10) << "s.Balance";
        cout << "| " << left << setw(10) << "d.Balance";
        cout << "| " << left << setw(8) << "User";

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (TransfersData.size() == 0)
            cout << "\t\t\t\tNo Transfers Available In the System!";
        else

            for (ClsBankClient::StTransfersData Record : TransfersData)
            {

                PrintTransferLogRecordLine(Record);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

    }
	
};

