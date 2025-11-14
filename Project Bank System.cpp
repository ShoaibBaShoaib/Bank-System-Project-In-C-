#include<iostream>
#include<iomanip>
#include"D:/MyLibrary/clsString.h"
#include<D:/MyLibrary/clsInputValidate.h>
#include "D:/MyLibrary/clsUtil.h"
#include"clsBankClient.h"
#include "clsMainScreen.h"
#include "clsLoginScreen.h"
#include "Global.h"
using namespace std;


int main() {

	while (true) {

		if (!clsLoginScreen::ShowLoginScreen())
			break;

	}


	return 0;
}