#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsDeleteClientScreen :protected clsScreen
{

private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\n\t\t\t+-- CLIENT CARD -----------------------------------------------+\n";
        cout << "\t\t\t| Account No.     : " << left << setw(42) << Client.AccountNumber() << " |\n";
        cout << "\t\t\t| Full Name       : " << left << setw(42) << Client.FullName() << " |\n";
        cout << "\t\t\t| First Name      : " << left << setw(42) << Client.FirstName << " |\n";
        cout << "\t\t\t| Last Name       : " << left << setw(42) << Client.LastName << " |\n";
        cout << "\t\t\t| Email           : " << left << setw(42) << Client.Email << " |\n";
        cout << "\t\t\t| Phone           : " << left << setw(42) << Client.Phone << " |\n";
        cout << "\t\t\t| PIN Code        : " << left << setw(42) << Client.PinCode << " |\n";
        cout << "\t\t\t| Balance         : $" << left << setw(41) << fixed << setprecision(2) << Client.AccountBalance << " |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";

    }

public:
    static void ShowDeleteClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pDeleteClient))
        {
            return;
        }

        _DrawScreenHeader("DELETE CLIENT");

        string AccountNumber = "";

        cout << "\t\t\t  Account Number  : ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n\t\t\t  [ ERROR ]   Account number was not found.\n\n\t\t\t  Account Number  : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);

        cout << "\n\t\t\t  Delete this client? [Y/N] : ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {


            if (Client1.Delete())
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ SUCCESS ] Client deleted successfully.                     |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";
                _PrintClient(Client1);
            }
            else
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ ERROR ]   Client was not deleted.                          |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";
            }
        }
    }

};
