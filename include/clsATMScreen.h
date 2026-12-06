#pragma once

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <cctype>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsString.h"
#include "clsDate.h"

using namespace std;

class clsATMScreen :protected clsScreen
{

private:

    enum enAtmMenuOption
    {
        eQuickWithdrawal = 1,
        eNormalWithdrawal = 2,
        eDeposit = 3,
        eCheckBalance = 4,
        eMiniStatement = 5,
        eLogout = 6
    };

    struct stATMTransaction
    {
        string Date;
        string Time;
        string AccountNumber;
        string Type;
        double Amount;
        double BalanceAfter;
    };

    static double _DailyWithdrawalLimit()
    {
        return 5000;
    }

    static short _MaxPINAttempts()
    {
        return 3;
    }

    static string _TransactionsFileName()
    {
        return "ATMTransactions.txt";
    }

    static string _LockedAccountsFileName()
    {
        return "ATMLockedAccounts.txt";
    }

    static clsBankClient& _CurrentClient()
    {
        static clsBankClient Client = clsBankClient::GetAddNewClientObject("");
        return Client;
    }

    static string _GetToday()
    {
        clsDate Today;
        return Today.DateToString();
    }

    static string _GetCurrentTime()
    {
        time_t t = time(0);
        tm Now;
        localtime_s(&Now, &t);

        char Buffer[16];
        strftime(Buffer, sizeof(Buffer), "%H:%M:%S", &Now);

        return string(Buffer);
    }

    static void _LogTransaction(string Type, double Amount)
    {
        fstream MyFile;
        MyFile.open(_TransactionsFileName(), ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << fixed << setprecision(2);
            MyFile << _GetToday() << "#//#";
            MyFile << _GetCurrentTime() << "#//#";
            MyFile << _CurrentClient().AccountNumber() << "#//#";
            MyFile << Type << "#//#";
            MyFile << Amount << "#//#";
            MyFile << _CurrentClient().AccountBalance << endl;

            MyFile.close();
        }
    }

    static vector<stATMTransaction> _LoadTransactions(string AccountNumber)
    {
        vector<stATMTransaction> vTransactions;

        fstream MyFile;
        MyFile.open(_TransactionsFileName(), ios::in);

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                vector<string> vFields = clsString::Split(Line, "#//#");

                if (vFields.size() == 6 && vFields[2] == AccountNumber)
                {
                    stATMTransaction Transaction;
                    Transaction.Date = vFields[0];
                    Transaction.Time = vFields[1];
                    Transaction.AccountNumber = vFields[2];
                    Transaction.Type = vFields[3];
                    Transaction.Amount = stod(vFields[4]);
                    Transaction.BalanceAfter = stod(vFields[5]);

                    vTransactions.push_back(Transaction);
                }
            }

