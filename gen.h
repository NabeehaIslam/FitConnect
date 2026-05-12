#pragma once
#pragma once
#include <iostream>
#include <fstream>
#include<string>
#include<conio.h>
#include <cctype> 
#include<iomanip>
using namespace std;
//structure to write customer data
struct User1 {
    char name[11];
    char password[9];
    char email[11];
    char speciality;
    User1() :name{}, password{}, email{},speciality('\0') {}
};

//structutre to write admin data
struct User2 {
    char name[11];
    char password[9];
    char email[11];

    User2() :name{}, password{}, email{} {}
};









//abstract class of users
class userinfo {
protected:
    char username[11];
    char password[9];
    char email[11];
public:
    userinfo() :username{}, password{}, email{} {}

    virtual void login() = 0;
    virtual void signup() = 0;
    virtual void viewprofile() = 0;
   


    //email validation
    string  validemail(string& s3);


    // name validation//
    string validname(string& s1);




    //password validation
    string validpassowrd(string& s2);



   





};




// email validation
string userinfo::validemail(string & s3) {
    int count = 0;
    bool flag = false;
    int i = 0;
    for (i = 0; i < s3.length() && s3.length() == 10; i++) {
        if (s3[i] != ' ') {
            ++count;
        }
    }

    if (count == s3.length()) {
        flag = true;
        return s3;
    }

    else {
        count = 0;
        cin.ignore();
        while (flag == false) {
            cout << "in valid email!!" << endl;
            cout << "re-enter user email";
            getline(cin, s3);
            for (i = 0; i < s3.length() && s3.length() == 10; i++) {
                if (s3[i] != ' ') {
                    ++count;
                }
            }

            if (count == s3.length()) {
                flag = true;
                cout << "Valid name!" << endl;
                return s3;
                break;
            }

            else
                count = 0;
        }
    }
}







// name validation//
string userinfo:: validname(string& s1) {

    int count = 0;
    bool flag = false;
    int i = 0;


    //name validation
    for (i = 0; i < s1.length() && s1.length() == 10; i++) {
        if (s1[i] != ' ') {
            ++count;
        }
    }

    if (count == s1.length()) {
        flag = true;
        return s1;
    }

    else {
        count = 0;
        cin.ignore();
        while (flag == false) {
            cout << "in valid user name!!" << endl;
            cout << "re-enter user name=";
            getline(cin, s1);


            for (i = 0; i < s1.length() && s1.length() == 10; i++) {
                if (s1[i] != ' ') {
                    ++count;
                }
            }

            if (count == s1.length()) {
                flag = true;
                cout << "Valid name!" << endl;
                return s1;
                break;
            }

            else
                count = 0;
        }
    }
}










//password validation
string userinfo::validpassowrd(string& s2) {
    char c;


    if (s2[7] == 'a' || s2[7] == 'A' || s2[7] == 'c' || s2[7] == 'C' || s2[7] == 'm' || s2[7] == 'M') {
        cout << "\n\033[34mPassword entered successfully!\033[0m" << endl;
        return s2;
    }

    else {
        cout << "\nLast digit of the password should be a valid alphabet." << endl;
        do {
            s2.clear(); // Reset s2 before reading a new password
            cout << "Re-enter password (size==8 and last digit = alphabet): ";
            for (int i = 0; i < 8; ++i) {
                c = _getch();
                s2 += c;
                cout << '*'; // Print '*' instead of the actual character
            }
        } while (!(s2[7] == 'a' || s2[7] == 'A' || s2[7] == 'c' || s2[7] == 'C' || s2[7] == 'm' || s2[7] == 'M'));
        cout << "\nPassword re-entered successfully!" << endl;
        cout << "\033[34mYou have entered the password in the correct format.\033[0m" << endl;
        return s2;
    }


}







