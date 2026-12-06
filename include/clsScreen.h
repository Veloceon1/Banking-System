#pragma once
#include <iostream>
#include <iomanip>
#include "clsUser.h"
#include "clsDate.h"
#include "Global.h"

using namespace std;

class clsScreen
{
protected:
    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        clsDate Date;

        int TitleLeft = (62 - (int)Title.length()) / 2;
        int TitleRight = 62 - (int)Title.length() - TitleLeft;

        cout << "\n\t\t\t+==============================================================+\n";
        cout << "\t\t\t|                        BANKING SYSTEM                        |\n";
        cout << "\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t|" << string(TitleLeft, ' ') << Title << string(TitleRight, ' ') << "|\n";
        if (SubTitle != "")
        {
            int SubLeft = (62 - (int)SubTitle.length()) / 2;
            int SubRight = 62 - (int)SubTitle.length() - SubLeft;

            cout << "\t\t\t|" << string(SubLeft, ' ') << SubTitle << string(SubRight, ' ') << "|\n";
        }
        cout << "\t\t\t+--------------------------------------------------------------+\n";
        cout << "\t\t\t| User : " << left << setw(22) << CurrentUser.GetUserName() << "Date : " << setw(24) << Date.DateToString() << " |\n";
        cout << "\t\t\t+==============================================================+\n\n";
    }

    static bool CheckAccessRights(clsUser::enPermissions Permission)
    {

        if (!CurrentUser.CheckAccessPermission(Permission))
        {
            cout << "\n\t\t\t+--------------------------------------------------------------+\n";
            cout << "\t\t\t| [ ERROR ]   Access denied. Contact your admin.               |\n";
            cout << "\t\t\t+--------------------------------------------------------------+\n";
            return false;
        }
        else
        {
            return true;
        }

    }

};
