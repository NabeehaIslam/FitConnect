#pragma once
#include<iostream>
using namespace std;


class nutrition {
    int maxcalories;
    int mincalories;
    int carbs;
    int calories;
    int proteins;
    int fats;

public:


    nutrition() :maxcalories(0), mincalories(0),carbs(0),calories(0),proteins(0),fats(0) {
        int a = 0;                                                                                                                              //default constructor
        cout << "\033[36menter 1 if you have loseweight goal and 2 if you want to build muscles=\033[0m\n";
        cin >> a;
        while (!(a == 1 || a == 2)) {
            cout << "\033[36menter 1 if you have loseweight goal and 2 if you want to build muscles=\033[0m\n";
            cin >> a;                                                                                                           //asks about goal and do input validation
        }
        //initialize range of calories on basis of choice and wight
        if (a == 1) {
            if (a > 55) {
                maxcalories = 11800;
                mincalories = 11200;
            }

            else {

                maxcalories = 13000;
                mincalories = 11800;
            }
        }

        else {
            if (a > 55) {


                maxcalories = 11800;
                mincalories = 11200;
            }

            else {

             
                maxcalories = 13200;
                mincalories = 13000;
            }

        }
    
    }





    //recomends nutrition on basis of weight

    void recomendationengine(int weight);






    //help to tell if our intake is right or not
    void calorietracking();





};








//recomends nutrition on basis of weight

void nutrition:: recomendationengine(int weight) {
    if (weight > 55 && weight < 100) {
        cout << "\033[43m<<<<<<<<<<<<<<<<<<<<  status = normal  >>>>>>>>>>>>>>>>>>>>>>\033[0m \n";
        cout << "\t\033[45m you should intake following nutients in mentioned quantity =  \n\t 1.carbohydartes 100 to 1000000 units per week  \n\t 2. proteins 300 to 5000 units per week  \n \t3. lipids 100 to 300 units per week\033[0m\n";
    }

    else if (weight < 55) {
        cout << "\033[43m<<<<<<<<<<<<<<<<<<<  status = underweight  >>>>>>>>>>>>>>>>>>" << endl;
        cout << " \t\033[45myou should intake following nutients in mentioned quantity = \n\t 1.carbohydartes 150000  to 20000000 units per week  \n\t 2. proteins 5000  to 150000 units per week \n\t 3. lipids 300 to 1300 units per week\033[0m\n";
    }

    else if (weight > 100) {
        cout << "\033[43m<<<<<<<<<<<<<<<<<<<<<  status = overweight  >>>>>>>>>>>>>>>>>>>>>>>>.\n";
        cout << " \t\033[45myou should intake following nutients in mentioned quantity = \n\t 1.carbohydartes  100  to 300 units per week \n\t 2. proteins 50  to 150 units per week \n\t 3. lipids 100 to 300 units per week\033[0m \n";
    }
}








//help to tell if our intake is right or not
void nutrition::calorietracking() {
    int carb = 0;
    int proteins = 0;
    int lipids = 0;
    int calories = 0;
    cout << "\033[43m+++++++++++++++++++++++++++++++  enter you intake of nutients for this week  ++++++++++++++++++++++++++++++++++++++++++\033[0m\n";
    for (int i = 0; i < 7; i++) {
        cout << "\t for day = " << i + 1 << endl;
        cout << "\t enter carbs intake = ";
        cin >> carb;
        while (carb < 0 || carb>1000000000) {
            cout << "\nre enter =";
            cin >> carb;
        }

        cout << "\tenter proteins intake = ";
        cin >> proteins;
        while (proteins < 0 || proteins>1000000000) {
            cout << "\nre enter =";
            cin >> proteins;
        }



        cout << "\tenter lipid intake = ";
        cin >> lipids;
        while (lipids < 0 || lipids>1000000000) {
            cout << "re enter =";
            cin >> lipids;
        }


        calories += 7 * carb + 7 * proteins + 10 * lipids;
    }


    if (calories > maxcalories) {
        cout << endl;
        cout << "\033[45m----------------------------------------------------------------------------------------------\033[0m\n";
        cout << " \t High calorie intake!!  maximum limit exceeded\n";
        cout << " \tcut down calories intake count1 \n";
        cout << " \tyour intake= " << calories << endl;
        cout << " \tcalories allowed according to your plan =" << maxcalories << " to " << mincalories << endl;
        cout << "\033[45m----------------------------------------------------------------------------------------------\033[0m\n";
    }

    else if (calories == maxcalories) {
        cout << endl;
        cout << "\033[45m----------------------------------------------------------------------------------------------\033[0m\n";
        cout << " \tyou are on right track !! \n";
        cout << " \t keep it up :-)\n ";
        cout << " \tcalories allowed according to your plan =" << maxcalories << " to " << mincalories << endl;
        cout << "\033[45m----------------------------------------------------------------------------------------------\033[0m\n";
    }


    else if (calories < mincalories) {
        cout << endl;
        cout << "\033[45m----------------------------------------------------------------------------------------------\033[0m\n";
        cout << "\tlow calorie intake!! \n";
        cout << "\tincrease calories intake count1 \n";
        cout << "\tyour intake= " << calories << endl;
        cout << "\tcalories intake according to your plan =" << maxcalories << " to " << mincalories << endl;
        cout << "\033[45m----------------------------------------------------------------------------------------------\033[0m\n";
    }
}