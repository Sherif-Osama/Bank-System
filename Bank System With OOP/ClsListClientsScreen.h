#pragma once
#include <vector>
#include "ClsBankClient.h"
class ClsListClientsScreen : protected ClsScreen
{
private:
    static void _PrintClientRecordLine(ClsBankClient Client)
    {

        cout << setw(8) << left << "" << "| " << setw(15) << left << Client.GetAccountNumber();
        cout << "| " << setw(20) << left << Client.FullName();
        cout << "| " << setw(12) << left << Client.Phone;
        cout << "| " << setw(20) << left << Client.Email;
        cout << "| " << setw(10) << left << Client.PinCode;
        cout << "| " << setw(12) << left << Client.AccountBalance;

    }

public:

	static void ShowClientList()
	{

        if (!CheckAccessRights(ClsBankUsers::enPermissions::pListClients))
        {
            return;
        }
		system("cls");
		vector<ClsBankClient> ClientsData = ClsBankClient::GetClientsList();
		string Tital = "Clients List";
		string SubTital = "(" + to_string(ClientsData.size()) + ")  Client(s)";
		_DrawScreenHeader(Tital, SubTital);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(15) << "Accout Number";
        cout << "| " << left << setw(20) << "Client Name";
        cout << "| " << left << setw(12) << "Phone";
        cout << "| " << left << setw(20) << "Email";
        cout << "| " << left << setw(10) << "Pin Code";
        cout << "| " << left << setw(12) << "Balance";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if (ClientsData.size() == 0)
            cout << "\t\t\t\tNo Clients Available In the System!";
        else

            for (ClsBankClient Client : ClientsData)
            {

                _PrintClientRecordLine(Client);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

	}
};

