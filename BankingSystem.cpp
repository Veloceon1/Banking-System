#include <vector>
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <cctype>
#include "clsString.h"

using namespace std;

const string ClientDataFileName = "Clients.txt";
const string UserDataFileName = "Users.txt";
const string FieldSeparator = "#//#";

struct sClientRecord
{

    bool IsMarkedForDeletion = false;
};
class clsClient {
    clsClient(string AccountNumber, string PINCode,
        string Name, string Phone, double AccountBalance);
private:
    string _AccountNumber = "";
    string _PINCode = "";
    string _Name = "";
    string _Phone = "";
    double _AccountBalance = 0.0;

public:

    string GetAccountNumber() const;

    string GetName() const;

    string GetPhone() const;

    double GetAccountBalance() const;

    bool SetName(string Name);
    bool SetPhone(string Phone);

    bool Deposit(double Amount);
    bool Withdraw(double Amount);

    void PrintInfo() const;
};
struct sUserRecord
{
    string Username = "";
    string Password = "";
    int PermissionMask = 0;
    bool IsMarkedForDeletion = false;
};


enum enAtmMenuOption
{
    QuickWithdrawal = 1,
    NormalWithdrawal,
    Deposit,
    CheckBalance,
    ATMLogout
};

enum enMainMenuOption
{
    ListClients = 1,
    AddClient,
    DeleteClient,
    UpdateClient,
    FindClient,
    ManageTransactions,
    ManageUsers,
    Logout
};

enum enTransactionMenuOption
{
    DepositFunds = 1,
    WithdrawFunds,
    ViewTotalBalances,
    BackToMainMenu
};

enum enUserManagementMenuOption
{
    ListUsers = 1,
    AddUser,
    DeleteUser,
    UpdateUser,
    FindUser,
    ReturnToMainMenu
};

enum enAccessPermission
{
    FullAccess = -1,
    CanListClients = 1,
    CanAddClients = 2,
    CanDeleteClients = 4,
    CanUpdateClients = 8,
    CanFindClients = 16,
    CanManageTransactions = 32,
    CanManageUsers = 64
};

enum enEntryMenuOption
{
    AdminLogin = 1,
    ATMLogin
};

sUserRecord CurrentUser;
sClientRecord CurrentClient;


void DisplayEntryMenu();
void LoginATMClient();
void DisplayATMMenu();
void DisplayNormalWithdrawalScreen();
void DisplayQuickWithdrawalScreen();
void HandleATMMenuSelection(enAtmMenuOption SelectedOption);
void PauseAndReturnToATMMenu();
void LoginUser();
void DisplayMainMenu();
void DisplayTransactionsMenu();
void DisplayManageUsersMenu();
void PauseAndReturnToTransactionsMenu();
void PauseAndReturnToUserManagementMenu();
void PauseAndReturnToMainMenu();
void DisplayClientDetails(const sClientRecord& Client);
void DisplayUserDetails(const sUserRecord& User);

sClientRecord ParseClientRecord(const string& Line, const string& Separator = FieldSeparator)
{
    sClientRecord Client;
    vector<string> ClientFields = clsString::Split(Line, Separator);

    if (ClientFields.size() >= 5)
    {
        Client.AccountNumber = ClientFields[0];
        Client.PINCode = ClientFields[1];
        Client.Name = ClientFields[2];
        Client.Phone = ClientFields[3];
        Client.AccountBalance = stod(ClientFields[4]);
    }

    return Client;
}

string FormatClientRecord(const sClientRecord& Client, const string& Separator = FieldSeparator)
{
    return Client.AccountNumber + Separator +
        Client.PINCode + Separator +
        Client.Name + Separator +
        Client.Phone + Separator +
        to_string(Client.AccountBalance);
}

sUserRecord ParseUserRecord(const string& Line, const string& Separator = FieldSeparator)
{
    sUserRecord User;
    vector<string> UserFields = clsString::Split(Line, Separator);

    if (UserFields.size() >= 3)
    {
        User.Username = UserFields[0];
        User.Password = UserFields[1];
        User.PermissionMask = stoi(UserFields[2]);
    }

    return User;
}

string FormatUserRecord(const sUserRecord& User, const string& Separator = FieldSeparator)
{
    return User.Username + Separator +
        User.Password + Separator +
        to_string(User.PermissionMask);
}



vector<sClientRecord> LoadClients(const string& FileName)
{
    vector<sClientRecord> Clients;
    fstream DataFile(FileName, ios::in);

    if (DataFile.is_open())
    {
        string Line;
        while (getline(DataFile, Line))
        {
            sClientRecord Client = ParseClientRecord(Line);
            if (!Client.AccountNumber.empty())
            {
                Clients.push_back(Client);
            }
        }
        DataFile.close();
    }

    return Clients;
}

void SaveClients(const string& FileName, const vector<sClientRecord>& Clients)
{
    fstream DataFile(FileName, ios::out);

    if (DataFile.is_open())
    {
        for (const sClientRecord& Client : Clients)
        {
            if (!Client.IsMarkedForDeletion)
            {
                DataFile << FormatClientRecord(Client) << '\n';
            }
        }
        DataFile.close();
    }
}


void SaveUsers(const string& FileName, const vector<sUserRecord>& Users)
{
    fstream DataFile(FileName, ios::out);

    if (DataFile.is_open())
    {
        for (const sUserRecord& User : Users)
        {
            if (!User.IsMarkedForDeletion)
            {
                DataFile << FormatUserRecord(User) << '\n';
            }
        }
        DataFile.close();
    }
}

