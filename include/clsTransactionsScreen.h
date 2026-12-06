#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include <iomanip>
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferLogScreen.h"
#include "clsTransferScreen.h"

using namespace std;

class clsTransactionsScreen :protected clsScreen
{


private:
    enum enTransactionsMenueOptions {
        eDeposit = 1, eWithdraw = 2,
        eShowTotalBalance = 3, eTransfer = 4, eTransferLog = 5, eShowMainMenue = 6
    };

    static short ReadTransactionsMenueOption()
    {
        cout << "\n\t\t\t  Select an option [1-6] : ";
        short Choice = clsInputValidate::ReadShortNumberBetween(1, 6, "\t\t\t  [ ERROR ]   Enter a number from 1 to 6 : ");
        return Choice;
    }


    static void _ShowDepositScreen()
    {

        clsDepositScreen::ShowDepositScreen();
    }

    static void _ShowWithdrawScreen()
    {

        clsWithdrawScreen::ShowWithdrawScreen();
    }

    static void _ShowTotalBalancesScreen()
    {

        clsTotalBalancesScreen::ShowTotalBalances();

    }
    static void _ShowTransferScreen()
    {

        clsTransferScreen::ShowTransferScreen();

    }
    static void _ShowTransferLogScreen()
    {

        clsTransferLogScreen::ShowTransferLogScreen();

    }

    static void _GoBackToTransactionsMenue()
    {
        cout << "\n\n\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t  Press any key to return to the Transactions Menu...";
        system("pause>0");
        ShowTransactionsMenue();

    }

    static void _PerformTransactionsMenueOption(enTransactionsMenueOptions TransactionsMenueOption)
    {
        switch (TransactionsMenueOption)
        {
        case enTransactionsMenueOptions::eDeposit:
        {
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionsMenue();
            break;
        }

        case enTransactionsMenueOptions::eWithdraw:
        {
            system("cls");
            _ShowWithdrawScreen();
            _GoBackToTransactionsMenue();
            break;
        }


        case enTransactionsMenueOptions::eShowTotalBalance:
        {
            system("cls");
            _ShowTotalBalancesScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eTransfer:
        {
            system("cls");
            _ShowTransferScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eTransferLog:
        {
            system("cls");
            _ShowTransferLogScreen();
            _GoBackToTransactionsMenue();
            break;
        }


        case enTransactionsMenueOptions::eShowMainMenue:
        {


        }
        }


    }


public:


    static void ShowTransactionsMenue()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pListClients))
        {
            return;
        }

        system("cls");
        _DrawScreenHeader("TRANSACTIONS");

        cout << "\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t|       [1]  Deposit                                           |\n";
        cout << "\t\t\t|       [2]  Withdraw                                          |\n";
        cout << "\t\t\t|       [3]  Total Balances                                    |\n";
        cout << "\t\t\t|       [4]  Transfer                                          |\n";
        cout << "\t\t\t|       [5]  Transfer Log                                      |\n";
        cout << "\t\t\t|       [6]  Main Menu                                         |\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";

        _PerformTransactionsMenueOption((enTransactionsMenueOptions)ReadTransactionsMenueOption());
    }

};
