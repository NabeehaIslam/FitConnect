#pragma once
#include<iostream>
#include<fstream>
#include<iomanip>
using namespace std;
//structure to store data to file
struct temp {
	double goal[7];
	double done[7];
	temp() :goal{}, done{} {}
};


class progress {
	double goal[7];
	double done[7];
	fstream ff;
public:
	progress() :goal{}, done{} {}//default constructor


	//input of workdone on daily bases
	void inputworkdone();



	//writed data to file for record
	void writhingandreadingprogress(temp& obj);





	//displays progress in line chart form
	void viewprogressingraph();




};








//input of workdone on daily bases
void progress::inputworkdone() {
	temp temporary;
	double temp1 = 0;
	double temp2 = 0;																		//inset weekly data
	cout << " \033[41m <<<<<<<<<<<<<<<<<<<<<<<<<<<<<  insert a week data  >>>>>>>>>>>>>>>>>>>>>>>>>>>>>\\033[0mn";


	for (int i = 0; i < 7; i++) {
		cout << "\033[41m..... Day " << i + 1 << " data.....\033[0m\n";
		cout << "enter goal  :  (calories to be burnt)\n";
		cin >> temp1;
		while (temp1 <= 0 || temp1 > 1000000) {
			cout << "\tre enter goals=";
			cin >> temp1;
		}
		goal[i] = temp1;
		temporary.goal[i] = temp1;
		cout << "enter calories burt down during workout\n";
		cin >> temp2;
		while (temp2 < 0) {
			cout << "\tre enter calories burt down during workout\n";
			cin >> temp2;
		}
		done[i] = temp2;
		temporary.done[i] = temp2;
	}
	writhingandreadingprogress(temporary);													//writed data to file for record
}











//writed and read data to file for record
void progress::writhingandreadingprogress(temp& obj) {


	//function to write user progress in file
	ff.open("progress.bin", ios::out | ios::binary | ios::app);
	if (ff.is_open()) {
		ff.write(reinterpret_cast<const char*>(&obj), sizeof(temp));
		ff.close();
		cout << "Data written to file successfully." << endl;

	}
	else {
		cerr << "Could not open file for writing." << endl;
	}



	temp t;
	//// Function to read  user progress
	ff.open("progress.bin", ios::in | ios::binary);
	if (ff.is_open()) {

		ff.read(reinterpret_cast<char*>(&t), sizeof(temp));
		ff.close();

	}
	else {
		cerr << "Could not open progress file for reading." << endl;
	}
	ff.close();

	//displays user progress
	cout << "\t\033[41mdata from progress =\033[0m \n";
	cout << ">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>*****************************<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n";
	for (int i = 0; i < 7; i++) {
		cout << "___________________________________________________________________________________________________\n";
		cout << "...........goal of day..............." << i + 1 << " calories to be burnt   " << t.goal[i] << endl;
		cout << "...........done on day................" << i + 1 << " done on same day   " << t.done[i] << endl;
		cout << "___________________________________________________________________________________________________\n";
	}

	cout << endl;
}




//displays progress in line chart form
void progress::viewprogressingraph() {
	cout << setw(15) << "prgress" << endl;
	for (int i = 0; i < 7; i++) {
		if (goal[i] < done[i])
			cout << setw(15) << "**********" << "day" << i + 1 << endl;
		else if (goal[i] == done[i])
			cout << setw(15) << "********" << i + 1 << endl;
		else
			cout << setw(15) << "***" << "day" << i + 1 << endl;

	}
}