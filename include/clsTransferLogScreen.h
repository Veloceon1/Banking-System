#pragma once

#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include <fstream>
#include "clsBankClient.h"
class clsTransferLogScreen :protected clsScreen
{

private:

    static void PrintTransferLogRecordLine(clsBankClient::stTrnsferLogRecord TransferLogRecord)
    {

        cout << "    | " << left << setw(21) << TransferLogRecord.DateTime;
        cout << " | " << left << setw(8) << TransferLogRecord.SourceAccountNumber;
        cout << " | " << left << setw(8) << TransferLogRecord.DestinationAccountNumber;
        cout << " | " << right << setw(11) << fixed << setprecision(2) << TransferLogRecord.Amount;
        cout << " | " << right << setw(11) << TransferLogRecord.srcBalanceAfter;
        cout << " | " << right << setw(11) << TransferLogRecord.destBalanceAfter;
        cout << " | " << left << setw(12) << TransferLogRecord.UserName << " |";

    }

public:

    static void ShowTransferLogScreen()
    {

        vector <clsBankClient::stTrnsferLogRecord> vTransferLogRecord = clsBankClient::GetTransfersLogList();

        string Title = "TRANSFER LOG";
        string SubTitle = to_string(vTransferLogRecord.size()) + " Record(s)";

        _DrawScreenHeader(Title, SubTitle);

        cout << "    +-----------------------+----------+----------+-------------+-------------+-------------+--------------+\n";
        cout << "    | " << left << setw(21) << "Date / Time";
        cout << " | " << left << setw(8) << "Source";
        cout << " | " << left << setw(8) << "Dest.";
        cout << " | " << right << setw(11) << "Amount";
        cout << " | " << right << setw(11) << "Src Balance";
        cout << " | " << right << setw(11) << "Dst Balance";
        cout << " | " << left << setw(12) << "User" << " |\n";
        cout << "    +-----------------------+----------+----------+-------------+-------------+-------------+--------------+\n";

        if (vTransferLogRecord.size() == 0)
            cout << "    | " << left << setw(100) << "No transfers available in the system." << " |\n";
        else

            for (clsBankClient::stTrnsferLogRecord Record : vTransferLogRecord)
            {

                PrintTransferLogRecordLine(Record);
                cout << endl;
            }

        cout << "    +-----------------------+----------+----------+-------------+-------------+-------------+--------------+\n";

    }
};
