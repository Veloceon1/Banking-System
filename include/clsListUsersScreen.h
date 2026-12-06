#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>

class clsListUsersScreen :protected clsScreen
{

private:
    static void _PrintUserRecordLine(clsUser User)
    {

        cout << "    | " << left << setw(10) << User.UserName;
        cout << " | " << left << setw(20) << User.FullName();
        cout << " | " << left << setw(12) << User.Phone;
        cout << " | " << left << setw(24) << User.Email;
        cout << " | " << left << setw(8) << User.Password;
        cout << " | " << left << setw(11) << User.Permissions << " |";

    }

public:

    static void ShowUsersList()
    {
        vector <clsUser> vUsers = clsUser::GetUsersList();

        string Title = "USER LIST";
        string SubTitle = to_string(vUsers.size()) + " User(s) Registered";

        _DrawScreenHeader(Title, SubTitle);

        cout << "    +------------+----------------------+--------------+--------------------------+----------+-------------+\n";
        cout << "    | " << left << setw(10) << "Username";
        cout << " | " << left << setw(20) << "Full Name";
        cout << " | " << left << setw(12) << "Phone";
        cout << " | " << left << setw(24) << "Email";
        cout << " | " << left << setw(8) << "Password";
        cout << " | " << left << setw(11) << "Permissions" << " |\n";
        cout << "    +------------+----------------------+--------------+--------------------------+----------+-------------+\n";

        if (vUsers.size() == 0)
            cout << "    | " << left << setw(100) << "No users available in the system." << " |\n";
        else

            for (clsUser User : vUsers)
            {

                _PrintUserRecordLine(User);
                cout << endl;
            }

        cout << "    +------------+----------------------+--------------+--------------------------+----------+-------------+\n";

    }

};
