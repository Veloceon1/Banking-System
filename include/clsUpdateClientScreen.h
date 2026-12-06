#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"

class clsUpdateClientScreen :protected clsScreen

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

    static void ReadClientInfo(clsBankClient& Client)
    {
        cout << "\t\t\t  First Name      : ";
        Client.FirstName = clsInputValidate::ReadString();

        cout << "\t\t\t  Last Name       : ";
        Client.LastName = clsInputValidate::ReadString();

        cout << "\t\t\t  Email           : ";
        Client.Email = clsInputValidate::ReadString();

        cout << "\t\t\t  Phone           : ";
        Client.Phone = clsInputValidate::ReadString();

        cout << "\t\t\t  PIN Code        : ";
        Client.PinCode = clsInputValidate::ReadString();

        cout << "\t\t\t  Account Balance : ";
        Client.AccountBalance = clsInputValidate::ReadFloatNumber();
    }

public:

    static void ShowUpdateClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pListClients))
        {
            return;
        }
        _DrawScreenHeader("UPDATE CLIENT");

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

        cout << "\n\t\t\t  Update this client? [Y/N] : ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << "\n\t\t\t+-- UPDATE CLIENT INFO ----------------------------------------+";
            cout << "\n\n";


            ReadClientInfo(Client1);

            clsBankClient::enSaveResults SaveResult;

            SaveResult = Client1.Save();

            switch (SaveResult)
            {
            case  clsBankClient::enSaveResults::svSucceeded:
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ SUCCESS ] Client updated successfully.                     |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";

                _PrintClient(Client1);
                break;
            }
            case clsBankClient::enSaveResults::svFaildEmptyObject:
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ ERROR ]   Not saved: the record is empty.                  |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";
                break;

            }

            }

        }

    }
};
