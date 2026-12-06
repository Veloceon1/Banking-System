#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsLoginScreen.h"
#include "clsATMScreen.h"
#include "Global.h"


using namespace std;

class clsMainScreen :protected clsScreen
{


private:
    enum enMainMenueOptions
    {
        eListClients = 1,
        eAddNewClient = 2,
        eDeleteClient = 3,
        eUpdateClient = 4,
        eFindClient = 5,
        eShowTransactionsMenue = 6,
        eManageUsers = 7,
        eATM = 8,
        eLoginRegisterScreen = 9,
        eExit = 10
    };

    static short _ReadMainMenueOption()
    {
        cout << "\n\t\t\t  Select an option [1-10] : ";

        short Choice =
            clsInputValidate::ReadShortNumberBetween(1, 10, "\t\t\t  [ ERROR ]   Enter a number from 1 to 10 : ");

        return Choice;
    }
    static  void _GoBackToMainMenue()
    {
        cout << "\n\n\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t  Press any key to return to the Main Menu...";

        system("pause>0");
        ShowMainMenue();
    }

    static void _ShowAllClientsScreen()
    {

        clsClientListScreen::ShowClientsList();


    }

    static void _ShowAddNewClientsScreen()
    {

        clsAddNewClientScreen::ShowAddNewClientScreen();

    }

    static void _ShowDeleteClientScreen()
    {

        clsDeleteClientScreen::ShowDeleteClientScreen();

    }

    static void _ShowUpdateClientScreen()
    {

        clsUpdateClientScreen::ShowUpdateClientScreen();


    }

    static void _ShowFindClientScreen()
    {

        clsFindClientScreen::ShowFindClientScreen();


    }

    static void _ShowTransactionsMenue()
    {

        clsTransactionsScreen::ShowTransactionsMenue();

    }

    static void _ShowManageUsersMenue()
    {

        clsManageUsersScreen::ShowManageUsersMenue();
    }
    static void _ShowLoginATMScreen()
    {

        clsATMScreen::ShowATMLogin();
    }
    static void  _ShowLoginRegisterScreen()
    {

        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }


    static void _Logout()
    {

        CurrentUser = clsUser::Find("", "");

    }


    static void _PerfromMainMenueOption(enMainMenueOptions MainMenueOption)
    {
        switch (MainMenueOption)
        {
        case enMainMenueOptions::eListClients:
        {
            system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenueOptions::eAddNewClient:
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eDeleteClient:
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eUpdateClient:
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eFindClient:
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eShowTransactionsMenue:
            system("cls");
            _ShowTransactionsMenue();
            _GoBackToMainMenue();
            break;

        case enMainMenueOptions::eManageUsers:
            system("cls");
            _ShowManageUsersMenue();
            _GoBackToMainMenue();
            break;
        case enMainMenueOptions::eATM:
        {
            system("cls");
            _ShowLoginATMScreen();
            _GoBackToMainMenue();
            break;
        }
        case enMainMenueOptions::eLoginRegisterScreen:
        {
            system("cls");
            _ShowLoginRegisterScreen();
            _GoBackToMainMenue();
            break;
        }

        case enMainMenueOptions::eExit:
            system("cls");
            _Logout();
            break;
        }

    }


public:


    static void ShowMainMenue()
    {

        system("cls");
        _DrawScreenHeader("MAIN MENU");

        cout << "\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t|       [1]  Show Client List                                  |\n";
        cout << "\t\t\t|       [2]  Add New Client                                    |\n";
        cout << "\t\t\t|       [3]  Delete Client                                     |\n";
        cout << "\t\t\t|       [4]  Update Client Info                                |\n";
        cout << "\t\t\t|       [5]  Find Client                                       |\n";
        cout << "\t\t\t|       [6]  Transactions                                      |\n";
        cout << "\t\t\t|       [7]  Manage Users                                      |\n";
        cout << "\t\t\t|       [8]  ATM System                                        |\n";
        cout << "\t\t\t|       [9]  Login Registers                                   |\n";
        cout << "\t\t\t|       [10] Logout                                            |\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";

        _PerfromMainMenueOption((enMainMenueOptions)_ReadMainMenueOption());
    }

};
