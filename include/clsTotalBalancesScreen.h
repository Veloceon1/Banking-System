#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include <iomanip>
#include "clsUtil.h"

class clsTotalBalancesScreen : protected clsScreen
{

private:

    static void PrintClientRecordBalanceLine(clsBankClient Client)
    {
        cout << "\t\t| " << left << setw(14) << Client.AccountNumber();
        cout << " | " << left << setw(40) << Client.FullName();
        cout << " | " << right << setw(16) << fixed << setprecision(2) << Client.AccountBalance << " |";
    }

public:

    static void ShowTotalBalances()
    {

        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

        string Title = "TOTAL BALANCES";
        string SubTitle = to_string(vClients.size()) + " Client(s) Registered";

        _DrawScreenHeader(Title, SubTitle);

        cout << "\t\t+----------------+------------------------------------------+------------------+\n";
        cout << "\t\t| " << left << setw(14) << "Account No";
        cout << " | " << left << setw(40) << "Client Name";
        cout << " | " << right << setw(16) << "Balance" << " |\n";
        cout << "\t\t+----------------+------------------------------------------+------------------+\n";

        double TotalBalances = clsBankClient::GetTotalBalances();

        if (vClients.size() == 0)
            cout << "\t\t| " << left << setw(76) << "No clients available in the system." << " |\n";
        else

            for (clsBankClient Client : vClients)
            {
                PrintClientRecordBalanceLine(Client);
                cout << endl;
            }

        cout << "\t\t+----------------+------------------------------------------+------------------+\n";

        cout << "\n\t\t  Total Balances : $" << fixed << setprecision(2) << TotalBalances << endl;
        cout << "\t\t  In Words       : " << clsUtil::NumberToText(TotalBalances);
    }

};
