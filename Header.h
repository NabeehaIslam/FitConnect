#pragma once
#include"socials.h"
#include"booktrainer.h"
#include"booktrainer.h"
#include<iostream>
using namespace std;



class trainer :public userinfo {
protected:
    char speciality;
  

public:

    trainer() :speciality(' ') {}//constructor


   



    //input for intital
    void inputcredentials(string& s1, string& s2, string& s3, char c, User1& u, fstream& ff, bool flag);





    //login logic
    void login();


    //initialization
    void initialize(User1& u);
    




//sign up logic
    void signup();




    //update speciality

    void updatespeciality();



    //display profile
    void viewprofile();




    //display menu
    void menu();

};









//input for intital
void trainer::inputcredentials(string& s1, string& s2, string& s3, char c, User1& u, fstream& ff, bool flag) {
    cout << "...................................... input credentials ..........................................\033[0m\n";
    cout << "\033[35mEnter username : ";
    cin.ignore();
    getline(cin, s1);
    s1 = validname(s1);

    for (int i = 0; i < 10; i++) {
        u.name[i] = s1[i];

    }
    u.name[10] = '\0';
    //password validation+input
    cout << "..........................................................................................................\n";
    cout << "\033[35mEnter password (size == 8 and last digit is an alphabet):\033[0m ";
    // Read password character by character
    for (int i = 0; i < 8; ++i) {
        c = _getch();
        s2 += c;
        cout << '*'; // Print '*' instead of the actual character
    }
    s2 = validpassowrd(s2);

    u.password[8] = '\0';
    cout << "..........................................................................................................\n";
    cout << "\033[35menter email\033[0m";
    cin.ignore();
    getline(cin, s3);
    s3 = validemail(s3);
    for (int i = 0; i < 10; i++) {
        u.email[i] = s3[i];

    }
    u.email[10] = '\0';
    cout << "..........................................................................................................\n";
}











//login logic
void trainer:: login() {
    string s1;
    string s2;
    string s3;
    char c = ' ';
    User1 u;
    int c1 = 0;
    fstream ff;
    bool flag = false;
    inputcredentials(s1, s2, s3, c, u, ff, flag);
    cout << "\033[35m<<<<<<<<<<<<<<<<<<<<<<<<<<<<   log in  >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>.\033[0m\n";

    ff.open("trainerdata.bin", ios::binary | ios::in);
    if (!ff.is_open()) {
        cerr << "Error opening the file for reading: " << "trainerdata.bin" << endl;
        flag = false;
    }


    // Read each record from the binary file trianer data
    while (ff.read(reinterpret_cast<char*>(&u), sizeof(User))) {
        // Compare username and password in file directly with the entered data
        if (strncmp(u.name, s1.c_str(), 10) == 0 && strncmp(u.password, s2.c_str(), 8) == 0 && strncmp(u.email, s3.c_str(), 10) == 0) {
            cout << "\033[35m<<<<<<<<<<<<<<<<<<<<<<<   User exists! successfull login  >>>>>>>>>>>>>>>>>>>>>>>>>>>>\033[0m" << endl;

            flag = true;
            break;
        }
    }
    ff.close();

    if (flag == true) {
        initialize(u);
    }
    if (flag == false) {
        while (flag == false) {
            cout << "\033[35m<<<<<<<<<<<<<<<<<<<<<<<   not found create an account first   >>>>>>>>>>>>>>>>>>>>>>>>>\033[0m\n";
            signup();
            flag = true;
        }
    }

    else
    menu();




}










//initialization
void trainer::initialize(User1& u) {
    for (int i = 0; i < 11; i++) {
        username[i] = u.name[i];
    }
    for (int i = 0; i < 9; i++) {
        password[i] = u.password[i];
    }
    for (int i = 0; i < 11; i++) {
        email[i] = u.email[i];
    }
    speciality = u.speciality;
}







