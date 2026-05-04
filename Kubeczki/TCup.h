#pragma once
#include <iostream>
#include <vector>
#include "TSubstance.h"

class TCup
{
	std::vector<TSubstance> substances;
	std::vector<double> volumes;
	std::string cup_name;
	double capacity_m3;

public:
	TCup(std::string name = "Nieznany", double capacity_in_ml = 500.0);
	void add(TSubstance substance, double volume_in_ml);
	void add(std::string name, double volume_in_ml);
	void show();
	void add_to_percentage_volume(std::string name, double target_percentage_volume);
	void add_to_percentage_mass(std::string name, double target_percentage_mass);
	void add_to_percentage_volume(TSubstance substance, double target_percentage_volume);
	void add_to_percentage_mass(TSubstance substance, double target_percentage_mass);
	void pour_to(TCup& target_cup, double percentage);
	std::string get_name() { return cup_name;}

	double get_free_space_ml();
	double get_capacity_m3() { return capacity_m3; }

private:
	void print_coe_vol();
	void print_coe_mass();
	int get_substance_id(std::string name);
};
