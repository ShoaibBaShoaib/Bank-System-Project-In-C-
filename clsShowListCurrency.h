#pragma once
#include<iostream>
#include<string>
#include "D:/MyLibrary/clsString.h"
#include "clsScreen.h"
#include"clsCurrency.h"




class clsShowListCurrencies : protected  clsScreen
{
private:

	static void _PrintCurrencyInfoLine(clsCurrency Currency) {

		cout << setw(8) << left << "";
		cout << "| " << setw(35) << left << Currency.GetCountry();
		cout << "| " << setw(10) << left << Currency.GetCurrencyCode();
		cout << "| " << setw(40) << left << Currency.GetCurrencyName();
		cout << "| " << setw(12) << left << Currency.GetRate();

	}



public:

	static void ShowListCurrencies() {

		vector <clsCurrency> vCurrencies = clsCurrency::GetListCurrencies();

		string Title = "  Currencies List Screen";
		string SubTitle = "   (" + to_string(vCurrencies.size()) + ") Currency";
		_DrawScreenHeader(Title,SubTitle);
		cout << "\n\n";
		cout << setw(8) << left << "";
		clsString::PrintChar('_', 103);
		cout << "\n\n";

		cout << setw(8) << left << "";
		cout << "| " << setw(35) << left << "Country";
		cout << "| " << setw(10) << left << "Code";
		cout << "| " << setw(40) << left << "Name";
		cout << "| " << setw(12) << left << "Rate/(1$)";
		cout << "\n";

		cout << setw(8) << left << ""; clsString::PrintChar('_', 103);
		cout << "\n\n";

		if (vCurrencies.size() == 0)
			cout << "No Currencies Found!\n";

		for (clsCurrency& Currency : vCurrencies) {

			_PrintCurrencyInfoLine(Currency);
			cout << "\n";

		}

		cout << setw(8) << left << "";
		clsString::PrintChar('_', 103);
		cout << "\n";



	}


};

