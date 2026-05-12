#include"gen.h"
#include"workout.h"
#include"socials.h"
#include"nutrition.h"
#include"progress.h"
#include"challenges.h"
#include"activity.h"
#include<iostream>
using namespace std;




//stricture for data reading writing
struct User {
    char name[11];
    char password[9];
    char email[11];
    double weight;
    double height;
    int age;
    User() :name("default"), password("hello"), email("email"), weight(0), height(0) {}    //default constructor

};


//structure to read write data from user points file
struct userpoints {
    char name[11];
    int points;
    userpoints() :name{}, points(0) {}                                                      //default constructor
};


//customer class virtually inherited by user class
class customer :public userinfo {
private:
    fstream ff;
    socialinteraction interaction;
    workout work;
    challenges challange;
    nutrition nutritions;
    progress progres;
    activity suggestion;
    double weight;
    double height;
    int age;
    string trainername;
    int caloriesburnt;
    string workoutname;
    int badges;
   
    

public:
    //default constructor
    customer():weight(0),height(0),age(0),trainername(" "),caloriesburnt(0),workoutname(" "),badges(0) {
        readDataFromFile1();
    }


    //getter
    char* returnname(){
        return username;
    }

    //to put check on badges COUNT
    void saveDataToFile1();


    //READ BADGES COUNT FROM FILE
    void readDataFromFile1();



    //FUNCTION TO DISPLAY USER PROFILE
    void viewprofile();




    //menu for sign up
    void menu(User& u);




    //input of credentials


    void inputcredentials(string& s1, string& s2, string& s3, char c, User& u, fstream& ff, bool flag);


    //function to intialize registered user
    
    void initializeregistered(User& u);







    //initailization of new user
    void initializenew(User& u);

  
    //sign up logic
    void signup();




    //login logic

    void login();



        //getter
    string gettrainer() {
        return trainername;
    }

        //setter
    void settrainer(string s) {
        trainername = s;
    }
    



    //menu for old login users

    void menu2(User& u);

   
   

};














//to put check on badges COUNT
void  customer:: saveDataToFile1() {
    userpoints point;
    for (int i = 0; i < 10; i++) {
        point.name[i] = username[i];
    }
    point.name[10] = '\0';
    point.points = badges;
    ofstream outFile("userpoints.bin", ios::binary | ios::out);
    if (outFile.is_open()) {
        outFile.write(reinterpret_cast<char*>(&point), sizeof(userpoints));

        outFile.close();
    }
    else {
        cout << "\033[31mUnable to open file for writing.\033[0m" << endl;
    }
}





//READ BADGES COUNT FROM FILE
void customer::readDataFromFile1() {
    bool found = false;
    ifstream inFile("userpoints.bin", ios::binary | ios::in);
    if (inFile.is_open()) {
        userpoints point;

        while (inFile.read(reinterpret_cast<char*>(&point), sizeof(userpoints))) {
            if (strcmp(username, point.name) == 0) {
                badges = point.points;
                found = true;
                break;
            }
        }

        inFile.close();
        if (!found) {
            cout << "\033[31mUnable to open file for reading. Initializing counts to zero.\033[0m" << endl;
            badges = 0;
        }
    }

    else {
        cout << "\033[31mUnable to open file USERPOINTS for reading. Initializing BADGES  to zero.\033[0m" << endl;
        badges = 0;
    }
}




