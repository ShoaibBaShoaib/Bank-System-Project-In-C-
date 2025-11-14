#pragma once

#include <iostream>
#include <string>
#include "clsPerson.h"
#include "D:/MyLibrary/clsString.h"
#include <vector>
#include <fstream>
#include "D:/MyLibrary/clsDate.h"
#include "D:/MyLibrary/clsString.h"

using namespace std;

class clsUser : public clsPerson {
private:
    enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };
    enMode _Mode;
    string _UserName;
    string _Password;
    int _Permissions;
    bool _MarkedForDelete = false;

    struct stLoginRegisterRecord;

    static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string Line, string Separator = "#//#") {
        stLoginRegisterRecord LoginRegisterRecord;
        vector<string> LoginRegisterDataLine = clsString::Split(Line, Separator);
        LoginRegisterRecord.DateTime = LoginRegisterDataLine[0];
        LoginRegisterRecord.UserName = LoginRegisterDataLine[1];
        LoginRegisterRecord.Password = clsString::Decrypt( LoginRegisterDataLine[2]);
        LoginRegisterRecord.Permissions = stoi(LoginRegisterDataLine[3]);
        return LoginRegisterRecord;
    }

    string _PrepareLogInRecord(string Seperator = "#//#") {
        string LoginRecord = "";
        LoginRecord += clsDate::GetSystemDateTimeString() + Seperator;
        LoginRecord += UserName + Seperator;
        LoginRecord += clsString::Encrypt(Password) + Seperator;
        LoginRecord += to_string(Permissions);
        return LoginRecord;
    }
    
    static clsUser _ConvertLinetoUserObject(string Line, string Seperator = "#//#") {
        vector<string> vUserData = clsString::Split(Line, Seperator);
        return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2],
                       vUserData[3], vUserData[4], clsString::Decrypt(vUserData[5]), stoi(vUserData[6]));
    }

    static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#") {
        string UserRecord = "";
        UserRecord += User.FirstName + Seperator;
        UserRecord += User.LastName + Seperator;
        UserRecord += User.Email + Seperator;
        UserRecord += User.Phone + Seperator;
        UserRecord += User.UserName + Seperator;
        UserRecord += clsString::Encrypt( User.Password )+ Seperator;
        UserRecord += to_string(User.Permissions);
        return UserRecord;
    }

    static vector<clsUser> _LoadUsersDataFromFile() {
        vector<clsUser> vUsers;
        fstream MyFile("Users.txt", ios::in);
        if (MyFile.is_open()) {
            string Line;
            while (getline(MyFile, Line)) {
                clsUser User = _ConvertLinetoUserObject(Line);
                vUsers.push_back(User);
            }
            MyFile.close();
        }
        return vUsers;
    }

    static void _SaveUsersDataToFile(vector<clsUser> vUsers) {
        fstream MyFile("Users.txt", ios::out);
        if (MyFile.is_open()) {
            for (clsUser U : vUsers) {
                if (!U.MarkedForDeleted()) {
                    string DataLine = _ConverUserObjectToLine(U);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }
    }

    void _Update() {
        vector<clsUser> _vUsers = _LoadUsersDataFromFile();
        for (clsUser& U : _vUsers) {
            if (U.UserName == UserName) {
                U = *this;
                break;
            }
        }
        _SaveUsersDataToFile(_vUsers);
    }

    void _AddNew() {
        _AddDataLineToFile(_ConverUserObjectToLine(*this));
    }

    void _AddDataLineToFile(string stDataLine) {
        fstream MyFile("Users.txt", ios::out | ios::app);
        if (MyFile.is_open()) {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    static clsUser _GetEmptyUserObject() {
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

public:
    enum enPermissions {
        eAll = -1,
        pListClients = 1,
        pAddNewClient = 2,
        pDeleteClient = 4,
        pUpdateClients = 8,
        pFindClient = 16,
        pTranactions = 32,
        pManageUsers = 64,
        pLoginRegesters=128
    };

    struct stLoginRegisterRecord {
        string DateTime;
        string UserName;
        string Password;
        int Permissions;
    };

    clsUser(enMode Mode, string FirstName, string LastName,
            string Email, string Phone, string UserName, string Password,
            int Permissions)
        : clsPerson(FirstName, LastName, Email, Phone) {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permissions = Permissions;
    }

    bool IsEmpty() { return (_Mode == enMode::EmptyMode); }
    bool MarkedForDeleted() { return _MarkedForDelete; }

    string GetUserName() { return _UserName; }
    void SetUserName(string UserName) { _UserName = UserName; }
    __declspec(property(get = GetUserName, put = SetUserName)) string UserName;

    void SetPassword(string Password) { _Password = Password; }
    string GetPassword() { return _Password; }
    __declspec(property(get = GetPassword, put = SetPassword)) string Password;

    void SetPermissions(int Permissions) { _Permissions = Permissions; }
    int GetPermissions() { return _Permissions; }
    __declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

    static clsUser Find(string UserName) {
        fstream MyFile("Users.txt", ios::in);
        if (MyFile.is_open()) {
            string Line;
            while (getline(MyFile, Line)) {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.UserName == UserName) {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUserObject();
    }

    static clsUser Find(string UserName, string Password) {
        fstream MyFile("Users.txt", ios::in);
        if (MyFile.is_open()) {
            string Line;
            while (getline(MyFile, Line)) {
                clsUser User = _ConvertLinetoUserObject(Line);
                if (User.UserName == UserName && User.Password == Password) {
                    MyFile.close();
                    return User;
                }
            }
            MyFile.close();
        }
        return _GetEmptyUserObject();
    }

    enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };

    enSaveResults Save() {
        switch (_Mode) {
            case enMode::EmptyMode:
                if (IsEmpty())
                    return svFaildEmptyObject;
                break;
            case enMode::UpdateMode:
                _Update();
                return svSucceeded;
            case enMode::AddNewMode:
                if (clsUser::IsUserExist(_UserName))
                    return svFaildUserExists;
                else {
                    _AddNew();
                    _Mode = enMode::UpdateMode;
                    return svSucceeded;
                }
        }
        return svFaildEmptyObject;
    }

    static bool IsUserExist(string UserName) {
        clsUser User = clsUser::Find(UserName);
        return !User.IsEmpty();
    }

    bool Delete() {
        vector<clsUser> _vUsers = _LoadUsersDataFromFile();
        for (clsUser& U : _vUsers) {
            if (U.UserName == _UserName) {
                U._MarkedForDelete = true;
                break;
            }
        }
        _SaveUsersDataToFile(_vUsers);
        *this = _GetEmptyUserObject();
        return true;
    }

    static clsUser GetAddNewUserObject(string UserName) {
        return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
    }

    static vector<clsUser> GetUsersList() {
        return _LoadUsersDataFromFile();
    }

    bool CheckAccessPermission(enPermissions Permission) {
        if (this->Permissions == enPermissions::eAll)
            return true;
        return (Permission & this->Permissions) == Permission;
    }

    void RegisterLogIn() {
        string stDataLine = _PrepareLogInRecord();
        fstream MyFile("LoginRegister.txt", ios::out | ios::app);
        if (MyFile.is_open()) {
            MyFile << stDataLine << endl;
            MyFile.close();
        }
    }

    static vector<stLoginRegisterRecord> GetLoginRegisterList() {
        vector<stLoginRegisterRecord> vLoginRegisterRecord;
        fstream MyFile("LoginRegister.txt", ios::in);
        if (MyFile.is_open()) {
            string Line;
            while (getline(MyFile, Line)) {
                vLoginRegisterRecord.push_back(_ConvertLoginRegisterLineToRecord(Line));
            }
            MyFile.close();
        }
        return vLoginRegisterRecord;
    }
};