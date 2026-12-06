#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "clsMainScreen.h"
#include "Global.h"

class clsLoginScreen :protected clsScreen
{

private:

    static bool _Login()
    {
        short i = 0;
        bool LoginFaild= false;

        string Username, Password;

        do
        {

            if (LoginFaild)
            {
                i++;
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| " << left << setw(60) << ("[ ERROR ]   Invalid login. Attempts left: " + to_string(3 - i)) << " |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n\n";

            }
            if (i == 3)
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ ERROR ]   Account locked after 3 failed attempts.          |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n\n";

                return false ;
            }
            cout << "\t\t\t  Username        : ";
            Username = clsInputValidate::ReadString();

            cout << "\t\t\t  Password        : ";
            Password = clsInputValidate::ReadString();

            CurrentUser = clsUser::Find(Username, Password);

            LoginFaild = CurrentUser.IsEmpty();

        } while (LoginFaild);

        
    
        CurrentUser.RegisterLogIn();
        clsMainScreen::ShowMainMenue();
        return true;
    }

public:

     
    static bool ShowLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("LOGIN");
       return _Login();

    }

};
