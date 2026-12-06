#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

using namespace std;

class clsManageUsersScreen :protected clsScreen
{

private:
    enum enManageUsersMenueOptions {
        eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3,
        eUpdateUser = 4, eFindUser = 5, eMainMenue = 6
    };

    static short ReadManageUsersMenueOption()
    {
        cout << "\n\t\t\t  Select an option [1-6] : ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "\t\t\t  [ ERROR ]   Enter a number from 1 to 6 : ");
        return Choice;
    }

    static void _GoBackToManageUsersMenue()
    {
        cout << "\n\n\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t  Press any key to return to the Manage Users Menu...";
        system("pause>0");
        ShowManageUsersMenue();
    }

    static void _ShowListUsersScreen()
    {

        clsListUsersScreen::ShowUsersList();

    }

    static void _ShowAddNewUserScreen()
    {

        clsAddNewUserScreen::ShowAddNewUserScreen();

    }

    static void _ShowDeleteUserScreen()
    {

        clsDeleteUserScreen::ShowDeleteUserScreen();

    }

    static void _ShowUpdateUserScreen()
    {

        clsUpdateUserScreen::ShowUpdateUserScreen();
    }

    static void _ShowFindUserScreen()
    {

        clsFindUserScreen::ShowFindUserScreen();
    }

    static void _PerformManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOption)
    {

        switch (ManageUsersMenueOption)
        {
        case enManageUsersMenueOptions::eListUsers:
        {
            system("cls");
            _ShowListUsersScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eAddNewUser:
        {
            system("cls");
            _ShowAddNewUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eDeleteUser:
        {
            system("cls");
            _ShowDeleteUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eUpdateUser:
        {
            system("cls");
            _ShowUpdateUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eFindUser:
        {
            system("cls");

            _ShowFindUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eMainMenue:
        {

        }
        }

    }

public:

    static void ShowManageUsersMenue()
    {

        if (!CheckAccessRights(clsUser::enPermissions::pManageUsers))
        {
            return;
        }

        system("cls");
        _DrawScreenHeader("MANAGE USERS");

        cout << "\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t|       [1]  List Users                                        |\n";
        cout << "\t\t\t|       [2]  Add New User                                      |\n";
        cout << "\t\t\t|       [3]  Delete User                                       |\n";
        cout << "\t\t\t|       [4]  Update User                                       |\n";
        cout << "\t\t\t|       [5]  Find User                                         |\n";
        cout << "\t\t\t|       [6]  Main Menu                                         |\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";

        _PerformManageUsersMenueOption((enManageUsersMenueOptions)ReadManageUsersMenueOption());
    }

};