//FUNCTION TO DISPLAY USER PROFILE
void customer::viewprofile() {
    cout << "\033[46m<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
    cout << "\033[36muser name=\033[0m" << this->username << endl;
    cout << "\033[36mbadges earned =\033[0m" << this->badges << endl;
    cout << "\033[36mstatus = Active \033[0m\n ";
    cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\033[0m\n";
}





//menu for sign up
void customer::menu(User& u) {
    char* pointer;
    int c = 0;
    cout << endl;
    cout << "\033[43m <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<((((((( NEWLY REGISTERED CUSTOMER DASHBOARD ))))))>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\033[0m\n";
    cout << "\033[45m 1 to view profile \n select 2 to add workout \n 3 to track nutrition \n 4 to get recomdation\n 5 to interact\n 6 to track progress\n 7 to participate in challanges \n 8 to view suitable activity for you according to your location \n 9 to recover passowrd\n 10 to exit \033[0m \n";
    cin >> c;
    cin.get();
    system("cls");
    while (c != 10) {
        cout << "________________________________________________________________________________________________________________________________\n";
        switch (c) {



        case 1:
            viewprofile();
            break;



        case 2:
            pointer = returnname();
            cout << "\033[45m enter 1 for input of workout , 2 to view workout details , 3 to edit workout details and 4 to exit \033[0m \n";
            cin >> c;
            cin.get();
            system("cls");
            while (c != 4) {
                switch (c) {
                case 1:
                    work.optionsofworkout();
                    break;
                case 2:
                    work.displayworkoutinfo();
                    break;
                case 3:
                    work.editworkout();
                    break;
                case 4:
                    break;
                }
                cout << "\033[45m enter 1 for input of workout , 2 to view workout details , 3 to edit workout details and 4 to exit \033[0m \n";
                cin >> c;
                cin.get();
                system("cls");
            }
            break;


        case 3:
            cout << endl;
            nutritions.calorietracking();
            cout << endl;
            break;



        case 4:
            cout << endl;
            nutritions.recomendationengine(this->weight);
            cout << endl;
            break;




        case 5:
            cout << endl;
            pointer = returnname();
            interaction(pointer);
            interaction.menu();
            cout << endl;
            break;


        case 6:
            cout << endl;
            progres.inputworkdone();
            progres.viewprogressingraph();
            cout << endl;
            break;


        case 7:
            cout << endl;
            challange.menu();
            this->badges += challange.getpoints();
            cout << "\033[45m points earned by user in this game =  \033[0m " << challange.getpoints() << endl;
            cout << "\033[45m total points earned by  =  \033[0m " << this->badges << endl;
            saveDataToFile1();
            cout << endl;
            break;


        case 8:
            cout << endl;
            suggestion.locator();
            cout << endl;
            break;



        case 9:
            cout << "\033[45m<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<.....>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>> \033[0m \n";
            cout << "your password has been recovered ! \n";
            cout << "your password is =" << this->password << endl;
            break;



        default:
            break;



        }
        cout << endl;
        cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";
        cout << "\033[45m 1 to view profile \n select 2 to add workout \n 3 to track nutrition \n 4 to get recomdation\n 5 to interact\n 6 to track progress\n 7 to participate in challanges \n 8 to view suitable activity for you according to your location \n 9 to recover passowrd\n 10 to exit \033[0m \n";
        cin >> c;
        cin.get();
        system("cls");
        cout << endl;
    }


    if (c == 10)
        cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<   EXIT   >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";

}






void customer:: inputcredentials(string& s1, string& s2, string& s3, char c, User& u, fstream& ff, bool flag) {


    cout << endl;
    cout << "************************************************input credentials*****************************************************\n";
    cin.ignore();
    cout << "\033[46mEnter username : \033[0m";
    getline(cin, s1);
    s1 = validname(s1);

    for (int i = 0; i < 10; i++) {
        u.name[i] = s1[i];

    }
    u.name[10] = '\0';


    cout << "..................................................................................................................................\n";
    //password validation+input
    cout << "\033[46mEnter password (size == 8 and last digit is an alphabet): \033[0m";
    // Read password character by character
    for (int i = 0; i < 8; ++i) {
        c = _getch();
        s2 += c;
        cout << '*';        // Print '*' instead of the actual character
    }
    s2 = validpassowrd(s2);
    u.password[8] = '\0';
    cin.ignore();


    //email input and validation
    cout << "..................................................................................................................................\n";
    cout << "\033[46menter email\033[0m";
    getline(cin, s3);
    s3 = validemail(s3);
    for (int i = 0; i < 10; i++) {
        u.email[i] = s3[i];

    }
    u.email[10] = '\0';


}





//initialize already registered user
void customer::initializeregistered(User& u) {

    //intialize username , password and email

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








//initailization of new user
void customer:: initializenew(User& u) {

    //intialize username , password and email

    for (int i = 0; i < 11; i++) {
        username[i] = u.name[i];
    }
    for (int i = 0; i < 9; i++) {
        password[i] = u.password[i];
    }
    for (int i = 0; i < 11; i++) {
        email[i] = u.email[i];
    }



    double temp = 0;
    int t = 0;
    //input of weight etc from user and initialization
    cout << "..................................................................................................................................\n";
    cout << "\033[33menter weight= \033[0m";
    cin >> temp;
    while (temp <= 25 || temp >= 150) {
        cout << "re enter weight= ";
        cin >> temp;
    }
    cout << "..................................................................................................................................\n";
    weight = temp;
    u.weight = temp;
    cout << "\033[33menter age=\033[0m";
    cin >> t;
    while (t <= 16 || t > 88) {
        cout << "re-enter age=\033[0m";
        cin >> t;
    }
    age = t;
    u.age = t;
    cout << "..................................................................................................................................\n";
    cout << "\033[33menter height=\033[0m";
    cin >> temp;
    while (temp <= 0 || temp > 6) {
        cout << "\033[33mre-enter height=\033[0m";
        cin >> temp;
    }
    height = temp;
    u.height = temp;
    cout << "..................................................................................................................................\n";




}







//sign up logic
void  customer::signup() {
    string s1;
    string s2;
    string s3;
    char c;
    User u;
    int c1 = 0;
    bool flag = false;
    bool uniqueUsername = false;
    uniqueUsername = false;

    //checks if name is unique / not
    cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<  sign up  >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n";

    //ensures user name is unique
    while (!uniqueUsername) {
        cout << "\033[35mEnter username: \033[0m";
        cin.ignore();
        getline(cin, s1);
        s1 = validname(s1);
        ifstream file("customerdata.bin", ios::binary | ios::in);
        if (!file.is_open()) {
            cerr << "Error opening the file for reading." << endl;

        }
        uniqueUsername = true;
        while (file.read(reinterpret_cast<char*>(&u), sizeof(User))) {
            string userData(u.name);
            string username = userData.substr(0, 10);
            if (u.name == s1) {
                cout << "\033[35mUsername already exists. Please choose another username.\033[0m" << endl;
                uniqueUsername = false;
                break;
            }
        }
        file.close();
    }


    //storing data to structure for writing
    for (int i = 0; i < 10; i++) {
        u.name[i] = s1[i];

    }
    u.name[10] = '\0';



    cout << "..................................................................................................\n";
    cout << "\033[35mEnter password (size == 8 and last digit is an alphabet):\033[0m ";
    // Read password character by character
    for (int i = 0; i < 8; ++i) {
        c = _getch();
        s2 += c;
        cout << '*'; // Print '*' instead of the actual character
    }
    s2 = validpassowrd(s2);
    //initialize structure
    for (int i = 0; i < 8; i++) {
        u.password[i] = s2[i];
    }
    u.password[8] = '\0';

    cin.ignore();
    //email input
    cout << "..................................................................................................\n";
    cout << "\033[35menter email=\033[0m";
    getline(cin, s3);
    s3 = validemail(s3);
    for (int i = 0; i < 10; i++) {
        u.email[i] = s3[i];

    }
    u.email[10] = '\0';


    //intialize class mebers with input data
    initializenew(u);

    ff.open("customerdata.bin", ios::out | ios::app | ios::binary);
    if (!ff.is_open()) {
        cerr << "\033[31mError opening the file for writing.\033[0m" << endl;

    }

    //  Writes the structure with user data to the file
    ff.write(reinterpret_cast<const char*>(&u), sizeof(User));



    // Check if the write operation was successful or not
    if (!ff.good()) {
        cerr << "\033[31mError occurred while writing to file..customerdata.txt\033[0m" << endl;

    }
    // Closes the file
    ff.close();


    //prompts about succesfully inputting data to file
    cout << "\033[31mUser data has been written to file successfully  customerdata.txt\033[0m " << endl;



    //displays menu to newly registered user

    menu(u);

}


















//login logic

void customer:: login() {
    string s1;
    string s2;
    string s3;
    char c = ' ';
    User u;
    int c1 = 0;
    bool flag = false;

    //input of credentials and sauthentication
    inputcredentials(s1, s2, s3, c, u, ff, flag);



    flag = false;
    cout << "<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< log in>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>.\n";
    ff.open("customerdata.bin", ios::binary | ios::in);
    if (!ff.is_open()) {
        cerr << "Error opening the file for reading: " << "customerdata.bin" << endl;
        flag = false;
    }


    // Read each record from the binary file to check if user exist
    while (ff.read(reinterpret_cast<char*>(&u), sizeof(User))) {
        // Compare username and password peresent in file  with the entered data
        if (u.name == s1 && u.password == s2 && u.email == s3) {
            cout << "User exists! successfull login" << endl;
            initializeregistered(u);                                                                        //breaks if user found
            readDataFromFile1();
            flag = true;

            break;
        }
    }
    ff.close();


    //prompts if file is not opened
    ff.open("customerdata.bin", ios::in | ios::binary);
    if (!ff.is_open()) {
        cerr << "Error opening the file for reading.  customerdata.txt" << endl;

    }


    //prompts if user not found
    if (flag == false) {
        while (flag == false) {
            cout << "not found create an account first\n";
            signup();                                                                               //enables to signin first
            flag = true;
        }
    }

    else
        menu2(u);

    //display respective menu to already registered user
    cin.get();
    system("cls");
  
   

}






//menu for old login users

void customer::menu2(User& u) {
    cout << "\033[43m<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<(((((((  REGISTERED CUSTOMER DASHBOARD ))))))>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\033[0m\n";
    char* pointer;
    int c = 0;
    cout << endl;
    cout << "\033[31m select 1 to view your profile\n 2 to get recomdation\n3 to track nutrition\n 4 to interact\n 5 to track progress\n 6 to participate in challanges \n 7 to view suitable activity for you according to your location \n 8 to recover password \n 9 to exit\033[0m ";
    cin >> c;
    cin.get();
    system("cls");
    while (c != 9) {
        switch (c) {


        case 1:
            viewprofile();                                                       //profile view feauture
            break;


        case 2:
            nutritions.recomendationengine(this->weight);                            //recomendation feature
            break;


        case 3:
            nutritions.calorietracking();                                            //nutrition tracking feature
            break;



        case 4:                                                                      //interaction feature
            pointer = u.name;
            interaction(pointer);
            interaction.menu();
            break;



        case 5:                                                                      //view progress feature
            progres.inputworkdone();
            progres.viewprogressingraph();
            break;



        case 6:
            challange.menu();                                                        //challenges perticipation                   
            this->badges += challange.getpoints();
            cout << challange.getpoints() << " points earned in current game " << endl;
            cout << "total points= " << this->badges << endl;
            saveDataToFile1();
            break;


        case 7:                                                                         //gps feature
            suggestion.locator();
            break;


        case 8:                                                                          //password recovery feature
            cout << "\033[31m <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<.....>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\033[0m\n";
            cout << "your password hasbeen recovered !\n";
            cout << "your passowrd is =" << this->password << endl;
            break;



        default:
            break;


        }

        cout << "---------------------------------------------------------------------------------------------------------------------------------\n";
        cout << "\033[31m select 1 to view your profile\n 2 to get recomdation\n3 to track nutrition\n 4 to interact\n 5 to track progress\n 6 to participate in challanges \n 7 to view suitable activity for you according to your location \n 8 to recover password \n 9 to exit \033[0m";
        cin >> c;
        cin.get();
        system("cls");
    }
    if (c == 9)
        cout << "\033[31m <<<<<<<<<<<<<<<<<<<<<<<<<<<   EXIT   >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\033[0m\n";

}



