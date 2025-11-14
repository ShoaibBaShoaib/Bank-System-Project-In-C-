#pragma once
#include<iostream>
#include "clsCurrency.h"
#include "clsScreen.h"
#include "D:/MyLibrary/clsInputValidate.h"
#include "clsCurrency.h"
#include "clsShowFindCurrencyScreen.h"


class clsCurrencyUpdateScreen : protected clsScreen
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

	static void _UpdateOperation(clsCurrency Currency) {

		cout << "Are you sure you want to update rate of this currency [Y] [N] : ";
		char Answer = 'y';
		cin >> Answer;
		cout << "\n";

		if (toupper(Answer) == 'Y') {

			cout << "Update Currency Rate\n";
			cout << "_______________________\n\n";
			double NewRate = clsInputValidate::ReadDblNumber("Enter New Rate: ");
			cout << "\n\n";

			Currency.SetRate(NewRate);

			cout << "Currency Rate updated successfully :-)\n\n";

			_PrintCurrencyCard(Currency);

		}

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
				 _UpdateOperation(Currency);
				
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

	static void ShowCurrencyUpdateScreen() {

		string Title = "    Update Currency Screen";
		_DrawScreenHeader(Title);
		cout << "\n\n";

		cout << "Find currency to update by : [1] Code [2] Currency Name : ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 2);
		cout << "\n";
		_PerformFindCurrencyOption(_enFindCurrencyBy(Choice));



	}





};

