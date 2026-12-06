#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include <iomanip>

class clsClientListScreen :protected clsScreen
{

private:
    static void PrintClientRecordLine(clsBankClient Client)
    {

        cout << "    | " << left << setw(10) << Client.AccountNumber();
        cout << " | " << left << setw(18) << Client.FullName();
        cout << " | " << left << setw(12) << Client.Phone;
        cout << " | " << left << setw(28) << Client.Email;
        cout << " | " << left << setw(6) << Client.PinCode;
        cout << " | " << right << setw(11) << fixed << setprecision(2) << Client.AccountBalance << " |";

    }

public:

    static void ShowClientsList()
    {

        if (!CheckAccessRights(clsUser::enPermissions::pListClients))
        {
            return;
        }

        vector <clsBankClient> vClients = clsBankClient::GetClientsList();
        string Title = "CLIENT LIST";
        string SubTitle = to_string(vClients.size()) + " Client(s) Registered";

        _DrawScreenHeader(Title, SubTitle);

        cout << "    +------------+--------------------+--------------+------------------------------+--------+-------------+\n";
        cout << "    | " << left << setw(10) << "Account No";
        cout << " | " << left << setw(18) << "Client Name";
        cout << " | " << left << setw(12) << "Phone";
        cout << " | " << left << setw(28) << "Email";
        cout << " | " << left << setw(6) << "PIN";
        cout << " | " << right << setw(11) << "Balance" << " |\n";
        cout << "    +------------+--------------------+--------------+------------------------------+--------+-------------+\n";

        if (vClients.size() == 0)
            cout << "    | " << left << setw(100) << "No clients available in the system." << " |\n";
        else

            for (clsBankClient Client : vClients)
            {

                PrintClientRecordLine(Client);
                cout << endl;
            }

        cout << "    +------------+--------------------+--------------+------------------------------+--------+-------------+\n";

    }

};
