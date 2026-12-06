#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsUser.h"
#include "clsInputValidate.h"

class clsDeleteUserScreen :protected clsScreen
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
    static void ShowDeleteUserScreen()
    {

        _DrawScreenHeader("DELETE USER");

        string UserName = "";

        cout << "\t\t\t  Username        : ";
        UserName = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\n\t\t\t  [ ERROR ]   Username was not found.\n\n\t\t\t  Username        : ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User1 = clsUser::Find(UserName);
        _PrintUser(User1);

        cout << "\n\t\t\t  Delete this user? [Y/N] : ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            if (User1.Delete())
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ SUCCESS ] User deleted successfully.                       |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";
                _PrintUser(User1);
            }
            else
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ ERROR ]   User was not deleted.                            |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";
            }
        }
    }

};
