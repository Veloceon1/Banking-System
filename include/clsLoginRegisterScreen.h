#pragma once

#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include <fstream>
#include "clsUser.h"
class clsLoginRegisterScreen :protected clsScreen
{

private:

    static void _PrintLoginRegisterRecordLine(clsUser::stLoginRegisterRecord Record)
    {
        cout << "\t\t\t| " << left << setw(22) << Record.DateTime;
        cout << " | " << left << setw(10) << Record.UserName;
        cout << " | " << left << setw(8) << Record.Password;
        cout << " | " << right << setw(11) << Record.Permissions << " |\n";
       
    }


public:

    static void ShowLoginRegisterScreen()
    {
        if (!CheckAccessRights(clsUser::enPermissions::pLoginRegisterS))
        {
            return;
        }
        vector<clsUser::stLoginRegisterRecord> vLoginRegisterRecord = clsUser::GetLoginRegisterList();

        string Title = "LOGIN REGISTER";
        string SubTitle = to_string(vLoginRegisterRecord.size()) + " Login Record(s)";

        _DrawScreenHeader(Title, SubTitle);
        cout << "\t\t\t+------------------------+------------+----------+-------------+\n";

        cout << "\t\t\t| " << left << setw(22) << "Date & Time";
        cout << " | " << left << setw(10) << "Username";
        cout << " | " << left << setw(8) << "Password";
        cout << " | " << right << setw(11) << "Permissions" << " |\n";

        cout << "\t\t\t+------------------------+------------+----------+-------------+\n";

        if (vLoginRegisterRecord.empty())
        {
            cout << "\t\t\t| " << left << setw(60) << "No login records found." << " |\n";
        }
        else
        {
            for (clsUser::stLoginRegisterRecord Record : vLoginRegisterRecord)
            {
                _PrintLoginRegisterRecordLine(Record);
            }
        }

        cout << "\t\t\t+------------------------+------------+----------+-------------+\n";
    }
};
