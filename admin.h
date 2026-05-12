#pragma once
#include"gen.h"
#include<iostream>
using namespace std;



//admin class inherited by virtual class userinfo
class admin :public userinfo {
protected:
    int customernumber;
    int usage;
    int taineenumber;
    int adminnumber;
    fstream ff;


public:
    admin(int total=0, int c=0, int t=0 , int a=0 ):usage(total),customernumber(c), taineenumber(t),adminnumber(a){  }                  //default constructor

    
    //intialize admin class by input data
    void initialize(User2& u);

    

    //input data from user and validation
    void inputcredentials(string& s1, string& s2, string& s3, char c, User2& u, fstream& ff, bool flag);


    //login logic
    void login();



    //signup logic
    void signup();



    //tells about total number of visitors / users
    void viewtotalvisitors();




    //tells about registered accountsd
    void registereduserscount();



    //shows profile
    void viewprofile();




    //menu display
    void menu();

};






//intialize admin class by input data
void admin::initialize(User2& u) {
    for (int i = 0; i < 11; i++) {
        username[i] = u.name[i];
    }
    for (int i = 0; i < 9; i++) {
        password[i] = u.password[i];
    }
    for (int i = 0; i < 11; i++) {
        email[i] = u.email[i];
    }
}







//input data from user and validation
void admin::inputcredentials(string& s1, string& s2, string& s3, char c, User2& u, fstream& ff, bool flag) {
    cout << "...................................... input credentials  ............................................\n";
    cout << "\033[34m Enter username : \033[0m";
    cin.ignore();
    getline(cin, s1);
    s1 = validname(s1);

    for (int i = 0; i < 10; i++) {
        u.name[i] = s1[i];

    }
    u.name[10] = '\0';

    cout << "....................................................................................................................\n";
    //password validation+input
    cout << "\033[34m Enter password (size == 8 and last digit is an alphabet):\033[0m ";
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


    //enter email
    cout << "....................................................................................................................\n";
    cout << "\033[34m enter email= \033[0m";
    cin.ignore();
    getline(cin, s3);
    s3 = validemail(s3);
    for (int i = 0; i < 10; i++) {
        u.email[i] = s3[i];

    }
    u.email[10] = '\0';

}









//login logic
void admin::login() {
    string s1;
    string s2;
    string s3;
    char c = ' ';
    User2 u;
    int c1 = 0;
    bool flag = false;
    //input from user
    inputcredentials(s1, s2, s3, c, u, ff, flag);


    //opening file for authentication
    ff.open("admindata.bin", ios::binary | ios::in);
    if (!ff.is_open()) {                                                                                                                //prompts if file not get opened
        cerr << "Error opening the file for reading: " << "admindata.bin" << endl;
        flag = false;
    }


    // Read each and every record from the binary file 
    while (ff.read(reinterpret_cast<char*>(&u), sizeof(User2))) {
        // Compare username and password in file directly with the entered data till end of file
        if (strncmp(u.name, s1.c_str(), 10) == 0 && strncmp(u.password, s2.c_str(), 8) == 0 && strncmp(u.email, s3.c_str(), 10) == 0) {
            cout << "\033[32m <<<<<<<<<<<<<<<<<<<<<<< User  exists!  successfull login >>>>>>>>>>>>>>>>>>>>>>>>>>>>> \033[0m" << endl;
            initialize(u);                                                                                                              //breaks if found
            flag = true;
            break;
        }
    }

    ff.close();


    //enable to sign up first
    if (flag == false) {
        while (flag == false) {
            cout << "\033[31m **********************************   account not found create an account first  *************************************\033[0m\n";
            signup();
            flag = true;
        }
    }

    else
        menu();                                            // shows menu
}