vector<sUserRecord> LoadUsers(const string& FileName)
{
    vector<sUserRecord> Users;
    fstream DataFile(FileName, ios::in);

    if (DataFile.is_open())
    {
        string Line;
        while (getline(DataFile, Line))
        {
            sUserRecord User = ParseUserRecord(Line);
            if (!User.Username.empty())
            {
                Users.push_back(User);
            }
        }
        DataFile.close();
    }

    return Users;
}

void AppendRecordToFile(const string& FileName, const string& DataLine)
{
    fstream DataFile(FileName, ios::out | ios::app);

    if (DataFile.is_open())
    {
        DataFile << DataLine << '\n';
        DataFile.close();
    }
}




bool ClientExists(const string& AccountNumber, const string& FileName)
{
    vector<sClientRecord> Clients = LoadClients(FileName);

    for (const sClientRecord& Client : Clients)
    {
        if (Client.AccountNumber == AccountNumber)
        {
            return true;
        }
    }

    return false;
}

bool FindClientByAccountNumber(const string& AccountNumber, const vector<sClientRecord>& Clients, sClientRecord& Client)
{
    for (const sClientRecord& C : Clients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }

    return false;
}

bool MarkClientForDeletion(const string& AccountNumber, vector<sClientRecord>& Clients)
{
    for (sClientRecord& Client : Clients)
    {
        if (Client.AccountNumber == AccountNumber)
        {
            Client.IsMarkedForDeletion = true;
            return true;
        }
    }

    return false;
}

bool AuthenticateClient(const string& AccountNumber, const string& PINCode, sClientRecord& Client)
{
    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);
    for (const sClientRecord& ExistingClient : Clients)
    {
        if (ExistingClient.AccountNumber == AccountNumber && ExistingClient.PINCode == PINCode)
        {
            Client = ExistingClient;
            return true;
        }
    }
    return false;
}

bool LoadCurrentClient(string& AccountNumber, string& PINCode)
{
    return AuthenticateClient(AccountNumber, PINCode, CurrentClient);
}



bool UserExists(const string& Username, const string& FileName)
{
    vector<sUserRecord> Users = LoadUsers(FileName);

    for (const sUserRecord& User : Users)
    {
        if (User.Username == Username)
        {
            return true;
        }
    }

    return false;
}

bool FindUserByUsername(const string& Username, const vector<sUserRecord>& Users, sUserRecord& User)
{
    for (const sUserRecord& U : Users)
    {
        if (U.Username == Username)
        {
            User = U;
            return true;
        }
    }

    return false;
}

bool MarkUserForDeletion(const string& Username, vector<sUserRecord>& Users)
{
    for (sUserRecord& User : Users)
    {
        if (User.Username == Username)
        {
            User.IsMarkedForDeletion = true;
            return true;
        }
    }

    return false;
}

bool AuthenticateUser(const string& Username, const string& Password, sUserRecord& User)
{
    vector<sUserRecord> Users = LoadUsers(UserDataFileName);

    for (const sUserRecord& U : Users)
    {
        if (U.Username == Username && U.Password == Password)
        {
            User = U;
            return true;
        }
    }

    return false;
}

bool LoadCurrentUser(const string& Username, const string& Password)
{
    return AuthenticateUser(Username, Password, CurrentUser);
}


bool HasPermission(enAccessPermission Permission)
{
    if (CurrentUser.PermissionMask == enAccessPermission::FullAccess)
    {
        return true;
    }

    return (Permission & CurrentUser.PermissionMask) == Permission;
}





bool ConfirmAction(const string& Prompt)
{
    char Answer = 'N';
    cout << Prompt;
    cin >> Answer;
    return (toupper(static_cast<unsigned char>(Answer)) == 'Y');
}

string ReadAccountNumber()
{
    string AccountNumber = "";
    cout << "\nAccount number        : ";
    cin >> AccountNumber;
    return AccountNumber;
}

string ReadUsername()
{
    string Username = "";
    cout << "\nUsername              : ";
    cin >> Username;
    return Username;
}

short ReadMenuOptionInRange(short MinOption, short MaxOption)
{
    short Option = 0;

    cout << "\t\t  Select an option [" << MinOption << "-" << MaxOption << "]: ";
    cin >> Option;

    while (cin.fail() || Option < MinOption || Option > MaxOption)
    {
        cin.clear();
        cin.ignore(10000, '\n');

        cout << "\n\t\t  Invalid selection. Enter a number between "
            << MinOption << " and " << MaxOption << ": ";
        cin >> Option;
    }

    return Option;
}

short ReadMainMenuOption()
{
    return ReadMenuOptionInRange(1, 8);
}

short ReadTransactionMenuOption()
{
    return ReadMenuOptionInRange(1, 4);
}

short ReadUserManagementMenuOption()
{
    return ReadMenuOptionInRange(1, 6);
}


short  ReadQuickWithdrawOption()
{
    return ReadMenuOptionInRange(1, 9);
}

int    ReadWithdrawalAmount()
{
    int Amount = 0;

    cout << "\nEnter a withdrawal amount (positive multiple of 5): ";
    cin >> Amount;

    while (cin.fail() || Amount <= 0 || Amount % 5 != 0)
    {
        cin.clear();
        cin.ignore(10000, '\n');

        cout << "\nInvalid amount. Enter a positive multiple of 5: ";
        cin >> Amount;
    }

    return Amount;
}

double ReadDepositAmount()
{
    double DepositAmount = 0;

    cout << "\nEnter deposit amount: ";
    cin >> DepositAmount;

    while (cin.fail() || DepositAmount <= 0)
    {
        cin.clear();
        cin.ignore(10000, '\n');

        cout << "\nInvalid amount. Enter a positive deposit amount: ";
        cin >> DepositAmount;
    }

    return DepositAmount;
}

