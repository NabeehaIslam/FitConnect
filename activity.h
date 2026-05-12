#pragma once
#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;

class activity {
	string activities[3][3];								//a 2d array to store activity and location
	
public:
	activity() {										//default constructor
		activities[0][0] = "jogging";
		activities[0][1] = "ground";
		activities[1][0] = "pushups";
		activities[1][1] = "gym";
		activities[2][0] = "swimming";
		activities[2][1] = "pool";
		
	}
	//locates user
	//generate a random number and predict location as well give suggestion of activity to be done
	void locator();
};





//locates user
	//generate a random number and predict location as well give suggestion of activity to be done
void activity::locator() {
	int temp = 0;
	srand(time(0));
	cout << endl;
	cout << "\033[41m>>>>>>>>>>>>>>>>>>>>>>>>>GPS  system locating you , keep you coonection on<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\033[0m\n";
	temp = rand() % 4;
	if (temp == 3) {
		cout << "\033[34m.................you are outside of gym , enter gym to get suggestion.........................................\033[0m\n";
	}
	else {
		if (temp == 0) {
			cout << " \t\033[33m.. location found ..  " << "<<Ground>> " << " .. suggested activity..  <<jogging>>\033[0m\n";
		}
		else if (temp == 1)

			cout << "\t\033[33m.. location found .. <<gym area>>  .. suggested activity ..    <<pushups>>\033[0m\n";
		else {
			cout << "\t\033[33m.. location found .. <<swimming pool>>  .. suggested activity .. <<swimming>>\033[0m\n";
		}
	}
}