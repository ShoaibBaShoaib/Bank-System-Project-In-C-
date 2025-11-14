#pragma once

#include<iostream>
#include"D:/MyLibrary/clsInputValidate.h"
#include "clsScreen.h"
#include "clsClientListScreen.h"
#include "clsAddClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "clsLoginRegistersScreen.h"
#include "clsCurrencyExchangeMainScreen.h"




class clsMainScreen : protected clsScreen
{
private:

	enum enMainMenueOptions {
        eListClients = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eShowTransactionsMenue = 6,
        eManageUsers = 7, eLoginRegisters=8 , eCurrencyExchane=9 ,eLogout = 10
    };

	static const short Tabs = 5;

	static void _PrintMenu() {

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\t\tMain Menu\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List.\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client.\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client.\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info.\n";
        cout << setw(37) << left << "" << "\t[5] Find Client.\n";
        cout << setw(37) << left << "" << "\t[6] Transactions.\n";
        cout << setw(37) << left << "" << "\t[7] Manage Users.\n";
        cout << setw(37) << left << "" << "\t[8] Login Register\n";
        cout << setw(37) << left << "" << "\t[9] Currency Exchange\n";
        cout << setw(37) << left << "" << "\t[10] Logout.\n";
        cout << setw(37) << left << "" << "===========================================\n";



	}

	static short _ReadMainMenuOption() {
		short Option = 1;
		clsString::PrintTabs(Tabs - 1);
		cout << "Choose what do you want to do ? [1 to 10] : ";
		Option = clsInputValidate::ReadShortNumberBetween(1, 10, "Enter from 1 to 10");
		return Option;

	}

    static void _GoBackToMainMenu() {

        cout<<"\n";
        cout <<"Press any key to go back to Main Menu...\n";
        system("pause>0");
        ShowMainMenu();

    }


    static void _ShowAllClientsScreen()
    {
        clsClientListScreen::ShowClientsList();
    }

    static void _ShowAddNewClientsScreen()
    {
        clsAddNewClientScreen::ShowAddNewClientScreen();
    }

    static void _ShowDeleteClientScreen()
    {
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }

    static void _ShowUpdateClientScreen()
    {
       clsUpdateClientScreen::ShowUpdateClientScreen();
    }

    static void _ShowFindClientScreen()
    {
        clsFindClientScreen::ShowFindClientScreen();
    }

    static void _ShowTransactionsMenu()
    {
        clsTransactionsScreen::ShowTransactionsMenu();
    }

    static void _ShowManageUsersMenu()
    {
        clsManageUsersScreen::ShowManageUsersMenu();
    }

    static void _ShowLoginRegistersScreen() {

        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }

    static void _ShowCurrencyExchangeMainScreen() {

        clsCurrencyExchangeMainScreen::ShowCurrencyExchangeMainScreen();
    }

    static void _Logout() {

        CurrentUser = clsUser::Find("", "");

    }

    static void _PerformMainMenuOption(enMainMenueOptions MainMenuOption)
    {
        switch (MainMenuOption)
        {
        case enMainMenueOptions::eListClients:
            system("cls");
            _ShowAllClientsScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenueOptions::eAddNewClient:
            system("cls");
            _ShowAddNewClientsScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenueOptions::eDeleteClient:
            system("cls");
            _ShowDeleteClientScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenueOptions::eUpdateClient:
            system("cls");
            _ShowUpdateClientScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenueOptions::eFindClient:
            system("cls");
            _ShowFindClientScreen();
            _GoBackToMainMenu();
            break;

        case enMainMenueOptions::eShowTransactionsMenue:
            system("cls");
            _ShowTransactionsMenu();
            ShowMainMenu();
            break;

        case enMainMenueOptions::eManageUsers:
            system("cls");
            _ShowManageUsersMenu();
            ShowMainMenu();
            break;

        case enMainMenueOptions::eCurrencyExchane:
            system("cls");
            _ShowCurrencyExchangeMainScreen();
            ShowMainMenu();
            break;


        case enMainMenueOptions::eLoginRegisters:
            system("cls");
            _ShowLoginRegistersScreen();
            _GoBackToMainMenu();
            break;



        case enMainMenueOptions::eLogout:
            system("cls");
            _Logout();
            break;
        }
    }

public:

    static void ShowMainMenu() {

        system("cls");
        _DrawScreenHeader("\t\tMain Screen");
        _PrintMenu();
        cout << "\n";
        _PerformMainMenuOption((enMainMenueOptions)_ReadMainMenuOption());

    }



};