int ReadUserPermissionMask()
{
    int PermissionMask = 0;

    if (ConfirmAction("\nGrant full access? [Y/N]: "))
    {
        return enAccessPermission::FullAccess;
    }

    cout << "\nDo you want to give access to:\n";

    if (ConfirmAction("\nView client list [Y/N]? "))
        PermissionMask |= enAccessPermission::CanListClients;

    if (ConfirmAction("\nAdd clients [Y/N]? "))
        PermissionMask |= enAccessPermission::CanAddClients;

    if (ConfirmAction("\nDelete clients [Y/N]? "))
        PermissionMask |= enAccessPermission::CanDeleteClients;

    if (ConfirmAction("\nUpdate clients [Y/N]? "))
        PermissionMask |= enAccessPermission::CanUpdateClients;

    if (ConfirmAction("\nSearch clients [Y/N]? "))
        PermissionMask |= enAccessPermission::CanFindClients;

    if (ConfirmAction("\nManage transactions [Y/N]? "))
        PermissionMask |= enAccessPermission::CanManageTransactions;

    if (ConfirmAction("\nManage users [Y/N]? "))
        PermissionMask |= enAccessPermission::CanManageUsers;

    return PermissionMask;
}


sClientRecord ReadNewClientDetails()
{
    sClientRecord Client;

    cout << "Account Number          : ";
    getline(cin >> ws, Client.AccountNumber);

    while (ClientExists(Client.AccountNumber, ClientDataFileName))
    {
        cout << "\nError: Account number [" << Client.AccountNumber << "] already exists.\n\n";
        cout << "Enter another account number: ";
        getline(cin >> ws, Client.AccountNumber);
    }

    cout << "Security PIN            : ";
    getline(cin, Client.PINCode);

    cout << "Account holder name     : ";
    getline(cin, Client.Name);

    cout << "Contact number          : ";
    getline(cin, Client.Phone);

    cout << "Initial balance         : $";
    cin >> Client.AccountBalance;

    cout << "\n==============================================\n";
    return Client;
}

sClientRecord ReadUpdatedClientDetails(const string& AccountNumber)
{
    sClientRecord Client;
    Client.AccountNumber = AccountNumber;

    cout << "\n============================================================\n";
    cout << "                  UPDATE CLIENT INFORMATION\n";
    cout << "============================================================\n\n";

    cout << "Security PIN            : ";
    getline(cin >> ws, Client.PINCode);

    cout << "Account holder name     : ";
    getline(cin, Client.Name);

    cout << "Contact number          : ";
    getline(cin, Client.Phone);

    cout << "Account balance         : $";
    cin >> Client.AccountBalance;

    cout << "\n============================================================\n";
    return Client;
}


sUserRecord ReadNewUserDetails()
{
    sUserRecord User;

    cout << "Username              : ";
    getline(cin >> ws, User.Username);

    while (UserExists(User.Username, UserDataFileName))
    {
        cout << "\nError: [" << User.Username << "] already exists.\n\n";
        cout << "Enter another Username    : ";
        getline(cin >> ws, User.Username);
    }

    cout << "Password              : ";
    getline(cin, User.Password);

    User.PermissionMask = ReadUserPermissionMask();
    cout << "\n==============================================\n";
    return User;
}

sUserRecord ReadUpdatedUserDetails(const string& Username)
{
    sUserRecord User;
    User.Username = Username;

    cout << "\n============================================================\n";
    cout << "                  UPDATE USER INFORMATION\n";
    cout << "============================================================\n\n";

    cout << "Password      : ";
    getline(cin >> ws, User.Password);

    User.PermissionMask = ReadUserPermissionMask();

    cout << "\n============================================================\n";
    return User;
}


void AddClientRecord()
{
    sClientRecord Client = ReadNewClientDetails();
    AppendRecordToFile(ClientDataFileName, FormatClientRecord(Client));
    cout << "\nClient record created successfully.\n";
}

void AddClientRecords()
{
    do
    {
        system("cls");
        cout << "\n============================================================\n";
        cout << "                  NEW CLIENT REGISTRATION\n";
        cout << "============================================================\n";

        AddClientRecord();

    } while (ConfirmAction("\nAdd another client? [Y/N]: "));
}

bool DeleteClientByAccountNumber(const string& AccountNumber, vector<sClientRecord>& Clients)
{
    sClientRecord Client;

    if (!FindClientByAccountNumber(AccountNumber, Clients, Client))
    {
        cout << "\nError: Client with account number [" << AccountNumber << "] was not found.\n";
        return false;
    }

    DisplayClientDetails(Client);

    if (!ConfirmAction("\nConfirm deletion of this client account? [Y/N]: "))
    {
        cout << "\n============================================================\n";
        cout << "                   DELETION CANCELLED\n";
        cout << "============================================================\n";
        return false;
    }

    if (!MarkClientForDeletion(AccountNumber, Clients))
    {
        return false;
    }

    SaveClients(ClientDataFileName, Clients);
    Clients = LoadClients(ClientDataFileName);

    cout << "\nClient account deleted successfully.\n";
    return true;
}

bool UpdateClientByAccountNumber(const string& AccountNumber, vector<sClientRecord>& Clients)
{
    sClientRecord Client;

    if (!FindClientByAccountNumber(AccountNumber, Clients, Client))
    {
        cout << "\nError: Client with account number [" << AccountNumber << "] was not found.\n";
        return false;
    }

    DisplayClientDetails(Client);

    if (!ConfirmAction("\nConfirm client update? [Y/N]: "))
    {
        cout << "\n============================================================\n";
        cout << "                   UPDATE CANCELLED\n";
        cout << "============================================================\n";
        return false;
    }

    for (sClientRecord& CurrentClient : Clients)
    {
        if (CurrentClient.AccountNumber == AccountNumber)
        {
            CurrentClient = ReadUpdatedClientDetails(AccountNumber);
            break;
        }
    }

    SaveClients(ClientDataFileName, Clients);
    cout << "\nClient information updated successfully.\n";
    return true;
}


