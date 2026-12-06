#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsTransferScreen :protected clsScreen
{

private:
    static void _PrintClient(clsBankClient Client)
    {
        cout << "\n\t\t\t+-- CLIENT DETAILS --------------------------------------------+\n";
        cout << "\t\t\t| Account No.     : " << left << setw(42) << Client.AccountNumber() << " |\n";
        cout << "\t\t\t| Full Name       : " << left << setw(42) << Client.FullName() << " |\n";
        cout << "\t\t\t| Balance         : $" << left << setw(41) << fixed << setprecision(2) << Client.AccountBalance << " |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";
    }

    static string _ReadAccountNumber()
    {
        string AccountNumber;
         
        cout << "\t\t\t  Account Number  : ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n\t\t\t  [ ERROR ]   Account number was not found.\n\n\t\t\t  Account Number  : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        return AccountNumber;
    }

    static  double ReadAmount(clsBankClient Client)
    {
        double Amount;

        cout << "\n\t\t\t  Transfer Amount : ";

        Amount = clsInputValidate::ReadFloatNumber();


        while (Amount <= 0 || Amount > Client.AccountBalance)
        {
            cout << "\n\t\t\t  [ ERROR ]   Insufficient balance. Enter a lower amount.\n\n\t\t\t  Transfer Amount : ";
            Amount = clsInputValidate::ReadFloatNumber();
        }

        return Amount;
    }

public:

    static void ShowTransferScreen()
    {

        _DrawScreenHeader("TRANSFER");

        cout << "\t\t\t+-- SOURCE ACCOUNT --------------------------------------------+\n\n";
        clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber());

        _PrintClient(SourceClient);

        cout << "\n\t\t\t+-- DESTINATION ACCOUNT ---------------------------------------+\n\n";
        clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber());

        _PrintClient(DestinationClient);

        double Amount = ReadAmount(SourceClient);

        cout << "\n\t\t\t  Confirm transfer? [Y/N] : ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (SourceClient.Transfer(Amount, DestinationClient,CurrentUser.UserName))
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ SUCCESS ] Transfer completed successfully.                 |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";
            }
            else
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ ERROR ]   Transfer failed.                                 |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";
            }
        }

        _PrintClient(SourceClient);
        _PrintClient(DestinationClient);

    }

};
