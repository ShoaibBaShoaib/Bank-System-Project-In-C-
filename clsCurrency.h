#pragma once
#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include "D:/MyLibrary/clsString.h"
using namespace std;

class clsCurrency
{

private:

	enum enMode {EmptyMode=0, UpdateMode};

	enMode _Mode;
	string _CurrencyName;
	string _Country;
	string _CurrencyCode;
	float _Rate;

	static clsCurrency _ConvertLineCurrencyToRecordInFile(string Line, string Separator = "#//#") {

		vector<string> vCurrencyInfo = clsString::Split(Line, Separator);
		clsCurrency CurrencyInfo(enMode::UpdateMode, vCurrencyInfo[0], vCurrencyInfo[1], vCurrencyInfo[2], stod(vCurrencyInfo[3]));

		return CurrencyInfo;

		
	}

	static string _ConvertCurrencyRecordToLine(clsCurrency Currency, string Separator = "#//#") {

		string CurrencyLine = "";

		CurrencyLine += Currency.GetCountry() + Separator;
		CurrencyLine += Currency.GetCurrencyCode() + Separator;
		CurrencyLine += Currency.GetCurrencyName() + Separator;
		CurrencyLine += to_string(Currency.GetRate());

		return CurrencyLine;
	}

	static vector<clsCurrency> _LoadCurrenciesInfoFromFile(string FileName = "Currencies", string Separator = "#//#") {

		vector<clsCurrency> vCurrenciesInfo;
		

		fstream MyFile;
		string Line = "";
		MyFile.open(FileName + ".txt", ios::in);

		if (MyFile.is_open()) {
			while (getline(MyFile, Line)) {

				clsCurrency CurrencyInfo = _ConvertLineCurrencyToRecordInFile(Line, Separator);

				vCurrenciesInfo.push_back(CurrencyInfo);
			}

			MyFile.close();
		}

		return vCurrenciesInfo;


	}

	static void _SaveCurrenciesInfoInFile(vector<clsCurrency> vCurrencies, string FileName = "Currencies", string Separator = "#//#") {

		fstream MyFile;
		MyFile.open(FileName + ".txt", ios::out);

		if (MyFile.is_open()) {

			string Line = "";


			for (clsCurrency& Currency : vCurrencies) {

				Line = _ConvertCurrencyRecordToLine(Currency);
				MyFile << Line << "\n";

			}

			MyFile.close();
		}


	}

	static clsCurrency _GetEmptyCurrency() {

		return clsCurrency(enMode::EmptyMode, "", "", "", 0);

	}

	void _Update() {

		vector <clsCurrency> vCurrencies = _LoadCurrenciesInfoFromFile();

		for (clsCurrency& Currency : vCurrencies) {

			if (Currency.GetCurrencyCode() == this->GetCurrencyCode()) {

				Currency = *this;
				break;

			}

		}

		_SaveCurrenciesInfoInFile(vCurrencies);

	}


public:

	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate) {

		_Mode = Mode;
		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;

	}


	enMode GetMode() {

		return _Mode;
	}

	string GetCurrencyName() {

		return _CurrencyName;
	}

	string GetCountry() {

		return _Country;
	}

	string GetCurrencyCode() {

		return _CurrencyCode;
	}

	float GetRate() {

		return _Rate;
	}

	void SetRate(float NewRate) {

		_Rate = NewRate;
		_Update();
	}



	bool IsEmpty()
	{
		return (this->GetMode() == enMode::EmptyMode);
	}




	static clsCurrency FindByName(string CountryName) {

		string FileName = "Currencies";

		vector<clsCurrency> vCurrencies = _LoadCurrenciesInfoFromFile(FileName);

		for (clsCurrency& Currency : vCurrencies) {

			if (clsString::UpperAllString(Currency.GetCountry()) == clsString::UpperAllString(CountryName)) {

				return Currency;
			}

		}

		return _GetEmptyCurrency();

	}

	static clsCurrency FindByCode(string CurrencyCode) {

		string FileName = "Currencies";

		vector<clsCurrency> vCurrencies = _LoadCurrenciesInfoFromFile(FileName);

		for (clsCurrency& Currency : vCurrencies) {

			if (clsString::UpperAllString(Currency.GetCurrencyCode()) == clsString::UpperAllString(CurrencyCode)) {

				return Currency;
			}

		}

		return _GetEmptyCurrency();

	}

	static bool IsCurrencyExist(string CurrencyCode) {

		clsCurrency Currency = FindByCode(CurrencyCode);
		return !(Currency.GetMode() == enMode::EmptyMode);

	}

	static vector <clsCurrency> GetListCurrencies() {

		return _LoadCurrenciesInfoFromFile();

	}

	float ConvertToUSD(float Amount) {

		return float(Amount / this->GetRate());
	}

	float ConvertToAnotherCurrency(float Amount, clsCurrency TargetCurrency) {

		float MountInUSD = ConvertToUSD(Amount);

		return float (TargetCurrency.GetRate() * MountInUSD);
	}





};

