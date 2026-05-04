#include <iostream>
#include <vector>
#include "TSubstance.h"
#include "TCup.h"
using namespace std;

int main()
{
	TCup kubek1("Kubek 1", 1500);
	TCup kubek2("Kubek 2");
	TCup kubek3("Kubek 3", 1000);
	TCup kubek4("Kubek 4");

	kubek1.add(substancje[0], 100);
	kubek1.add("mleko", 50);
	kubek1.add(substancje[3], 100);
	kubek1.add("piwo", 1000);
	kubek1.add(substancje[2], 25);
	kubek1.add("oliwa", 50);
	kubek1.add(substancje[0], 200);
	kubek1.add("sok", 500);
	kubek1.add("woda", 50);


	kubek1.add_to_percentage_volume("mleko", 25);


	kubek1.add_to_percentage_mass(substancje[0], 75);
	kubek1.show();


	kubek1.add_to_percentage_volume("oliwa", 30);



	kubek2.add(substancje[0], 200);
	kubek2.add("oliwa", 100);
	kubek1.show();
	kubek2.show();

	kubek1.pour_to(kubek2, 100);
	kubek1.show();

	kubek2.show();

	kubek2.add("mleko", 500);
	kubek2.add("krew", 250);
	kubek2.add_to_percentage_mass(substancje[1], -10);
	kubek2.show();

	kubek2.pour_to(kubek1, 50);
	kubek1.show();

	kubek2.show();

	kubek3.add(substancje[1], 2000);
	kubek3.show();
	kubek3.pour_to(kubek4, 50);
	kubek3.show();
	kubek4.show();
	kubek3.add("oliwa", 1000);
	kubek3.show();

}