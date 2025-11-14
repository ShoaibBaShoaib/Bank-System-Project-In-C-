#pragma once
#include<iostream>
#include "clsScreen.h"
#include "D:/MyLibrary/clsInputValidate.h"
#include "clsShowListCurrency.h"
#include "clsShowFindCurrencyScreen.h"
#include "clsCurrencyUpdateScreen.h"
#include "clsCurrencyCalculatorScreen.h"


class clsCurrencyExchangeMainScreen : protected clsScreen
{
private:

	enum enChooseMainMenu {ShowListCurrency=1,FindCurrency,UpdateRate,CurrencyCalculator,MainMenu};

	static void _ShowListCurrency() {

		clsShowListCurrencies::ShowListCurrencies();
	}

	static void _FindCurrency() {

		clsShowFindCurrencyScreen::ShowFindCurrency();
	}

	static void _UpdateRate() {

		clsCurrencyUpdateScreen::ShowCurrencyUpdateScreen();

	}

	static void _ShowCurrencyCalculator() {

		clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();

	}


	static void _GoBackToMainMenu() {

		cout << "\n\nPress any key to go to Main Menu";
		system("pause>0");
		ShowCurrencyExchangeMainScreen();
	}

	static void _PerformChoice(enChooseMainMenu Choice) {

		switch (Choice)
		{
		case enChooseMainMenu::ShowListCurrency:
		{
			system("cls");
			_ShowListCurrency();
			_GoBackToMainMenu();
			break;
		}

		case enChooseMainMenu::FindCurrency:
		{
			system("cls");
			_FindCurrency();
			_GoBackToMainMenu();
			break;
		}

		case enChooseMainMenu::UpdateRate:
		{
			system("cls");
			_UpdateRate();
			_GoBackToMainMenu();
		}

		case enChooseMainMenu::CurrencyCalculator:
		{
			system("cls");
			_ShowCurrencyCalculator();
			_GoBackToMainMenu();
			break;
		}

		case enChooseMainMenu::MainMenu:
		{

			break;
		}



		}




	}





public:

	static void ShowCurrencyExchangeMainScreen() {

		system("cls");
		_DrawScreenHeader(" Currency Exchange Main Screen");
		cout << "\n";
		cout << setw(37) << left << ""; 
		clsString::PrintChar('=', 45);
		cout << "\n";

		cout << setw(50) << left << "" << "Currency Exchange Menu\n";

		cout << setw(37) << left << "";
		clsString::PrintChar('=', 45);
		cout << "\n";

		cout << setw(40) << left << "" << "[1] List Currencies.\n";
		cout << setw(40) << left << "" << "[2] Find Currency.\n";
		cout << setw(40) << left << "" << "[3] Update Rate.\n";
		cout << setw(40) << left << "" << "[4] Currency Calculator.\n";
		cout << setw(40) << left << "" << "[5] Main Menu.\n";

		cout << setw(37) << left << "";
		clsString::PrintChar('=', 45);
		cout << "\n";

		cout << setw(37) << left << "";
		cout << "Choose what you want to do? [1 to 5] : ";
		_PerformChoice(enChooseMainMenu(clsInputValidate::ReadShortNumberBetween(1, 5)));


	}




};

