#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsWithdrawScreen : protected clsScreen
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

    static string _ReadAccountNumber()
    {
        string AccountNumber = "";
        cout << "\t\t\t  Account Number  : ";
        cin >> AccountNumber;
        return AccountNumber;
    }

public:

    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("WITHDRAW");

        string AccountNumber = _ReadAccountNumber();


        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n\t\t\t  [ ERROR ]   Account [" << AccountNumber << "] does not exist. Try again.\n\n";
            AccountNumber = _ReadAccountNumber();
        }

        clsBankClient Client1 = clsBankClient::Find(AccountNumber);
        _PrintClient(Client1);


        double Amount = 0;
        cout << "\n\t\t\t  Withdraw Amount : ";
        Amount = clsInputValidate::ReadDblNumber();

        cout << "\n\t\t\t  Confirm transaction? [Y/N] : ";
        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client1.Withdraw(Amount))
            {
                cout << "\n\t\t\t+-- WITHDRAWAL RECEIPT ----------------------------------------+\n";
                cout << "\t\t\t| Status          : Completed successfully.                    |\n";
                cout << "\t\t\t| Withdrawn       : $" << left << setw(41) << fixed << setprecision(2) << Amount << " |\n";
                cout << "\t\t\t| New Balance     : $" << left << setw(41) << fixed << setprecision(2) << Client1.AccountBalance << " |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";
            }
            else
            {
                cout << "\n\t\t\t+-- WITHDRAWAL FAILED -----------------------------------------+\n";
                cout << "\t\t\t| Status          : Insufficient balance.                      |\n";
                cout << "\t\t\t| Requested       : $" << left << setw(41) << fixed << setprecision(2) << Amount << " |\n";
                cout << "\t\t\t| Available       : $" << left << setw(41) << fixed << setprecision(2) << Client1.AccountBalance << " |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";

            }
        }
        else
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ NOTICE ]  Operation was cancelled.                         |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
        }

    }

};