void AddUserRecord()
{
    sUserRecord User = ReadNewUserDetails();
    AppendRecordToFile(UserDataFileName, FormatUserRecord(User));
}

void AddUserRecords()
{
    do
    {
        system("cls");
        cout << "\n============================================================\n";
        cout << "                  NEW USER REGISTRATION\n";
        cout << "============================================================\n";

        AddUserRecord();

    } while (ConfirmAction("\nUser created successfully. Add another user? [Y/N]: "));
}

bool DeleteUserByUsername()
{
    string Username = ReadUsername();
    vector<sUserRecord> Users = LoadUsers(UserDataFileName);
    sUserRecord User;

    if (!FindUserByUsername(Username, Users, User))
    {
        cout << "\nError: User [" << Username << "] was not found.\n";
        return false;
    }

    DisplayUserDetails(User);

    if (!ConfirmAction("\nConfirm deletion of this user? [Y/N]: "))
    {
        cout << "\n============================================================\n";
        cout << "                   DELETION CANCELLED\n";
        cout << "============================================================\n";
        return false;
    }

    if (!MarkUserForDeletion(Username, Users))
    {
        return false;
    }

    SaveUsers(UserDataFileName, Users);
    cout << "\nUser account deleted successfully.\n";
    return true;
}

bool UpdateUserByUsername()
{
    string Username = ReadUsername();
    vector<sUserRecord> Users = LoadUsers(UserDataFileName);
    sUserRecord User;

    if (!FindUserByUsername(Username, Users, User))
    {
        cout << "\nError: User [" << Username << "] was not found.\n";
        return false;
    }

    DisplayUserDetails(User);

    if (!ConfirmAction("\nConfirm user update? [Y/N]: "))
    {
        cout << "\n============================================================\n";
        cout << "                   UPDATE CANCELLED\n";
        cout << "============================================================\n";
        return false;
    }

    for (sUserRecord& TargetUser : Users)
    {
        if (TargetUser.Username == Username)
        {
            TargetUser = ReadUpdatedUserDetails(Username);
            break;
        }
    }

    SaveUsers(UserDataFileName, Users);
    cout << "\nUser information updated successfully.\n";
    return true;
}


bool ProcessDeposit(const string& AccountNumber, double DepositAmount, vector<sClientRecord>& Clients)
{
    while (cin.fail() || DepositAmount <= 0)
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "\nInvalid amount. Enter a positive deposit amount: ";
        cin >> DepositAmount;
    }

    if (!ConfirmAction("\nConfirm deposit? [Y/N]: "))
    {
        cout << "\n============================================================\n";
        cout << "                 DEPOSIT CANCELLED\n";
        cout << "============================================================\n";
        return false;
    }

    for (sClientRecord& Client : Clients)
    {
        if (Client.AccountNumber == AccountNumber)
        {
            Client.AccountBalance += DepositAmount;
            SaveClients(ClientDataFileName, Clients);

            cout << "\n============================================================\n";
            cout << "                 DEPOSIT COMPLETED SUCCESSFULLY\n";
            cout << "============================================================\n";
            cout << "\nDeposit amount         : $" << fixed << setprecision(2) << DepositAmount;
            cout << "\nNew balance            : $" << fixed << setprecision(2) << Client.AccountBalance;
            cout << "\n============================================================\n";
            return true;
        }
    }

    cout << "\nError: Client account was not found.\n";
    return false;
}

bool ProcessWithdrawal(const string& AccountNumber, double WithdrawAmount, vector<sClientRecord>& Clients)
{
    for (sClientRecord& Client : Clients)
    {
        if (Client.AccountNumber == AccountNumber)
        {
            while (cin.fail() || WithdrawAmount <= 0 || WithdrawAmount > Client.AccountBalance)
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "\nInvalid withdrawal amount.\n";
                cout << "Available balance      : $" << fixed << setprecision(2) << Client.AccountBalance;
                cout << "\nEnter a valid withdrawal amount: ";
                cin >> WithdrawAmount;
            }

            if (!ConfirmAction("\nConfirm withdrawal? [Y/N]: "))
            {
                cout << "\n============================================================\n";
                cout << "                WITHDRAWAL CANCELLED\n";
                cout << "============================================================\n";
                return false;
            }

            Client.AccountBalance -= WithdrawAmount;
            SaveClients(ClientDataFileName, Clients);

            cout << "\n============================================================\n";
            cout << "               WITHDRAWAL COMPLETED SUCCESSFULLY\n";
            cout << "============================================================\n";
            cout << "\nWithdrawal amount      : $" << fixed << setprecision(2) << WithdrawAmount;
            cout << "\nRemaining balance      : $" << fixed << setprecision(2) << Client.AccountBalance;
            cout << "\n============================================================\n";
            return true;
        }
    }

    cout << "\nError: Client account was not found.\n";
    return false;
}

short GetQuickWithdrawalAmount(short SelectedOption)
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

void HandleNormalWithdrawal()
{
    double WithdrawalAmount = ReadWithdrawalAmount();

    if (WithdrawalAmount > CurrentClient.AccountBalance)
    {
        cout << "\nInsufficient funds. Please enter a lower amount:\n";

        cout << "\n\t\t----------------------------------------------\n";
        cout << "\t\tPress any key to continue...";

        system("pause>0");
        DisplayNormalWithdrawalScreen();

        return;
    }

    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);

    if (ProcessWithdrawal(CurrentClient.AccountNumber, WithdrawalAmount, Clients))
    {
        CurrentClient.AccountBalance -= WithdrawalAmount;
    }
}