            MyFile.close();
        }

        return vTransactions;
    }

    static double _GetWithdrawnToday()
    {
        double Total = 0;
        string Today = _GetToday();

        for (stATMTransaction Transaction : _LoadTransactions(_CurrentClient().AccountNumber()))
        {
            if (Transaction.Type == "Withdraw" && Transaction.Date == Today)
            {
                Total += Transaction.Amount;
            }
        }

        return Total;
    }

    static double _GetDailyLimitLeft()
    {
        double Left = _DailyWithdrawalLimit() - _GetWithdrawnToday();

        return (Left < 0) ? 0 : Left;
    }

    static bool _IsAccountLocked(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open(_LockedAccountsFileName(), ios::in);

        if (MyFile.is_open())
        {
            string Line;

            while (getline(MyFile, Line))
            {
                if (Line == AccountNumber)
                {
                    MyFile.close();
                    return true;
                }
            }

            MyFile.close();
        }

        return false;
    }

    static void _LockAccount(string AccountNumber)
    {
        fstream MyFile;
        MyFile.open(_LockedAccountsFileName(), ios::out | ios::app);

        if (MyFile.is_open())
        {
            MyFile << AccountNumber << endl;
            MyFile.close();
        }
    }

    static short _ReadMenuOptionInRange(short MinOption, short MaxOption)
    {
        short Option = 0;

        cout << "\n\t\t\t  Select an option [" << MinOption << "-" << MaxOption << "] : ";
        cin >> Option;

        while (cin.fail() || Option < MinOption || Option > MaxOption)
        {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "\n\t\t\t  [ ERROR ]   Invalid selection. Enter a number from " << MinOption << " to " << MaxOption << " : ";

            cin >> Option;
        }

        return Option;
    }

    static bool _ConfirmAction(const string& Prompt)
    {
        char Answer = 'N';

        cout << Prompt;
        cin >> Answer;

        return (toupper(static_cast<unsigned char>(Answer)) == 'Y');
    }

    static short _ReadQuickWithdrawOption()
    {
        return _ReadMenuOptionInRange(1, 9);
    }

    static int _ReadWithdrawalAmount()
    {
        int Amount = 0;

        cout << "\t\t\t  Withdraw Amount : ";
        cin >> Amount;

        while (cin.fail() || Amount <= 0 || Amount % 5 != 0)
        {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "\n\t\t\t  [ ERROR ]   Amount must be a positive multiple of 5.\n\n\t\t\t  Withdraw Amount : ";
            cin >> Amount;
        }

        return Amount;
    }

    static double _ReadDepositAmount()
    {
        double DepositAmount = 0;

        cout << "\t\t\t  Deposit Amount  : ";
        cin >> DepositAmount;

        while (cin.fail() || DepositAmount <= 0)
        {
            cin.clear();
            cin.ignore(10000, '\n');

            cout << "\n\t\t\t  [ ERROR ]   Amount must be greater than zero.\n\n\t\t\t  Deposit Amount  : ";
            cin >> DepositAmount;
        }

        return DepositAmount;
    }

    static short _GetQuickWithdrawalAmount(short SelectedOption)
    {
        switch (SelectedOption)
        {
        case 1:
            return 20;

        case 2:
            return 50;

        case 3:
            return 100;

        case 4:
            return 200;

        case 5:
            return 400;

        case 6:
            return 600;

        case 7:
            return 800;

        case 8:
            return 1000;

        default:
            return 0;
        }
    }

    static bool _ProcessWithdrawal(double Amount)
    {
        if (Amount <= 0 || Amount > _CurrentClient().AccountBalance)
        {
            cout << "\n\t\t\t+-- WITHDRAWAL FAILED -----------------------------------------+\n";
            cout << "\t\t\t| Status          : Invalid withdrawal amount.                 |\n";
            cout << "\t\t\t| Available       : $" << left << setw(41) << fixed << setprecision(2) << _CurrentClient().AccountBalance << " |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";

            return false;
        }

        if (Amount > _GetDailyLimitLeft())
        {
            cout << "\n\t\t\t+-- WITHDRAWAL FAILED -----------------------------------------+\n";
            cout << "\t\t\t| Status          : Daily withdrawal limit exceeded.           |\n";
            cout << "\t\t\t| Daily Limit     : $" << left << setw(41) << fixed << setprecision(2) << _DailyWithdrawalLimit() << " |\n";
            cout << "\t\t\t| Left Today      : $" << left << setw(41) << fixed << setprecision(2) << _GetDailyLimitLeft() << " |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";

            return false;
        }

        if (!_ConfirmAction("\n\t\t\t  Confirm withdrawal? [Y/N] : "))
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ NOTICE ]  Withdrawal cancelled.                            |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";

            return false;
        }

        if (!_CurrentClient().Withdraw(Amount))
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ ERROR ]   Withdrawal failed.                               |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";

            return false;
        }

        _LogTransaction("Withdraw", Amount);

        cout << "\n\t\t\t+-- WITHDRAWAL RECEIPT ----------------------------------------+\n";
        cout << "\t\t\t| Status          : Completed successfully.                    |\n";
        cout << "\t\t\t| Withdrawn       : $" << left << setw(41) << fixed << setprecision(2) << Amount << " |\n";
        cout << "\t\t\t| Remaining       : $" << left << setw(41) << fixed << setprecision(2) << _CurrentClient().AccountBalance << " |\n";
        cout << "\t\t\t| Daily Limit Left: $" << left << setw(41) << fixed << setprecision(2) << _GetDailyLimitLeft() << " |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";

        return true;
    }

    static void _HandleNormalWithdrawal()
    {
        double WithdrawalAmount = _ReadWithdrawalAmount();

        _ProcessWithdrawal(WithdrawalAmount);
    }

    static void _HandleQuickWithdrawal(short SelectedOption)
    {
        if (SelectedOption == 9)
            return;

        double WithdrawalAmount = _GetQuickWithdrawalAmount(SelectedOption);

        _ProcessWithdrawal(WithdrawalAmount);
    }

    static void _ShowDepositScreen()
    {
        system("cls");
        _DrawScreenHeader("DEPOSIT");

        double DepositAmount = _ReadDepositAmount();

        if (!_ConfirmAction("\n\t\t\t  Confirm deposit? [Y/N] : "))
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ NOTICE ]  Deposit cancelled.                               |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
            return;
        }

        _CurrentClient().Deposit(DepositAmount);

        _LogTransaction("Deposit", DepositAmount);

        cout << "\n\t\t\t+-- DEPOSIT RECEIPT -------------------------------------------+\n";
        cout << "\t\t\t| Status          : Completed successfully.                    |\n";
        cout << "\t\t\t| Deposited       : $" << left << setw(41) << fixed << setprecision(2) << DepositAmount << " |\n";
        cout << "\t\t\t| New Balance     : $" << left << setw(41) << fixed << setprecision(2) << _CurrentClient().AccountBalance << " |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";
    }

    static void _ShowNormalWithdrawalScreen()
    {
        system("cls");
        _DrawScreenHeader("NORMAL WITHDRAWAL");

        cout << "\t\t\t  Available Balance : $" << fixed << setprecision(2) << _CurrentClient().AccountBalance << "\n";
        cout << "\t\t\t  Daily Limit Left  : $" << fixed << setprecision(2) << _GetDailyLimitLeft() << "\n\n";

        _HandleNormalWithdrawal();
    }

    static void _ShowQuickWithdrawalScreen()
    {
        system("cls");
        _DrawScreenHeader("QUICK WITHDRAWAL");

        cout << "\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t|       [1]  $20                   [2]  $50                    |\n";
        cout << "\t\t\t|       [3]  $100                  [4]  $200                   |\n";
        cout << "\t\t\t|       [5]  $400                  [6]  $600                   |\n";
        cout << "\t\t\t|       [7]  $800                  [8]  $1000                  |\n";
        cout << "\t\t\t|       [9]  Exit                                              |\n";
        cout << "\t\t\t|                                                              |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";

        cout << "\n\t\t\t  Available Balance : $" << fixed << setprecision(2) << _CurrentClient().AccountBalance << "\n";
        cout << "\t\t\t  Daily Limit Left  : $" << fixed << setprecision(2) << _GetDailyLimitLeft() << "\n";

        _HandleQuickWithdrawal(_ReadQuickWithdrawOption());
    }

    static void _ShowBalanceScreen()
    {
        system("cls");
        _DrawScreenHeader("ACCOUNT BALANCE");

        cout << "\t\t\t+-- ACCOUNT DETAILS -------------------------------------------+\n";
        cout << "\t\t\t| Account No.     : " << left << setw(42) << _CurrentClient().AccountNumber() << " |\n";
        cout << "\t\t\t| Account Holder  : " << left << setw(42) << _CurrentClient().FullName() << " |\n";
        cout << "\t\t\t| Available       : $" << left << setw(41) << fixed << setprecision(2) << _CurrentClient().AccountBalance << " |\n";
        cout << "\t\t\t| Daily Limit Left: $" << left << setw(41) << fixed << setprecision(2) << _GetDailyLimitLeft() << " |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";
    }

    static void _ShowMiniStatementScreen()
    {
        system("cls");
        _DrawScreenHeader("MINI STATEMENT");

        vector<stATMTransaction> vTransactions = _LoadTransactions(_CurrentClient().AccountNumber());

        cout << "\t\t\t+------------+----------+----------+------------+--------------+\n";
        cout << "\t\t\t| " << left << setw(10) << "Date";
        cout << " | " << left << setw(8) << "Time";
        cout << " | " << left << setw(8) << "Type";
        cout << " | " << right << setw(10) << "Amount";
        cout << " | " << right << setw(12) << "Balance" << " |\n";
        cout << "\t\t\t+------------+----------+----------+------------+--------------+\n";

        if (vTransactions.empty())
        {
            cout << "\t\t\t| " << left << setw(60) << "No transactions found." << " |\n";
        }
        else
        {
            short Shown = 0;

            for (int i = (int)vTransactions.size() - 1; i >= 0 && Shown < 5; i--)
            {
                cout << "\t\t\t| " << left << setw(10) << vTransactions[i].Date;
                cout << " | " << left << setw(8) << vTransactions[i].Time;
                cout << " | " << left << setw(8) << vTransactions[i].Type;
                cout << " | " << right << setw(10) << fixed << setprecision(2) << vTransactions[i].Amount;
                cout << " | " << right << setw(12) << fixed << setprecision(2) << vTransactions[i].BalanceAfter << " |\n";

                Shown++;
            }
        }

        cout << "\t\t\t+------------+----------+----------+------------+--------------+\n";

        cout << "\n\t\t\t  Current Balance : $" << fixed << setprecision(2) << _CurrentClient().AccountBalance << "\n";
    }

    static void _PauseAndReturnToATMMenu()
    {
        cout << "\n\n\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t  Press any key to return to the ATM Menu...";

        system("pause>0");
    }

    static bool _HandleMenuSelection(enAtmMenuOption SelectedOption)
    {
        switch (SelectedOption)
        {
        case enAtmMenuOption::eQuickWithdrawal:
            _ShowQuickWithdrawalScreen();
            _PauseAndReturnToATMMenu();
            return true;

        case enAtmMenuOption::eNormalWithdrawal:
            _ShowNormalWithdrawalScreen();
            _PauseAndReturnToATMMenu();
            return true;

        case enAtmMenuOption::eDeposit:
            _ShowDepositScreen();
            _PauseAndReturnToATMMenu();
            return true;

        case enAtmMenuOption::eCheckBalance:
            _ShowBalanceScreen();
            _PauseAndReturnToATMMenu();
            return true;

        case enAtmMenuOption::eMiniStatement:
            _ShowMiniStatementScreen();
            _PauseAndReturnToATMMenu();
            return true;

        case enAtmMenuOption::eLogout:
            return false;
        }

        return true;
    }

    static void _ShowATMMenu()
    {
        while (true)
        {
            system("cls");
            _DrawScreenHeader("ATM MENU");

            cout << "\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t|                                                              |\n";
            cout << "\t\t\t|       [1]  Quick Withdrawal                                  |\n";
            cout << "\t\t\t|       [2]  Normal Withdrawal                                 |\n";
            cout << "\t\t\t|       [3]  Deposit                                           |\n";
            cout << "\t\t\t|       [4]  Check Balance                                     |\n";
            cout << "\t\t\t|       [5]  Mini Statement                                    |\n";
            cout << "\t\t\t|       [6]  Logout                                            |\n";
            cout << "\t\t\t|                                                              |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";

            short Option = _ReadMenuOptionInRange(1, 6);

            if (!_HandleMenuSelection(static_cast<enAtmMenuOption>(Option)))
            {
                return;
            }
        }
    }