//signup logic
void admin::signup() {
    string s1;
    string s2;
    string s3;
    char c;
    User2 u;
    int c1 = 0;
    bool flag = false;
    bool uniqueUsername = false;



    while (!uniqueUsername) {
        cout << "..........................................................................................................\n";
        cout << "\t\033[34m Enter username: \033[0m";
        cin.ignore();
        getline(cin, s1);
        s1 = validname(s1);
        ifstream file("admindata.bin", ios::binary | ios::in);
        if (!file.is_open()) {
            cerr << "Error opening the file for reading." << endl;

        }
        uniqueUsername = true;
        while (file.read(reinterpret_cast<char*>(&u), sizeof(User2))) {
            string userData(u.name);
            string username = userData.substr(0, 10);
            if (username == s1) {                                                                                //ensures name is unique
                cout << " ...........................Username already exists. Please choose another username.............................." << endl;
                uniqueUsername = false;
                break;
            }
        }
        file.close();
    }

    //initialize structure

    for (int i = 0; i < 10; i++) {
        u.name[i] = s1[i];

    }
    u.name[10] = '\0';


    //password input
    cout << "..........................................................................................................\n";
    cout << "\t\033[34m Enter password (size == 8 and last digit is an alphabet):\033[0m ";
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


    //email input
    cout << "..........................................................................................................\n";
    cout << "\t \033[34menter email=\033[0m";
    cin.ignore();
    getline(cin, s3);
    s3 = validemail(s3);
    for (int i = 0; i < 10; i++) {
        u.email[i] = s3[i];

    }
    u.email[10] = '\0';
    cout << "..........................................................................................................\n";
    //initialize class members
    initialize(u);

    ff.open("admindata.bin", ios::out | ios::app | ios::binary);
    if (!ff.is_open()) {
        cerr << "Error opening the file for writing." << endl;

    }

    //  Write the structure to the file and save
    ff.write(reinterpret_cast<const char*>(&u), sizeof(User2));

    // Check if the write operation was successful or not
    if (!ff.good()) {
        cerr << "Error occurred while writing to file..admindata.txt" << endl;

    }

    // Close the file
    ff.close();


    //prompts the user
    cout << "User data has been written to file successfully  admindata.txt " << endl;


    // prompts about faliure
    ff.open("admindata.bin", ios::in | ios::binary);
    if (!ff.is_open()) {
        cerr << "Error opening the file for reading.  admindata.txt" << endl;

    }

    //display respective menu
    menu();

}









void admin::viewtotalvisitors() {
    cout << ":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
    cout << "\033[43m...................total number of users who used this app by now= " << usage << "  ..........................................\033[0m" << endl;
    cout << ":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
}






//tells about registered accountsd
void admin::registereduserscount() {
    cout << ":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
    cout << "\033[45m count of registered users as follow=\033[0m\n1.customers = " << customernumber << endl;
    cout << "2. traineers = " << taineenumber << endl;
    cout << "3.admins=" << adminnumber << endl;
    cout << ":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
}






//shows profile
void admin::viewprofile() {
    cout << ":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
    cout << "user name= " << this->username << endl;
    cout << "\033[45m status = ACTIVE \033[0m" << endl;
    cout << ":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n";
}






//menu display
void admin::menu() {
    cout << "\033[35m <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<(((((((  ADMIN  DASHBOARD ))))))>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\033[0m\n";
    int temp = 0;
    cout << "\033[41menter 1 to view your profile \neneter 2 to see number of times app is being visited \n 3 to see total number of registered users \n 4 to recover password \n 5 to exit\033[0m ";
    cin >> temp;
    cin.get();
    system("cls");
    while (temp != 5) {
        switch (temp) {

            cout << endl;
        case 1:
            viewprofile();
            break;



        case 2:
            cout << endl;
            viewtotalvisitors();
            cout << endl;
            break;


        case 3:
            cout << endl;
            registereduserscount();
            cout << endl;
            break;


        case 4:
            cout << "**********************************************************************************\n";
            cout << "\033[41mpassword recovered !!\033[0m";
            cout << "your password is =" << this->password << endl;
            cout << "**********************************************************************************\n";
            break;


        default:
            break;


        }
        cout << endl;
        cout << "\033[41menter 1 to view your profile \neneter 2 to see number of times app is being visited \n 3 to see total number of registered users \n 4 to recover password \n 5 to exit\033[0m ";
        cin >> temp;
        cin.get();
        system("cls");
        cout << endl;
    }

    if (temp == 5)
        cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<   EXIT   >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
}