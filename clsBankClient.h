#pragma once
#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include"D:/MyLibrary/clsString.h"
#include"clsPerson.h"
#include "Global.h"




class clsBankClient : public clsPerson
{
private:

	enum enMode{EmptyMode=0,UpdateMode=1,AddClientMode=2};

	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	float _AccountBalance;
    bool _MarkForDelete = false;

    static clsBankClient _ConvertLineToClientObject(string Line, string Separator = "#//#") {

        vector<string> vClientData;

        vClientData = clsString::Split(Line, Separator);

        return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3], vClientData[4]
            , clsString::Decrypt(vClientData[5]), stod(vClientData[6]));

    }

    static string _ConvertClientObjectToLine(clsBankClient Client, string Separator="#//#") {

        string ClientLine = "";
        string ClientData[] = { Client.FirstName,Client.LastName,Client.Email,Client.Phone
        ,Client.AccountNumber,clsString::Encrypt(Client.PinCode)};

        for (string& ClientData : ClientData) {

            ClientLine += ClientData+Separator;
        }

        ClientLine += to_string(Client.AccountBalance);
        return ClientLine;
        
    }

    static clsBankClient _GetEmptyClientObject() {
        return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static vector<clsBankClient> _LoadClientsDataFromFile () {

        string FileName = "Clients";
        vector<clsBankClient> vClientsData;

        string Line = "";
        fstream MyFile;
        MyFile.open(FileName + ".txt", ios::in);

        if (MyFile.is_open()) {

            while (getline(MyFile, Line)) {

                clsBankClient Client = _ConvertLineToClientObject(Line);

                vClientsData.push_back(Client);

            }

            MyFile.close();
        }

        return vClientsData;
    }

    static void _AddDataLineToFile(string DataLine) {

        string FileName = "Clients";

        fstream MyFile;
        MyFile.open(FileName + ".txt", ios::out | ios::app);

        if (MyFile.is_open()) {
            
            MyFile << DataLine << "\n";

            MyFile.close();
        }


    }

    string _PrepareTransferInfo( clsBankClient ClientTransferTo,double Amount ,string UserName,string Separator="#//#") {

        string InfoLine = "";

        InfoLine += clsDate::GetSystemDateTimeString() + Separator;
        InfoLine += this->AccountNumber+ Separator;
        InfoLine += ClientTransferTo.AccountNumber + Separator;
        InfoLine += to_string(Amount) + Separator;
        InfoLine += to_string(this->AccountBalance) + Separator;
        InfoLine += to_string(ClientTransferTo.AccountBalance) + Separator;
        InfoLine += UserName;

        return InfoLine;
    }


    static void _SaveClientDataToFile(vector<clsBankClient> vClients)
    {
        string FileName = "Clients";
        fstream MyFile;
        MyFile.open(FileName + ".txt",ios::out | ios::trunc); // delete
        if (MyFile.is_open()) {
            MyFile.close();
        }
        string DataLine;

            for (clsBankClient& C : vClients)
            {
                if (!C.MarkForDelete)
                {
                    DataLine = _ConvertClientObjectToLine(C);
                    _AddDataLineToFile(DataLine);
                }
            }
       
    }
    
    void _Update() {

        vector<clsBankClient> ClientsData = _LoadClientsDataFromFile();

        for (clsBankClient& Client : ClientsData) {

            if (Client.AccountNumber == AccountNumber) {

                Client = *this;
                break;

            }

        }

        _SaveClientDataToFile(ClientsData);
    }

    void _AddNew() {

        _AddDataLineToFile(_ConvertClientObjectToLine(*this));
    }

    void _RegisterTransferLog(clsBankClient ClientTransferTo,double Amount,string UserName ,string Separator = "#//#") {

       string TransferInfo = _PrepareTransferInfo(ClientTransferTo, Amount,UserName ,Separator);
       string FileName = "TransferLog";

       fstream MyFile;
       MyFile.open(FileName + ".txt", ios::out | ios::app);

       if (MyFile.is_open()) {

           MyFile << TransferInfo << "\n";

           MyFile.close();
       }


   }

    struct stTransferLogRecord;

    static stTransferLogRecord _ConvertTransferLogStringToRecord(string TransferLogString,string Separator="#//#") {

        vector <string> TransferLogInfo = clsString::Split(TransferLogString, Separator);

        stTransferLogRecord TransferLogRecord;

        TransferLogRecord.DateTime = TransferLogInfo[0];
        TransferLogRecord.SourceAccountNum = TransferLogInfo[1];
        TransferLogRecord.DestinationAccountNum = TransferLogInfo[2];
        TransferLogRecord.Amount = stod(TransferLogInfo[3]);
        TransferLogRecord.SourceAccountBalance = stod(TransferLogInfo[4]);
        TransferLogRecord.destinationAccountBalance = stod(TransferLogInfo[5]);
        TransferLogRecord.UserName = TransferLogInfo[6];

        return TransferLogRecord;

    }
    
   static vector <stTransferLogRecord> _LoadTransferLogFile(string FileName, string Separator="#//#") {

       vector <stTransferLogRecord> vTransfersLogRecords;

       fstream MyFile;
       MyFile.open(FileName + ".txt", ios::in);

       if (MyFile.is_open()) {

           string InfoLine = "";

           while (getline(MyFile, InfoLine)) {

               stTransferLogRecord TransferLogRecord = _ConvertTransferLogStringToRecord(InfoLine);

               vTransfersLogRecords.push_back(TransferLogRecord);

           }

           MyFile.close();
       }

       return vTransfersLogRecords;

   }

public:
	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
		string AccountNumber, string PinCode, float AccountBalance) :
		clsPerson(FirstName, LastName, Email, Phone) {

		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;

	}

    string GetAccountNumber() {
        return _AccountNumber;
    }
    __declspec(property(get = GetAccountNumber)) string AccountNumber;

    void SetPinCode(string PinCode) {
        _PinCode = PinCode;
    }
    string GetPinCode() {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;


    void SetAccountBalance(float AccountBalance) {
        _AccountBalance = AccountBalance;
    }
    float GetAccountBalance() {
        return _AccountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

    bool GetMarkForDelete() {
        return _MarkForDelete;
    }
    void SetMarkForDelete(bool b) {
        _MarkForDelete = b;
    }
    __declspec(property(get = GetMarkForDelete, put = SetMarkForDelete)) bool MarkForDelete;
    

    void Print() {
        cout << "\nClient Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << FirstName;
        cout << "\nLastName    : " << LastName;
        cout << "\nFull Name   : " << FullName();
        cout << "\nEmail       : " << Email;
        cout << "\nPhone       : " << Phone;
        cout << "\nAcc. Number : " << _AccountNumber;
        cout << "\nPassword    : " << _PinCode;
        cout << "\nBalance     : " << _AccountBalance;
        cout << "\n___________________\n";
    }

   bool IsEmpty() {

        return (_Mode == enMode::EmptyMode);
   }

   static clsBankClient Find(string AccountNumber, string Password="") {

       string FileName = "Clients";
       vector<clsBankClient> vBankClients;

       fstream MyFile;
       MyFile.open(FileName + ".txt", ios::in);

       if (MyFile.is_open()) {

           string Line = "";

           while (getline(MyFile, Line)) {

               clsBankClient ClientData = _ConvertLineToClientObject(Line);

               if (Password == "") {
                   if (ClientData.AccountNumber == AccountNumber) {
                       MyFile.close();
                       return ClientData;
                   }
               }

               else {
                   if (ClientData.AccountNumber == AccountNumber && ClientData.PinCode == Password) {
                       MyFile.close();
                       return ClientData;
                   }

               }

               vBankClients.push_back(ClientData);

           }

           MyFile.close();
           return _GetEmptyClientObject();
       }

   }

   static clsBankClient GetAddNewClientObject(string AccountNumber) {
       clsBankClient Client(enMode::AddClientMode, "", "", "", "", AccountNumber, "", 0);
       return Client;

   }

   static bool IsClientExist(string AccountNumber) {
       clsBankClient ClientData = Find(AccountNumber);

       return (!ClientData.IsEmpty());
   }

   bool IsClientExist() {
       
       return IsClientExist(AccountNumber);
   }

   static enum enSaveResults { svFailedEmptyObject = 0, svSucceeded=1,svFailedAccountNumberExist=2};

   enSaveResults Save() {

       switch (_Mode) {
        
       case enMode::EmptyMode:
       {
           return enSaveResults::svFailedEmptyObject;
       }

       case enMode::UpdateMode:
       {
          
           _Update();
           return enSaveResults::svSucceeded;
       }

       case enMode::AddClientMode: {

           if (clsBankClient::IsClientExist(this->AccountNumber)) {
               return enSaveResults::svFailedAccountNumberExist;
           }

           else
           {
               _AddNew();
               this->_Mode = enMode::UpdateMode;
               return enSaveResults::svSucceeded;
           }

       }

       



       }


   }


   bool Delete() {

       vector<clsBankClient> vClientsData = _LoadClientsDataFromFile();

       for (clsBankClient& client : vClientsData) {

           if (client.AccountNumber == AccountNumber) {

               this->SetMarkForDelete(true);
               client = *this;
               break;
           }

       }

       _SaveClientDataToFile(vClientsData);
       *this = _GetEmptyClientObject();

       return true;
   }

   static vector<clsBankClient> GetClientsList() {
       return _LoadClientsDataFromFile();
   }

   static double GetTotalBalances() {

       double TotalBalance = 0;
       vector<clsBankClient> vClientsData = _LoadClientsDataFromFile();

       for (clsBankClient& Client : vClientsData) {

           TotalBalance += Client.AccountBalance;
       }
        
       return TotalBalance;
   }

   void Deposit(double Amount) {

       _AccountBalance += Amount;
       Save();
   }

   bool WithDraw(double Amount) {

       if (Amount > _AccountBalance)
           return false;
       else {
           _AccountBalance -= Amount;
           Save();
           return true;
       }
   }

   bool Transfer(double Amount, clsBankClient& ClientDestination, string UserName) {

       if (this->AccountBalance < Amount)
           return false;

       WithDraw(Amount);
       ClientDestination.Deposit(Amount);
       _RegisterTransferLog(ClientDestination, Amount, UserName);

       return true;
   }

   static struct stTransferLogRecord {

       string DateTime;
       string SourceAccountNum;
       string DestinationAccountNum;
       double SourceAccountBalance;
       double destinationAccountBalance;
       double Amount;
       string UserName;

   };

   static vector<stTransferLogRecord> GetTransferLogList() {

       string FileName = "TransferLog";
       return _LoadTransferLogFile(FileName);
   }


};