void HandleQuickWithdrawal(short SelectedOption)
{
    if (SelectedOption == 9)
    {
        return;
    }

    double WithdrawalAmount = GetQuickWithdrawalAmount(SelectedOption);

    if (WithdrawalAmount > CurrentClient.AccountBalance)
    {
        cout << "\nInsufficient funds. Please enter a lower amount:\n";

        cout << "\n\t\t----------------------------------------------\n";
        cout << "\t\tPress any key to continue...";

        system("pause>0");
        DisplayQuickWithdrawalScreen();

        return;
    }

    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);

    if (ProcessWithdrawal(CurrentClient.AccountNumber, WithdrawalAmount, Clients))
    {
        CurrentClient.AccountBalance -= WithdrawalAmount;
    }
}



void DisplayAccessDeniedMessage()
{
    cout << "\n                ------------------------------------------------\n";
    cout << "                Access Denied\n";
    cout << "                You do not have permission to perform this action. Contact your administrator.\n";
    cout << "                ------------------------------------------------\n";
}


void DisplayClientDetails(const sClientRecord& Client)
{
    cout << "\n";
    cout << "\t\t  ================================================================\n";
    cout << "\t\t                       CLIENT ACCOUNT DETAILS\n";
    cout << "\t\t  ================================================================\n\n";

    cout << "\t\t    Account number    : " << Client.AccountNumber << '\n';
    cout << "\t\t    Account Holder    : " << Client.Name << '\n';
    cout << "\t\t    Contact number    : " << Client.Phone << '\n';
    cout << "\t\t    Account balance   : $" << fixed << setprecision(2) << Client.AccountBalance << '\n';

    cout << "\n\t\t  ================================================================\n";
}

void DisplayClientTableRow(const sClientRecord& Client)
{
    cout << "\t\t  | " << left << setw(15) << Client.AccountNumber
        << " | " << setw(30) << Client.Name
        << " | " << setw(13) << Client.Phone
        << " | " << right << setw(12) << fixed << setprecision(2) << Client.AccountBalance << " |\n";
}

void DisplayClientsTable(const vector<sClientRecord>& Clients)
{
    const string Border = "+-----------------+--------------------------------+---------------+--------------+";

    cout << "\n\n";
    cout << "\t\t\t                       [ CLIENT DIRECTORY ]\n\n";
    cout << "\t\t  Total client records: " << Clients.size() << "\n";
    cout << "\t\t  " << Border << "\n";
    cout << "\t\t  | " << left << setw(15) << "Account Number"
        << " | " << setw(30) << "Account name"
        << " | " << setw(13) << "Contact number"
        << " | " << right << setw(12) << "Balance" << " |\n";
    cout << "\t\t  " << Border << "\n";

    if (Clients.empty())
    {
        cout << "\t\t  No client records found.\n";
    }
    else
    {
        for (const sClientRecord& Client : Clients)
        {
            DisplayClientTableRow(Client);
        }
    }

    cout << "\t\t  " << Border << "\n\n";
}


void DisplayUserDetails(const sUserRecord& User)
{
    cout << "\n";
    cout << "\t\t  ================================================================\n";
    cout << "\t\t                          USER DETAILS\n";
    cout << "\t\t  ================================================================\n\n";

    cout << "\t\t    Username     : " << User.Username << '\n';
    cout << "\t\t    Password     : [HIDDEN]" << '\n';
    cout << "\t\t    Access permissions : " << User.PermissionMask << '\n';

    cout << "\n\t\t  ================================================================\n";
}

void DisplayUserTableRow(const sUserRecord& User)
{
    cout << "\t\t  | " << left << setw(15) << User.Username
        << " | " << setw(15) << "[HIDDEN]"
        << " | " << left << setw(12) << User.PermissionMask << " |\n";
}

void DisplayUsersTable()
{
    vector<sUserRecord> Users = LoadUsers(UserDataFileName);
    const string Border = "+-----------------+-----------------+--------------+";

    cout << "\n\n";
    cout << "\t\t\t               [ USERS LIST ]\n\n";
    cout << "\t\t  Total user records: " << Users.size() << "\n";
    cout << "\t\t  " << Border << "\n";
    cout << "\t\t  | " << left << setw(15) << "Username"
        << " | " << setw(15) << "Password"
        << " | " << left << setw(12) << "Access rights" << " |\n";
    cout << "\t\t  " << Border << "\n";

    if (Users.empty())
    {
        cout << "\t\t  No user records found.\n";
    }
    else
    {
        for (const sUserRecord& User : Users)
        {
            DisplayUserTableRow(User);
        }
    }

    cout << "\t\t  " << Border << "\n\n";
}


void DisplayATMDepositScreen()
{
    system("cls");

    cout << "\n================================================================\n";
    cout << "\t\t      [ DEPOSIT ]\n";
    cout << "================================================================\n\n";

    double DepositAmount = ReadDepositAmount();

    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);

    if (ProcessDeposit(CurrentClient.AccountNumber, DepositAmount, Clients))
    {
        CurrentClient.AccountBalance += DepositAmount;
    }
}

void DisplayNormalWithdrawalScreen()
{
    system("cls");

    cout << "\n================================================================\n";
    cout << "\t\t      [ NORMAL WITHDRAWAL ]\n";
    cout << "================================================================\n\n";

    HandleNormalWithdrawal();
}

void DisplayQuickWithdrawalScreen()
{
    system("cls");

    cout << "\n================================================================\n";
    cout << "\t\t      [ QUICK WITHDRAWAL ]\n";
    cout << "================================================================\n\n";

    cout << "\t[1] 20\t\t[2] 50\n";
    cout << "\t[3] 100\t\t[4] 200\n";
    cout << "\t[5] 400\t\t[6] 600\n";
    cout << "\t[7] 800\t\t[8] 1000\n";
    cout << "\t[9] Exit\n";

    cout << "================================================================\n\n";
    cout << "\t\tAvailable balance: $" << CurrentClient.AccountBalance << "\n\n";

    HandleQuickWithdrawal(ReadQuickWithdrawOption());
}

