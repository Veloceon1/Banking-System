#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
#include "clsUser.h"
#include <iomanip>

class clsAddNewClientScreen : protected clsScreen
{
private:
    static void _ReadClientInfo(clsBankClient& Client)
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

    static void ShowAddNewClientScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pAddNewClient))
        {
            return;
        }


        _DrawScreenHeader("ADD NEW CLIENT");

        string AccountNumber = "";

        cout << "\t\t\t  Account Number  : ";
        AccountNumber = clsInputValidate::ReadString();
        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n\t\t\t  [ ERROR ]   Account number is already in use.\n\n\t\t\t  Account Number  : ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);


        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResults SaveResult;

        SaveResult = NewClient.Save();

        switch (SaveResult)
        {
        case  clsBankClient::enSaveResults::svSucceeded:
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ SUCCESS ] Client added successfully.                       |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
            _PrintClient(NewClient);
            break;
        }
        case clsBankClient::enSaveResults::svFaildEmptyObject:
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ ERROR ]   Not saved: the record is empty.                  |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
            break;

        }
        case clsBankClient::enSaveResults::svFaildAccountNumberExists:
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ ERROR ]   Not saved: the account number already exists.    |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
            break;

        }
        }
    }


};
