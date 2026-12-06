#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsUser.h"
#include "clsInputValidate.h"

class clsFindUserScreen :protected clsScreen
{

private:
    static void _PrintUser(clsUser User)
    {
        cout << "\n\t\t\t+-- USER CARD -------------------------------------------------+\n";
        cout << "\t\t\t| Username        : " << left << setw(42) << User.UserName << " |\n";
        cout << "\t\t\t| Full Name       : " << left << setw(42) << User.FullName() << " |\n";
        cout << "\t\t\t| First Name      : " << left << setw(42) << User.FirstName << " |\n";
        cout << "\t\t\t| Last Name       : " << left << setw(42) << User.LastName << " |\n";
        cout << "\t\t\t| Email           : " << left << setw(42) << User.Email << " |\n";
        cout << "\t\t\t| Phone           : " << left << setw(42) << User.Phone << " |\n";
        cout << "\t\t\t| Password        : " << left << setw(42) << User.Password << " |\n";
        cout << "\t\t\t| Permissions     : " << left << setw(42) << User.Permissions << " |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";

    }

public:

    static void ShowFindUserScreen()
    {

        _DrawScreenHeader("FIND USER");

        string UserName;
        cout << "\t\t\t  Username        : ";
        UserName = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\n\t\t\t  [ ERROR ]   Username was not found.\n\n\t\t\t  Username        : ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User1 = clsUser::Find(UserName);

        if (!User1.IsEmpty())
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ SUCCESS ] User found.                                      |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
        }
        else
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ ERROR ]   User was not found.                              |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
        }

        _PrintUser(User1);

    }

};
