#pragma once

#include<iostream>
#include"D:/MyLibrary/clsString.h"
#include "clsUser.h"
#include"Global.h"
#include"D:/MyLibrary/clsDate.h"



class clsScreen
{
protected:
	static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << "\t\t\t\t\t______________________________________";
        cout << "\n\n\t\t\t\t\t  " << Title;
        if (SubTitle != "")
        {
            cout << "\n\t\t\t\t\t  " << SubTitle;
        }
        cout << "\n\t\t\t\t\t______________________________________\n\n";
        cout << "\t\t\t\t\tUser: " << CurrentUser.UserName;
        cout << "\n\t\t\t\t\t";
        cout<< clsDate::DateToString(clsDate::GetSystemDate());
        cout << "\n";


    }

    static bool CheckAccessRights(clsUser::enPermissions Permissions) {

        if (CurrentUser.CheckAccessPermission(Permissions))
            return true;

        else {

            cout << "\t\t\t\t\t" << "_______________________________________";
            cout << "\n\n\t\t\t\t\t" << "  Access Denied! Contact your Admin";
            cout << "\n\t\t\t\t\t" << "_______________________________________\n";

            return false;
        }



    }





};

