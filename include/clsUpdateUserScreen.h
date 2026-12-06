#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsPerson.h"
#include "clsUser.h"
#include "clsInputValidate.h"

class clsUpdateUserScreen :protected clsScreen

{
private:


    static void _ReadUserInfo(clsUser& User)
    {
        cout << "\t\t\t  First Name      : ";
        User.FirstName = clsInputValidate::ReadString();

        cout << "\t\t\t  Last Name       : ";
        User.LastName = clsInputValidate::ReadString();

        cout << "\t\t\t  Email           : ";
        User.Email = clsInputValidate::ReadString();

        cout << "\t\t\t  Phone           : ";
        User.Phone = clsInputValidate::ReadString();

        cout << "\t\t\t  Password        : ";
        User.Password = clsInputValidate::ReadString();

        cout << "\n\t\t\t+-- ACCESS PERMISSIONS ----------------------------------------+\n\n";
        User.Permissions = _ReadPermissionsToSet();
    }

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

    static int _ReadPermissionsToSet()
    {

        int Permissions = 0;
        char Answer = 'n';


        cout << "\t\t\t  Grant full access?      [Y/N] : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }

        cout << "\n\t\t\t  Select the permissions to grant:\n\n";

        cout << "\t\t\t    - Show Client List    [Y/N] : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {


            Permissions += clsUser::enPermissions::pListClients;
        }

        cout << "\t\t\t    - Add New Client      [Y/N] : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pAddNewClient;
        }

        cout << "\t\t\t    - Delete Client       [Y/N] : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pDeleteClient;
        }

        cout << "\t\t\t    - Update Client       [Y/N] : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pUpdateClients;
        }

        cout << "\t\t\t    - Find Client         [Y/N] : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pFindClient;
        }

        cout << "\t\t\t    - Transactions        [Y/N] : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pTranactions;
        }

        cout << "\t\t\t    - Manage Users        [Y/N] : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pManageUsers;
        }
        cout << "\t\t\t    - Login Register      [Y/N] : ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            Permissions += clsUser::enPermissions::pLoginRegisterS;
        }

        return Permissions;

    }

public:

    static void ShowUpdateUserScreen()
    {

        _DrawScreenHeader("UPDATE USER");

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

        cout << "\n\t\t\t  Update this user? [Y/N] : ";

        char Answer = 'n';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {

            cout << "\n\t\t\t+-- UPDATE USER INFO ------------------------------------------+";
            cout << "\n\n";


            _ReadUserInfo(User1);

            clsUser::enSaveResults SaveResult;

            SaveResult = User1.Save();

            switch (SaveResult)
            {
            case  clsUser::enSaveResults::svSucceeded:
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ SUCCESS ] User updated successfully.                       |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";

                _PrintUser(User1);
                break;
            }
            case clsUser::enSaveResults::svFaildEmptyObject:
            {
                cout << "\n\t\t\t+--------------------------------------------------------------+\n";
                cout << "\t\t\t| [ ERROR ]   Not saved: the record is empty.                  |\n";
                cout << "\t\t\t+--------------------------------------------------------------+\n";
                break;

            }

            }

        }

    }
};
