#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsFindClientScreen :protected clsScreen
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

    static void ShowFindClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pFindClient))
        {
            return;
        }

        _DrawScreenHeader("FIND CLIENT");

        string AccountNumber;
        cout << "\t\t\t  Account Number  : ";
        AccountNumber = clsInputValidate::ReadString();
        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n\t\t\t  [ ERROR ]   Account number was not found.\n\n\t\t\t  Account Number  : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);

        if (!Client1.IsEmpty())
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ SUCCESS ] Client found.                                    |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
        }
        else
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ ERROR ]   Client was not found.                            |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
        }

        _PrintClient(Client1);

    }

};