//sign up logic
void trainer::signup() {
    string s1;
    string s2;
    string s3;
    char c = '\0';
    User1 u;
    int c1 = 0;
    bool flag = false;
    bool uniqueUsername = false;
    fstream ff;
    uniqueUsername = false;

    uniqueUsername = false;
    while (!uniqueUsername) {
        cout << "................................................................................\n";
        cout << "\033[33m Enter username:\033[0m ";
        getline(cin, s1);
        s1 = validname(s1);
        ifstream file("trainerdata.bin", ios::binary | ios::in);
        if (!file.is_open()) {
            cerr << "Error opening the file for reading." << endl;

        }
        uniqueUsername = true;
        while (file.read(reinterpret_cast<char*>(&u), sizeof(User))) {
            string userData(u.name);
            string username = userData.substr(0, 10);
            if (username == s1) {
                cout << "\033[31m Username already exists. Please choose another username.\033[0m" << endl;
                uniqueUsername = false;
                break;
            }
        }
        file.close();
    }
    for (int i = 0; i < 10; i++) {
        u.name[i] = s1[i];

    }
    cout << "................................................................................\n";
    u.name[10] = '\0';
    cout << "................................................................................\n";
    cout << "\033[36mEnter password (size == 8 and last digit is an alphabet): \033[0m";
    // Read password character by character
    for (int i = 0; i < 8; ++i) {
        c = _getch();
        s2 += c;
        cout << '*'; // Print '*' instead of the actual character
    }
    s2 = validpassowrd(s2);
    for (int i = 0; i < 8; i++) {
        u.password[i] = s2[i];
    }
    u.password[8] = '\0';
    cout << "................................................................................\n";
    cout << "enter email=";
    getline(cin, s3);
    s3 = validemail(s3);
    for (int i = 0; i < 10; i++) {
        u.email[i] = s3[i];

    }
    u.email[10] = '\0';
    cout << "................................................................................\n";

    cout << "\033[36menter F if your speciality is in flexibility exercises and C if your speciality is in cardio\033[0m\n";
    cin >> c;
    while (!(c == 'F' || c == 'C')) {
        cout << "re enter choice=";
        cin >> c;
    }
    cout << "................................................................................\n";
    u.speciality = c;
    initialize(u);



    ff.open("trainerdata.bin", ios::out | ios::app | std::ios::binary);
    if (!ff.is_open()) {
        cerr << "Error opening the file for writing.  trainerdata.txt" << endl;

    }

    //  Write the structure to the file
    ff.write(reinterpret_cast<const char*>(&u), sizeof(User));

    // Check if the write operation was successful
    if (!ff.good()) {
        cerr << "Error occurred while writing to file   trainerdata.txt" << endl;

    }

    // Close the file
    ff.close();

    cout << "User data has been written to file successfully   trainerdata.txt" << endl;



    local l;
    for (int i = 0; i < 10; i++) {
        l.name[i] = u.name[i];
    }
    l.name[10] = '\0';
    l.speciality = u.speciality;

    cout << endl;

    ff.open("trainername.bin", ios::out | ios::app | std::ios::binary);
    if (!ff.is_open()) {
        cerr << "Error opening the file for writing.  trainername.txt" << endl;

    }

    //  Write the structure to the file
    ff.write(reinterpret_cast<const char*>(&l), sizeof(local));

    // Check if the write operation was successful
    if (!ff.good()) {
        cerr << "Error occurred while writing to file   trainerdata.txt" << endl;

    }

    // Close the file
    ff.close();

    cout << "User data has been written to file successfully   trainername.txt" << endl;



    ff.close();

    //display menu

    menu();

}










//update speciality

void trainer::updatespeciality() {
    if (this->speciality == 'F') {

        speciality = 'C';
    }
    else
        speciality = 'F';

    cout << "\033[36m...........changed speciality successfully ..........\n";
}







//display profile
void trainer::viewprofile() {
    cout << "______________________________________\n";
    cout << "\033[36muser name = " << username << endl;
    cout << "\033[36memail = " << email << endl;
    cout << "\033[36mspeciality = " << speciality << endl;
    cout << "\033[36mstatus= ACTIVE \n";
    cout << "______________________________________\n";
}








//display menu
void trainer::menu() {
    cout << "\033[32m<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<(((((((  TRAINER DASHBOARD ))))))>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
    socialinteraction socials;
    int temp = 0;
    cout << "..........................................................................................................\n";
    cout << "\033[32mselect 1 to view comments \n 2 to change speciality\n 3 to view profile \n 4 to recover passowrd \n 5 to exit";
    cin >> temp;
    cin.get();
    system("cls");
    while (temp != 5) {
        switch (temp) {
        case 1:
            cout << endl;
            cout << "\033[32m:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
            socials.viewposts();
            cout << "\033[32m:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
            cout << endl;
            break;
        case 2:
            cout << endl;
            cout << "\033[32m:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
            updatespeciality();
            cout << "\033[32m:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
            cout << endl;
            break;
        case 3:
            cout << "\033[32m:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
            viewprofile();
            cout << "\033[32m:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
            break;
        case 4:
            cout << "\033[32m:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
            cout << "you password has been recovered !\n your password is =" << this->password << endl;
            cout << "\033[32m:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
            break;
        default:
            break;
        }
        cout << "select 1 to view comments \n 2 to change speciality\n 3 to view profile \n 4 to recover passowrd \n 5 to exit";
        cin >> temp;
        cin.get();
        system("cls");
        cout << "..........................................................................................................\n";
    }
    if (temp == 5)
        cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<   EXIT   >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
}
