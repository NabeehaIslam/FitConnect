#pragma once
#include<fstream>
#include<iostream>

using namespace std;
struct local {
    char name[11];
    char speciality;
    local() :name{}, speciality(' ') {}
};

class booktrainer {
	fstream ff;          //object to read write data
public:


    //display all availble trainers
    char* displaytrinersavailble(char category);
};






char* booktrainer::displaytrinersavailble(char category) {
    local l;
    cout << " \033[41m  ***********************************   trainers availble   *********************************************\033[0m \n";
    ff.open("trainername.bin", ios::in | ios::binary);
    if (!ff.is_open()) {
        cerr << "Error opening the file for reading.  trainername.txt" << endl;

    }
    int count = 0;
    // Read data from the file
    cout << "\033[34m****************************************************************************************************************\033[0m\n";
    while (ff.read(reinterpret_cast<char*>(&l), sizeof(local))) {
        // Display the read data
        cout << " trainer number= " << ++count << endl;
        cout << " Read trainername: " << l.name << endl;
        cout << "speciality=" << l.speciality << endl;

        cout << "\033[34m****************************************************************************************************************\033[0m\n";
    }

    // Close the file
    ff.close();
    //prompts if  user not found
    if (count == 0)
        cout << "no trainer exists\n";


    int choice = 0;

    //allow to choose trainer
    cout << "\033[34m..........enter number corresponding to your choice trainer ..........\033[0m\n";
    cin >> choice;
    while (choice > count || choice < 0) {
        cout << "\nre enter=\n";                                                            //input validation
        cin >> choice;
    }

    //prompts if file is not getting opened for reading
    ff.open("trainername.bin", ios::in | ios::binary);
    if (!ff.is_open()) {
        cerr << "Error opening the file for reading. trainername.bin" << endl;
        return NULL;
    }

    // Read and discard data until reaching the selected trainer
    for (int i = 1; i <= choice; ++i) {
        if (!ff.read(reinterpret_cast<char*>(&l), sizeof(local))) {
            cerr << "Error reading trainer data." << endl;
            ff.close();
            return NULL;
        }
    }
    ff.close();

    //walidates if speciality of trainer matches our requires speciality
    if (l.speciality == category) {

        // Display selected trainer
        cout << "\033[33mYou selected: \033[0m" << endl;
        cout << "\033[33mTrainer name: \033[0m" << l.name << endl;
        cout << "\033[33mSpeciality:\033[0m " << l.speciality << endl;
        return l.name;
        //returns selected trainer name
    }


    else {

        //prompts to input again and again until right trainer is selected
        while (!(l.speciality == category)) {
            cout << "\033[46m..........enter number corresponding to your choice trainer ..........\033[0m\n";
            cin >> choice;
            while (choice > count || choice <= 0) {
                cout << "\nre enter=\n";
                cin >> choice;
            }

            ff.open("trainername.bin", ios::in | ios::binary);
            if (!ff.is_open()) {
                cerr << "Error opening the file for reading. trainername.bin" << endl;
                return NULL;
            }

            // Read and discard data until reaching the selected trainer
            for (int i = 1; i <= choice; ++i) {
                if (!ff.read(reinterpret_cast<char*>(&l), sizeof(local))) {
                    cerr << "Error reading trainer data." << endl;
                    ff.close();
                    return NULL;
                }
            }

            if (l.speciality == category) {

                // Display selected trainer
                cout << "\033[33mYou selected:\033[0m " << endl;
                cout << "\033[33mTrainer name:\033[0m " << l.name << endl;
                cout << "\033[33mSpeciality: \033[0m" << l.speciality << endl;
                return l.name;
                break;
                //returns selected trainer name
            }

            ff.close();
        }


    }
}