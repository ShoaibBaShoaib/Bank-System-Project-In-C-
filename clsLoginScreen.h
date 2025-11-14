
#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "clsMainScreen.h"
#include "Global.h"

class clsLoginScreen : protected clsScreen
{
private:

    static bool _Login()
    {
        bool LoginFailed = false;
        string Username, Password;
        short FailedLoginCount = 0;

        do
        {
            if (LoginFailed)
            {
                FailedLoginCount++;
                cout << "\nInvalid Username/Password!\n";
                cout << "You have " << 3-FailedLoginCount << " Trial(s) to login.\n\n";
            }

            if (FailedLoginCount == 3) {
                cout << "\nYou are locked after 3 Trials login.\n";
                return false;
            }

            cout << "Enter Username? ";
            getline(cin,Username);

            cout << "Enter Password? ";
            getline(cin, Password);

            CurrentUser = clsUser::Find(Username, Password);
            LoginFailed = CurrentUser.IsEmpty();

        } while (LoginFailed);

        
        CurrentUser.RegisterLogIn();
        clsMainScreen::ShowMainMenu();
        return true;
    }

public:

    static bool ShowLoginScreen()
    {
        system("cls");
        _DrawScreenHeader("\t  Login Screen");
        return _Login();
    }
};
