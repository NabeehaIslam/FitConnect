#pragma once
#include<iostream>
#include<cstdlib>
#include<ctime>
#include<iomanip>
using namespace std;


class challenges {
	int point;													//score of user
	int* participantsscore;											//perticipant scores
	int* participantsid;														//participants ids
	int participants;

public:


	challenges() :point(0), participantsscore(NULL), participantsid(NULL), participants(0) {	}											//default constructr
		  
	~challenges() {
		delete[]participantsid;
		delete[]participantsscore;
	}

	//getter for points
	int getpoints()const {
		return point;
	}
	//menu display for challengres
	void menu();




	//begineer level
	//random generation of players and random scores
	void begineerlevel();










	//for advanced level
	void advancedlevel();






};







void challenges:: menu() {
	int choice = 0;
	cout << "\033[43m*******************  select 1 to participate in begineer level competetion   <<<<>>>>  2 to participate in high level competetion  *********************\033[0m\n";
	cin >> choice;
	cin.get();
	system("cls");
	while (!(choice == 1 || choice == 2)) {
		cout << "\t re enter choice=";
		cin >> choice;
	}
	cout << " \033[43m((((((((((((((((((((((((((   your id is 0  )))))))))))))))))))))))))))))))))))))))\033[0m\n";
	if (choice == 1)
		begineerlevel();
	else
		advancedlevel();
}












//begineer level
	//random generation of players and random scores
void challenges::begineerlevel() {
	int random;
	int yourscore = 0;
	srand(time(0));
	random = rand() % 5;
	while (random == 0 || random == 1) {
		random = rand() % 5;
	}
	participants = random;
	participantsscore = new int[random];
	participantsid = new int[random];
	for (int i = 0; i < random; i++) {
		participantsid[i] = i;
	}
	cout << " \033[43m >>>>>>>>>>>>>>>>>>>>>>>>>>>>>>welcom to fitconnet begineer level compettion<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\033[0m\n";
	cout << "\033[45m...................................you will be competing with " << random - 1 << " participants....................\033[0m\n";

	for (int i = 0; i < random; i++) {
		participantsscore[i] = rand() % 200;
	}


	for (int i = 0; i < random; i++) {
		for (int j = i + 1; j < random; j++) {
			if (participantsscore[i] < participantsscore[j]) {
				int temp = participantsscore[i];
				participantsscore[i] = participantsscore[j];
				participantsscore[j] = temp;


				temp = participantsid[i];
				participantsid[i] = participantsid[j];
				participantsid[j] = temp;
			}
		}
	}

	//winner 
	//get awarded with points if you win
	if (participantsid[0] == 0) {
		this->point += 5;
	}
	else if (participantsid[1] == 1) {
		this->point += 3;
	}

	//score board

	cout << setw(15) << "\033[45m((((((((((  score board  ))))))))))\033[0m\n";
	cout << endl;
	cout << setw(15) << "id" << setw(15) << "score\n";
	cout << "____________________________________________________\n";
	for (int i = 0; i < random; i++) {
		cout << setw(15) << participantsid[i] << setw(15) << participantsscore[i] << endl;
		cout << "____________________________________________________\n";
	}
	cout << "points earned in game=" << point << endl;

}










//for advanced level
void challenges::advancedlevel() {
	int random;
	int yourscore = 0;
	srand(time(0));
	random = rand() % 7;
	while (random == 0 || random < 5) {
		random = rand() % 7;
	}
	participants = random;
	participantsscore = new int[random];
	participantsid = new int[random];
	for (int i = 0; i < random; i++) {
		participantsid[i] = i;
	}
	cout << "\033[44m>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>welcom to fitconnet advanced level compettion <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< \033[0m\n";
	cout << "\033[44m................................you will be competing with " << random - 1 << " participants..................................\033[0m\n";

	for (int i = 0; i < random; i++) {
		participantsscore[i] = rand() % 200;
	}


	for (int i = 0; i < random; i++) {
		for (int j = i + 1; j < random; j++) {
			if (participantsscore[i] < participantsscore[j]) {
				int temp = participantsscore[i];
				participantsscore[i] = participantsscore[j];
				participantsscore[j] = temp;


				temp = participantsid[i];
				participantsid[i] = participantsid[j];
				participantsid[j] = temp;
			}
		}
	}

	//winner gets awarded with points


	if (participantsid[0] == 0) {
		this->point += 10;
	}
	else if (participantsid[1] == 0) {
		this->point += 5;
	}
	else if (participantsid[2] == 0) {
		this->point += 3;
	}

	//score board

	cout << setw(15) << "\033[41m((((((((((  score board  ))))))))))\033[0m\n";
	cout << endl;
	cout << setw(15) << "id" << setw(15) << "score\n";
	cout << "____________________________________________________\n";
	for (int i = 0; i < random; i++) {
		cout << setw(15) << participantsid[i] << setw(15) << participantsscore[i] << endl;
		cout << "____________________________________________________\n";
	}
	cout << "\033[41mpoints earned game=\033[0m" << point << endl;

}