void DisplayBalanceScreen()
{
    system("cls");

    cout << "\n\t\t===================================================================\n";
    cout << "\t\t                        ACCOUNT BALANCE\n";
    cout << "\t\t===================================================================\n\n";

    cout << "\t\tAvailable balance: $" << CurrentClient.AccountBalance << "\n\n";
}



void DisplayClientsList()
{
    system("cls");
    if (!HasPermission(enAccessPermission::CanListClients))
    {
        DisplayAccessDeniedMessage();
        return;
    }

    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);
    DisplayClientsTable(Clients);
}

void DisplayAddClientScreen()
{
    system("cls");
    if (!HasPermission(enAccessPermission::CanAddClients))
    {
        DisplayAccessDeniedMessage();
        return;
    }

    AddClientRecords();
}

void DisplayDeleteClientScreen()
{
    system("cls");
    if (!HasPermission(enAccessPermission::CanDeleteClients))
    {
        DisplayAccessDeniedMessage();
        return;
    }

    cout << "\n============================================================\n";
    cout << "                      DELETE CLIENT ACCOUNT\n";
    cout << "============================================================\n";

    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);
    string AccountNumber = ReadAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, Clients);
}

void DisplayUpdateClientScreen()
{
    system("cls");
    if (!HasPermission(enAccessPermission::CanUpdateClients))
    {
        DisplayAccessDeniedMessage();
        return;
    }

    cout << "\n============================================================\n";
    cout << "                      UPDATE CLIENT INFORMATION\n";
    cout << "============================================================\n";

    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);
    string AccountNumber = ReadAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, Clients);
}

void DisplayFindClientScreen()
{
    system("cls");
    if (!HasPermission(enAccessPermission::CanFindClients))
    {
        DisplayAccessDeniedMessage();
        return;
    }

    cout << "\n============================================================\n";
    cout << "                       FIND CLIENT ACCOUNT\n";
    cout << "============================================================\n";

    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);
    string AccountNumber = ReadAccountNumber();
    sClientRecord Client;

    if (FindClientByAccountNumber(AccountNumber, Clients, Client))
    {
        DisplayClientDetails(Client);
    }
    else
    {
        cout << "\nClient with account number (" << AccountNumber << ") was not found.\n";
    }
}


void DisplayDepositScreen()
{
    system("cls");
    cout << "\n================================================================\n";
    cout << "\t\t      [ DEPOSIT TRANSACTION ]\n";
    cout << "================================================================\n\n";

    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);
    string AccountNumber = ReadAccountNumber();
    sClientRecord Client;

    while (!FindClientByAccountNumber(AccountNumber, Clients, Client))
    {
        cout << "\nClient with account number (" << AccountNumber << ") was NOT found.\n";
        cout << "Enter another Account Number: ";
        cin >> AccountNumber;
    }

    DisplayClientDetails(Client);

    double DepositAmount = 0;
    cout << "\nDeposit amount         : $";
    cin >> DepositAmount;

    ProcessDeposit(AccountNumber, DepositAmount, Clients);
}

void DisplayWithdrawalScreen()
{
    system("cls");
    cout << "\n================================================================\n";
    cout << "\t\t      [ WITHDRAWAL TRANSACTION ]\n";
    cout << "================================================================\n\n";

    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);
    string AccountNumber = ReadAccountNumber();
    sClientRecord Client;

    while (!FindClientByAccountNumber(AccountNumber, Clients, Client))
    {
        cout << "\nClient with account number (" << AccountNumber << ") was NOT found.\n";
        cout << "Enter another Account Number: ";
        cin >> AccountNumber;
    }

    DisplayClientDetails(Client);

    double WithdrawAmount = 0;
    cout << "\nWithdrawal amount      : $";
    cin >> WithdrawAmount;

    while (cin.fail() || WithdrawAmount <= 0 || WithdrawAmount > Client.AccountBalance)
    {
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\nInvalid input. Please enter a numeric amount: ";
        }
        else
        {
            cout << "\nAmount exceeds the available balance!\n";
            cout << "Current balance        : $" << fixed << setprecision(2) << Client.AccountBalance << "\n";
            cout << "\nPlease enter a smaller amount: ";
        }
        cin >> WithdrawAmount;
    }

    ProcessWithdrawal(AccountNumber, WithdrawAmount, Clients);
}

void DisplayTotalBalancesScreen()
{
    system("cls");
    vector<sClientRecord> Clients = LoadClients(ClientDataFileName);
    const string Border = "\t\t+-----------------+--------------------------------+--------------+";

    cout << "\n\t\t===================================================================\n";
    cout << "\t\t                        ACCOUNT BALANCE SUMMARY\n";
    cout << "\t\t===================================================================\n\n";
    cout << "\t\tTotal Records: " << Clients.size() << "\n\n";
    cout << Border << '\n';
    cout << "\t\t| " << left << setw(15) << "Account Number"
        << " | " << left << setw(30) << "Client name"
        << " | " << right << setw(12) << "Balance" << " |\n";
    cout << Border << '\n';

    double TotalBalances = 0.0;

    if (Clients.empty())
    {
        cout << "\t\tNo clients available in the system.\n";
    }
    else
    {
        for (const sClientRecord& Client : Clients)
        {
            cout << "\t\t| "
                << left << setw(15) << Client.AccountNumber
                << " | " << left << setw(30) << Client.Name
                << " | " << right << setw(12) << fixed << setprecision(2) << Client.AccountBalance << " |\n";
            TotalBalances += Client.AccountBalance;
        }
    }

    cout << Border << "\n\n";
    cout << "\t\tTotal Balances = $" << fixed << setprecision(2) << TotalBalances << "\n\n";
}

