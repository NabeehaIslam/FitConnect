
#include"customer.h"
#include"admin.h"
#include"Header.h"

using namespace std;
//varbles to keep check on login , signup count
int total = 0;
int cus = 0;
int trainee = 0;
int administrtation = 0;


//displays menu
void displaymenu();



//save data of login and sign up counts
void saveDataToFile();





//read data of login signup count
void readDataFromFile();





int main() {
  
    int a = 0;
    userinfo* ptr;                        //pointer of abstract class user info

    //initialize login signup count
    readDataFromFile();
   
    //displays menu
    displaymenu();
    cin >> a;
    cin.get();
    while (!(a == 1 || a == 2)) {                                   //input validation
        cout << "re enter=";
        cin >> a;
    }
   
    system("cls"); // Clear the console screen
  //help to access required login / signup functionalty
    switch (a) {
    case 1:

        cout << "\033[43menter 1 to log in as admin 2 to login as trainer and 3 to login as cutomer\033[0m\n";
        cin >> a;
        cin.get();
        while (!(a == 1 || a == 2 || a==3)) {
            cout << "re enter=";
            cin >> a;
        }
        system("cls");
        switch (a) {

        case 1:
            //login ad admin
            ptr = new admin(total, cus, trainee, administrtation);
            ptr->login();
             ++total;
            break;


        case 2:
           // login as triner
           ptr = new trainer;
            ptr->login();
            ++total;
            break;


        case 3 :
            //login as customer
            ptr = new customer;
            ptr->login();
            ++total;
        
            break;
        }
        break;



    case 2:
        cout << "\033[43menter 1 to signup in as admin 2 to  signup  as trainer and 3 to  signup  as cutomer\033[0m\n";
        cin >> a;
        cin.get();
        while (!(a == 1 || a == 2 || a == 3)) {
            cout << "re enter=";
            cin >> a;                                                   //input validation
        }
        system("cls");
        cin.ignore();
        switch (a) {


        case 1:
            //signup as admin
            ptr = new admin(total,cus,trainee,administrtation);
            ptr->signup();
            ++total;
            ++administrtation;
            break;


        case 2:
            //signup as trainer
           ptr = new trainer;
           ptr->signup();
           ++total;
           ++trainee;
            break;


        case 3:
            //signup as customer
            ptr = new customer;
            ptr->signup();
            ++total;
            ++cus;
            break;
        }
        break;
   }

    saveDataToFile();
   //save login signup count by the end of programme

    return 0;
}








//read data of login and sign up counts
void readDataFromFile() {
    ifstream inFile("userdata.bin", ios::binary | ios::in);
    if (inFile.is_open()) {
        inFile.read(reinterpret_cast<char*>(&total), sizeof(total));
        inFile.read(reinterpret_cast<char*>(&cus), sizeof(cus));
        inFile.read(reinterpret_cast<char*>(&trainee), sizeof(trainee));
        inFile.read(reinterpret_cast<char*>(&administrtation), sizeof(administrtation));
        inFile.close();
    }
    else {
        cout << "Unable to open file for reading. Initializing counts to zero." << endl;
    }
}








//save data of login and sign up counts
void saveDataToFile() {
    ofstream outFile("userdata.bin", ios::binary | ios::out);
    if (outFile.is_open()) {
        outFile.write(reinterpret_cast<char*>(&total), sizeof(total));
        outFile.write(reinterpret_cast<char*>(&cus), sizeof(cus));
        outFile.write(reinterpret_cast<char*>(&trainee), sizeof(trainee));
        outFile.write(reinterpret_cast<char*>(&administrtation), sizeof(administrtation));
        outFile.close();
    }
    else {
        cout << "Unable to open file for writing." << endl;
    }
}





//displays menu
void displaymenu() {

    cout << "\033[5m\033[32m" << setw(70)// ANSI escape code for bold green text
        << "============================\n"
        << setw(67) << "Welcome to FitConnect\n"
        << setw(70) << "============================\n"
        << "\033[0m"; // Reset to default text formatting

    cout << setw(15) << "\033[1m\033[33m" << ".............................select  1  to login   <>   2 to  create account ...............................\033[0m\n";

}

