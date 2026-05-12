
#include<fstream>
#include"booktrainer.h"
using namespace std;

struct work {
	char name[11];
	int caloriesburnt;
	int days;
	int minutes;
	work() :name{}, caloriesburnt(0), days(0), minutes(0) {}
};





class workout{
protected:
	booktrainer book;
	string choice;
	int caloriesburnt;
	char trainername[11];
	int days;
	int minutes;
	fstream ff;
public:
	workout() :choice(" "), caloriesburnt(0), trainername(" "), days(0), minutes(0) {}
	//for flexibility
	void selectworkout1();

	//for cardio
	void selectworkout2();

	//help to choose type of exercise
	void optionsofworkout();


	//getter
	string getname() {
		return choice;
	}

	//getter
	string gettrainer() {
		return trainername;
	}

	//setter
	void setcalories(int calorie) {
		caloriesburnt = calorie;
	}

	//getter
	int getcalories() const {
		return caloriesburnt;
	}

	//edit workout
	void editworkout( );


	//display workout info
	void displayworkoutinfo();


	//calculate calories burnt
	int calculatecaloriesburnt();


	

	
};









//definition of member functions
void workout::selectworkout1() {
	int temp = 0;
	char category = 'F';
	cout << "__________________________________________________________________________________________________________________________________________________" << endl;
	char* name = book.displaytrinersavailble(category);
	for (int i = 0; i < 10; i++) {														//help to select trainer
		trainername[i] = name[i];
	}
	trainername[10] = '\0';




	string type[2] = { "yoga","stretching" };									//availble options
	int calories[2] = { 10,20 };
	cout << "__________________________________________________________________________________________________________________________________________________" << endl;
	cout << "\033[36menter 1 to select yoga , 2 to select stretching\033[0m\n";								
	cin >> temp;
	while (!(temp == 1 || temp == 2)) {
		cout << "\n \033[36mre enter 1 to select yoga , 2 to select stretching-\033[0m\n";
		cin >> temp;																				//validation
	}

	//intialization
	if (temp == 1) {
		this->choice = type[0];
		this->caloriesburnt = calories[0];
	
		cout << "\033[36m................................add duration in days...............................\033[0m";
		cin >> temp;
		while (temp < 0 || temp>7) {
			cout << "\n re add duration in days again=";
			cin >> temp;																										//help to customize workout
		}
		this->days = temp;
		cout << "\033[36m............................enter duration in minutes..................................\033[0m";
		cin >> temp;
		while ((temp < 15 || temp>60)) {
			cout << "\nre enter duration in minutes=";
			cin >> temp;
		}
		this->minutes = temp;

	}
	//intoalization
	else {
		this->choice = type[1];
		this->caloriesburnt = calories[1];
		cout << "\033[36m................................add duration in days...............................\033[0m";

		cin >> temp;
		while (temp < 0 || temp>7) {
			cout << "\n re add duration in days again=";																					//help to customize workout
			cin >> temp;
		}
		this->days = temp;
		cout << "\033[36m............................enter duration in minutes..................................\033[0m";
		cin >> temp;
		while ((temp < 15 || temp>60)) {
			cout << "\n re enter duration in minutes=";
			cin >> temp;
		}
		this->minutes = temp;
		
	}
	
}





void workout::selectworkout2() {
	int temp = 0; 
	char category = 'C';
	cout << "__________________________________________________________________________________________________________________________________________________" << endl;
	char* name = book.displaytrinersavailble(category);
	for (int i = 0; i < 10; i++) {
		trainername[i] = name[i];																								//help to select trainer
	}
	trainername[10] = '\0';
	string type[2] = { "running","jogging" };
	int calories[2] = { 100,200 };
	cout << "__________________________________________________________________________________________________________________________________________________" << endl;
	cout << "\033[35menter 1 to select running , 2 to select jogging\033[0m\n";
	cin >> temp;																															//customizing workout
	while (!(temp == 1 || temp == 2)) {
		cout << "\n re enter 1 to select running , 2 to select jogging\n";
		cin >> temp;
	}

	//input validation
	if (temp == 1) {
		this->choice = type[0];
		this->caloriesburnt = calories[0];
		cout << "\033[35m................................add duration in days...............................\033[0m";
		cin >> temp;
		while (temp < 0 || temp>7) {
			cout << "\n re add duration in days again=";
			cin >> temp;
		}
		this->days = temp;
		cout << "\033[35m............................enter duration in minutes..................................\033[0m";
		cin >> temp;
		while ((temp < 15 || temp>60)) {
			cout << "\n re enter duration in minutes=";
			cin >> temp;
		}
		this->minutes = temp;
	}
	//initialization
	else {
		this->choice = type[1];
		this->caloriesburnt = calories[1];
		cout << "\033[35m................................add duration in days...............................\033[0m";
		cin >> temp;
		while (temp < 0 || temp>7) {
			cout << "\n re add duration in days again=";
			cin >> temp;
		}
		this->days = temp;
		cout << "\033[35m............................enter duration in minutes..................................\033[0m";
		cin >> temp;
		while ((temp < 15 || temp>60)) {
			cout << "\n re enter duration in minutes=";
			cin >> temp;
		}
		this->minutes = temp;
		
	}

	
	
}


//displays workout information
void workout:: displayworkoutinfo() {
	cout << endl;
	cout << "name of exercise=" << choice << endl;
	cout << "trainer name=" << trainername << endl;
	cout << "days=" << days << endl;
	cout << "minutes per day=" << minutes << endl;
	cout << "total calories burnt=" << calculatecaloriesburnt() << endl;
	cout << endl;
}


//returns caalculated calories burnt
int  workout::calculatecaloriesburnt() {
	int	cal = caloriesburnt * days;
	setcalories(cal);
	return cal;
}


//help to edit workout
void workout:: editworkout( ) {
	int temp = 0;
	cout << "\033[35m^^^^^^^^^^^^^^^^^^^^^^^  enter 1 to select category flexibility and 2 to add category cardio   ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\033[0m\n ";
	cin >> temp;
	cin.get();
	system("cls");
	while (!(temp == 1 || temp == 2)) {
		cout << "\n re enter your choice=";
		cin >> temp;
	}

	switch (temp) {
	case 1:
		selectworkout1( );
		break;
	case 2:
		selectworkout2( );
		break;
	}

}





//provide options for selecting workout
void workout::optionsofworkout( ) {
	work w;
	int temp = 0;
	cout << "\033[35m^^^^^^^^^^^^^^^^^^^^^^^enter 1 to make a choice from category Flexibilty and 2 to make a choice from cardio ^ ^^^^^^^^^^^^^^^^^^^^^^^^^^\033[0m\n";
	cin >> temp;
	cin.get();
	system("cls");
	while (!(temp == 1 || temp == 2)) {
		cout << "re enter choice=";
		cin >> temp;
	}
	if (temp == 1)
		selectworkout1( );

	else
		selectworkout2( );


}