public:

    static void ShowATMLogin()
    {
        short FailedAttempts = 0;
        bool LoginFailed = false;

        string AccountNumber, PINCode;

        do
        {
            system("cls");
            _DrawScreenHeader("ATM LOGIN");

            if (LoginFailed)
            {
                cout << "\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| " << left << setw(60) << ("[ ERROR ]   Invalid account or PIN. Attempts left: " + to_string(_MaxPINAttempts() - FailedAttempts)) << " |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n\n";
            }

            cout << "\t\t\t  Account Number  : ";
            cin >> AccountNumber;

            if (_IsAccountLocked(AccountNumber))
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ ERROR ]   This account is locked. Contact the bank.        |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";

                return;
            }

            cout << "\t\t\t  PIN Code        : ";
            cin >> PINCode;

            _CurrentClient() = clsBankClient::Find(AccountNumber, PINCode);

            LoginFailed = _CurrentClient().IsEmpty();

            if (LoginFailed)
            {
                FailedAttempts++;

                if (FailedAttempts >= _MaxPINAttempts())
                {
                    if (clsBankClient::IsClientExist(AccountNumber))
                    {
                        _LockAccount(AccountNumber);

                        cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                        cout << "\t\t\t| [ ERROR ]   Account locked after 3 failed attempts.          |\n";
                        cout << "\t\t\t+--------------------------------------------------------------+\n";
                    }
                    else
                    {
                        cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                        cout << "\t\t\t| [ ERROR ]   Too many failed attempts. Access denied.         |\n";
                        cout << "\t\t\t+--------------------------------------------------------------+\n";
                    }

                    return;
                }
            }

        } while (LoginFailed);

        _ShowATMMenu();
    }

};
