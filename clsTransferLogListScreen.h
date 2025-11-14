#pragma once
#include<iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsScreen.h"




class clsTransferLogListScreen : protected clsScreen
{
    private:

    static void _PrintTransferLogRecordLine(clsBankClient::stTransferLogRecord TransferLogRecord)
    {
        cout << setw(8) << left << "" << "| " << setw(23) << left << TransferLogRecord.DateTime;
        cout << "| " << setw(8) << left << TransferLogRecord.SourceAccountNum;
        cout << "| " << setw(8) << left << TransferLogRecord.DestinationAccountNum;
        cout << "| " << setw(8) << left << TransferLogRecord.Amount;
        cout << "| " << setw(10) << left << TransferLogRecord.SourceAccountBalance;
        cout << "| " << setw(10) << left << TransferLogRecord.destinationAccountBalance;
        cout << "| " << setw(8) << left << TransferLogRecord.UserName;
    }





public:

	static void ShowTransfersLogListScreen() {

		vector <clsBankClient::stTransferLogRecord> vTransferLogRecords =  clsBankClient::GetTransferLogList();
		string Title = "\tTransfer Log List Screen";
		string SubTitle = "\t     (" + to_string(vTransferLogRecords.size()) + ") Record(s)";
		_DrawScreenHeader(Title, SubTitle);

         cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(23) << "Date/Time";
        cout << "| " << left << setw(8) << "s.Acct";
        cout << "| " << left << setw(8) << "d.Acct";
        cout << "| " << left << setw(8) << "Amount";
        cout << "| " << left << setw(10) << "s.Balance";
        cout << "| " << left << setw(10) << "d.Balance";
        cout << "| " << left << setw(8) << "User";

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;

        if(vTransferLogRecords.size()==0)
            cout << "\t\t\t\tNo Transfers Available In the System!";
        else {

            for (clsBankClient::stTransferLogRecord& TransferLog : vTransferLogRecords) {

                _PrintTransferLogRecordLine(TransferLog);
                cout << "\n";
            }

        }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "_________________________________________\n" << endl;
	}





};