void HandleTransactionMenuSelection(enTransactionMenuOption Option)
{
    switch (Option)
    {
    case enTransactionMenuOption::DepositFunds:
        DisplayDepositScreen();
        PauseAndReturnToTransactionsMenu();
        break;

    case enTransactionMenuOption::WithdrawFunds:
        DisplayWithdrawalScreen();
        PauseAndReturnToTransactionsMenu();
        break;

    case enTransactionMenuOption::ViewTotalBalances:
        DisplayTotalBalancesScreen();
        PauseAndReturnToTransactionsMenu();
        break;

    case enTransactionMenuOption::BackToMainMenu:
        DisplayMainMenu();
        break;
    }
}

void DisplayTransactionsMenu()
{
    system("cls");
    if (!HasPermission(enAccessPermission::CanManageTransactions))
    {
        DisplayAccessDeniedMessage();
        PauseAndReturnToMainMenu();
        return;
    }

    cout << "\t\t  ================================================================\n";
    cout << "\t\t                      TRANSACTION MENU\n";
    cout << "\t\t  ================================================================\n\n\n";
    cout << "\t\t          [1]   Deposit\n\n";
    cout << "\t\t          [2]   Withdraw\n\n";
    cout << "\t\t          [3]   Total Balances\n\n";
    cout << "\t\t          [4]   Main Menu\n\n\n";
    cout << "\t\t  ================================================================\n";

    HandleTransactionMenuSelection(static_cast<enTransactionMenuOption>(ReadTransactionMenuOption()));
}

void PauseAndReturnToTransactionsMenu()
{
    cout << "\n\t\t----------------------------------------------\n";
    cout << "\t\tPress any key to return to the transaction menu...";
    system("pause>0");
    DisplayTransactionsMenu();
}


void DisplayUsersListScreen()
{
    system("cls");
    DisplayUsersTable();
}

void DisplayAddUserScreen()
{
    system("cls");
    AddUserRecords();
}

void DisplayDeleteUserScreen()
{
    system("cls");
    cout << "\n============================================================\n";
    cout << "                      DELETE USER ACCOUNT\n";
    cout << "============================================================\n";

    DeleteUserByUsername();
}

void DisplayUpdateUserScreen()
{
    system("cls");
    cout << "\n============================================================\n";
    cout << "                      UPDATE USER INFORMATION\n";
    cout << "============================================================\n";

    UpdateUserByUsername();
}

void DisplayFindUserScreen()
{
    system("cls");
    cout << "\n============================================================\n";
    cout << "                       FIND USER ACCOUNT\n";
    cout << "============================================================\n";

    string Username = ReadUsername();
    vector<sUserRecord> Users = LoadUsers(UserDataFileName);
    sUserRecord User;

    if (FindUserByUsername(Username, Users, User))
    {
        DisplayUserDetails(User);
    }
    else
    {
        cout << "\nUser with (" << Username << ") was not found.\n";
    }
}


void HandleUserManagementSelection(enUserManagementMenuOption Option)
{
    switch (Option)
    {
    case enUserManagementMenuOption::ListUsers:
        DisplayUsersListScreen();
        PauseAndReturnToUserManagementMenu();
        break;

    case enUserManagementMenuOption::AddUser:
        DisplayAddUserScreen();
        PauseAndReturnToUserManagementMenu();
        break;

    case enUserManagementMenuOption::DeleteUser:
        DisplayDeleteUserScreen();
        PauseAndReturnToUserManagementMenu();
        break;

    case enUserManagementMenuOption::UpdateUser:
        DisplayUpdateUserScreen();
        PauseAndReturnToUserManagementMenu();
        break;

    case enUserManagementMenuOption::FindUser:
        DisplayFindUserScreen();
        PauseAndReturnToUserManagementMenu();
        break;

    case enUserManagementMenuOption::ReturnToMainMenu:
        DisplayMainMenu();
        break;
    }
}

void DisplayManageUsersMenu()
{
    system("cls");
    if (!HasPermission(enAccessPermission::CanManageUsers))
    {
        DisplayAccessDeniedMessage();
        PauseAndReturnToMainMenu();
        return;
    }

    cout << "\t\t  ================================================================\n";
    cout << "\t\t                       USER MANAGEMENT MENU\n";
    cout << "\t\t  ================================================================\n\n\n";
    cout << "\t\t          [1]   List Users\n\n";
    cout << "\t\t          [2]   Add New User\n\n";
    cout << "\t\t          [3]   Delete User\n\n";
    cout << "\t\t          [4]   Update User\n\n";
    cout << "\t\t          [5]   Find User\n\n";
    cout << "\t\t          [6]   Main Menu\n\n\n";
    cout << "\t\t  ================================================================\n";

    HandleUserManagementSelection(static_cast<enUserManagementMenuOption>(ReadUserManagementMenuOption()));
}

void PauseAndReturnToUserManagementMenu()
{
    cout << "\n\t\t----------------------------------------------\n";
    cout << "\t\tPress any key to return to USER MANAGEMENT MENU...";
    system("pause>0");
    DisplayManageUsersMenu();
}


void PauseAndReturnToMainMenu()
{
    cout << "\n\t\t----------------------------------------------\n";
    cout << "\t\tPress any key to return to the main menu...";
    system("pause>0");
    DisplayMainMenu();
}

