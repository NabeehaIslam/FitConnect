#pragma once
#include<fstream>
#include<iostream>
using namespace std;
//structure to write data in file
struct one {
    char name[11];
    char experience[26];
    one() :name("dafult"), experience("no") {}

};

class socialinteraction {
private:
	char username[11];
	fstream ff;
public:

    //default constructor
    socialinteraction() :username{} {}




    //overloaded () operator to initialize class
    void operator()(char* name = NULL) {
        for (int i = 0; i < 11; i++) {
            this->username[i] = name[i];
        }
   }




    //help to post 
    void shareexperience();




    //help to view post
    void viewposts();





    //displpay menu
    void menu();


	
};







//help to post 
void socialinteraction:: shareexperience() {
    one oi;
    string s;
    int i = 0;
    cin.ignore();
    cout << "\033[45m********************************* enter your experience with us ***********************************=\033[0m";
    getline(cin, s);
    //intitialize structure
    for (i = 0; s.length() < 25 && i < s.length(); i++) {
        oi.experience[i] = s[i];
    }

    for (int j = i; j < 25; j++) {
        oi.experience[i] = s[i];
    }
    oi.experience[25] = '\0';
    //initialize name
    for (int i = 0; i < 10; i++) {
        oi.name[i] = this->username[i];
    }
    oi.name[10] = '\0';


    //open file for writing post
    ff.open("cexperience.bin", ios::out | ios::binary | ios::app);
    if (ff.is_open()) {
        ff.write(reinterpret_cast<const char*>(&oi), sizeof(one));
        ff.close();
        cout << "Data written to file successfully." << endl;

    }
    //prompts if file not get opened
    else {
        cerr << "Could not open file for writing." << endl;
    }


}














//help to view post
void socialinteraction::viewposts() {
    one oi, io;
    string s;
    int i = 0;
    //reads data from posts file 
    cout << "\033[45m***********************************  posts go like  *********************************************\033[0m\n";
    ff.open("cexperience.bin", ios::in | ios::binary);
    if (ff.is_open()) {
        int count = 0;
        while (ff.read(reinterpret_cast<char*>(&oi), sizeof(one))) {
            // Display the read data
            cout << "<< " << ++count << " >>\n";
            cout << "\t username: " << oi.name << endl;
            cout << "\t experience: " << oi.experience << endl;


        }
    }
    else {                                                          //prompts in case of faliure
        cerr << "Could not open file for reading." << endl;
    }
    ff.close();
}









//displpay menu
void socialinteraction:: menu() {
    int temp = 0;
    cout << "\033[46m******************************enter 1 to share your experience with community and 2 to view all posts***************************************\033[0m \n";
    cin >> temp;
    cin.get();
    system("cls");
    while (!(temp == 1 || temp == 2)) {
        cout << "\n\033[46mre enter 1 to share your experience with community and 2 to view all posts\033[0m \n";
        cin >> temp;
    }

    if (temp == 1)
        shareexperience();
    else
        viewposts();

}


