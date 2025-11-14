#pragma once
#include<iostream>
#include "clsScreen.h"
#include "D:/MyLibrary/clsString.h"
#include "clsCurrency.h"
#include "D:/MyLibrary/clsInputValidate.h"

class clsShowFindCurrencyScreen : protected clsScreen
{
private:
	enum _enFindCurrencyBy {Code=1,CountryName};


	static void _PrintCurrencyCard(clsCurrency Currency) {

		cout << "Currency Card:\n";
		clsString::PrintChar('_', 45);
		cout << "\n\n";
		cout << setw(15) << left << " Country" << ": " << Currency.GetCurrencyName()<<"\n";
		cout << setw(15) << left << " Code" << ": " << Currency.GetCurrencyCode() << "\n";
		cout << setw(15) << left << " Name" << ": " << Currency.GetCurrencyName() << "\n";
		cout << setw(15) << left << " Rate(1$) = " << ": " << Currency.GetRate() << "\n";

		clsString::PrintChar('_', 45);
		cout << "\n";
	}

	static void _ShowResult(clsCurrency Currency) {

			 if (Currency.IsEmpty()) {
				 cout << "Currency is not Found :-(\n";
			 }
			 else {

				 cout << "Currency is Found :-)\n";
				 cout << "\n";
				 _PrintCurrencyCard(Currency);
				 cout << "\n";

			 }

	}

	static void _PerformFindCurrencyOption(_enFindCurrencyBy Choice) {

		switch (Choice)
		{
		case _enFindCurrencyBy::Code:
		{
			cout << "Please enter Currency Code: ";
			string CurrencyCode = clsInputValidate::ReadString();
			cout << "\n";

			 clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
			 _ShowResult(Currency);
			 break;
		}

		case _enFindCurrencyBy::CountryName:
		{
			cout << "Please enter Country Name: ";
			string CountryName = clsInputValidate::ReadString();
			cout << "\n";

			 clsCurrency Currency = clsCurrency::FindByName(CountryName);
			 _ShowResult(Currency);
			 break;
		}


		}





	}

public:

	static void ShowFindCurrency() {


		string Title = "\t    Find Currency Screen";
		cout << "\n\n";
		_DrawScreenHeader(Title);

		cout << "Find currency by : [1] Code [2] Country Name : ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 2);
		cout << "\n";
		_PerformFindCurrencyOption(_enFindCurrencyBy(Choice));



	}



};