void HandleMainMenuSelection(enMainMenuOption Option)
{
    switch (Option)
    {
    case enMainMenuOption::ListClients:
        DisplayClientsList();
        PauseAndReturnToMainMenu();
        break;

    case enMainMenuOption::AddClient:
        DisplayAddClientScreen();
        PauseAndReturnToMainMenu();
        break;

    case enMainMenuOption::DeleteClient:
        DisplayDeleteClientScreen();
        PauseAndReturnToMainMenu();
        break;

    case enMainMenuOption::UpdateClient:
        DisplayUpdateClientScreen();
        PauseAndReturnToMainMenu();
        break;

    case enMainMenuOption::FindClient:
        DisplayFindClientScreen();
        PauseAndReturnToMainMenu();
        break;

    case enMainMenuOption::ManageTransactions:
        DisplayTransactionsMenu();
        break;

    case enMainMenuOption::ManageUsers:
        DisplayManageUsersMenu();
        break;

    case enMainMenuOption::Logout:
        system("cls");
        DisplayEntryMenu();
        return;
    }
}

void DisplayMainMenu()
{
    system("cls");
    cout << "\n\n";
    cout << "\t\t  +================================================================+\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |                 CLIENT MANAGEMENT SYSTEM                       |\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  +================================================================+\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |                         MAIN MENU                              |\n";
    cout << "\t\t  |________________________________________________________________|\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |       [1]   List All Clients                                   |\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |       [2]   Add New Client                                     |\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |       [3]   Delete Client                                      |\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |       [4]   Update Client Information                          |\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |       [5]   Search Clients                                     |\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |       [6]   Manage Transactions                                |\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |       [7]   Manage Users                                       |\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  |       [8]   Logout                                             |\n";
    cout << "\t\t  |                                                                |\n";
    cout << "\t\t  +================================================================+\n\n";

    HandleMainMenuSelection(static_cast<enMainMenuOption>(ReadMainMenuOption()));
}


void PauseAndReturnToATMMenu()
{
    cout << "\n\t\t----------------------------------------------\n";
    cout << "\t\tPress any key to return to the main menu...";

    system("pause>0");
    DisplayATMMenu();
}

void HandleATMMenuSelection(enAtmMenuOption SelectedOption)
{
    switch (SelectedOption)
    {
    case enAtmMenuOption::QuickWithdrawal:
        DisplayQuickWithdrawalScreen();
        PauseAndReturnToATMMenu();
        break;

    case enAtmMenuOption::NormalWithdrawal:
        DisplayNormalWithdrawalScreen();
        PauseAndReturnToATMMenu();
        break;

    case enAtmMenuOption::Deposit:
        DisplayATMDepositScreen();
        PauseAndReturnToATMMenu();
        break;

    case enAtmMenuOption::CheckBalance:
        DisplayBalanceScreen();
        PauseAndReturnToATMMenu();
        break;

    case enAtmMenuOption::ATMLogout:
        DisplayEntryMenu();
        return;
    }
}

void DisplayATMMenu()
{
    system("cls");

    cout << "\n\n";
    cout << "\t\t  +--------------------------------------------------------------+\n";
    cout << "\t\t  |                                                              |\n";
    cout << "\t\t  |                         ATM SYSTEM                           |\n";
    cout << "\t\t  |                                                              |\n";
    cout << "\t\t  +--------------------------------------------------------------+\n";
    cout << "\t\t  |                                                              |\n";
    cout << "\t\t  |       [1]  Quick Withdrawal                                  |\n";
    cout << "\t\t  |                                                              |\n";
    cout << "\t\t  |       [2]  Normal Withdrawal                                 |\n";
    cout << "\t\t  |                                                              |\n";
    cout << "\t\t  |       [3]  Deposit                                           |\n";
    cout << "\t\t  |                                                              |\n";
    cout << "\t\t  |       [4]  Check Balance                                     |\n";
    cout << "\t\t  |                                                              |\n";
    cout << "\t\t  |       [5]  Logout                                            |\n";
    cout << "\t\t  |                                                              |\n";
    cout << "\t\t  +--------------------------------------------------------------+\n";

    HandleATMMenuSelection(static_cast<enAtmMenuOption>(ReadMenuOptionInRange(1, 5)));
}


void LoginATMClient()
{
    bool LoginFailed = false;
    string AccountNumber, PINCode;

    do
    {
        system("cls");
        cout << "==================================================\n";
        cout << "                      ATM LOGIN\n";
        cout << "==================================================\n";

        if (LoginFailed)
        {
            cout << "\nInvalid account number or PIN.\n\n";
        }

        cout << "Account number: ";
        cin >> AccountNumber;
        cout << "PIN: ";
        cin >> PINCode;

        LoginFailed = !LoadCurrentClient(AccountNumber, PINCode);
    } while (LoginFailed);

    DisplayATMMenu();
}

void LoginUser()
{
    bool LoginFailed = false;
    string Password;
    string Username;

    do
    {
        system("cls");
        cout << "==================================================\n";
        cout << "                    SYSTEM LOGIN\n";
        cout << "==================================================\n";

        if (LoginFailed)
        {
            cout << "\nInvalid username or password. Please try again.\n\n";
        }

        cout << "Username              : ";
        cin >> Username;

        cout << "Password              : ";
        cin >> Password;

        LoginFailed = !LoadCurrentUser(Username, Password);

    } while (LoginFailed);

    DisplayMainMenu();
}

void DisplayEntryMenu()
{
    system("cls");
    cout << "\n============================================================\n";
    cout << "                    BANKING SYSTEM\n";
    cout << "============================================================\n\n";
    cout << "[1] Bank Management Login\n";
    cout << "[2] ATM Login\n\n";
    cout << "============================================================\n";

    short Option = ReadMenuOptionInRange(1, 2);
    if (Option == enEntryMenuOption::AdminLogin)
        LoginUser();
    else
        LoginATMClient();
}

int main()
{
    DisplayEntryMenu();
    return 0;
}