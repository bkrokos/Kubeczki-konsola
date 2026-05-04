#include "TCup.h"
using namespace std;

TCup::TCup(std::string name, double capacity_in_ml)
{
	this->cup_name = name;
	this->capacity_m3 = capacity_in_ml / 1e6;
}

void TCup::add(TSubstance substance, double volume_in_ml)
{
	double free_space_ml = this->get_free_space_ml();

	if (free_space_ml <= 0.0)
	{
		cout << "Blad: Kubek " << this->cup_name << " jest pelny! Nie mozna dolac plynu: " << substance.get_name() << ".\n";
		return;
	}

	if (volume_in_ml > free_space_ml)
	{
		cout << "Ostrzezenie: Brak miejsca w " << this->cup_name
			<< ". Dolano tylko " << free_space_ml << " ml zamiast "
			<< volume_in_ml << " ml plynu: " << substance.get_name() << ".\n";

		volume_in_ml = free_space_ml; 
	}

	int count = substances.size();
	bool found = false;

	for (int i = 0; i < count; i++)
	{
		if (substances[i].get_name() == substance.get_name())
		{
			volumes[i] += (volume_in_ml / 1e6);
			found = true;
			break;
		}
	}
	if (!found)
	{
		substances.push_back(substance);
		volumes.push_back(volume_in_ml / 1e6);
	}
}

void TCup::add(std::string name, double volume_in_ml)
{
	int _id = get_substance_id(name);
	if (_id >= 0)
	{
		this->add(substancje[_id], volume_in_ml);	
	}
}

int TCup::get_substance_id(string name)
{
	int count = substancje.size();
	int _id = -1;
	bool run = true;

	while (run)
	{
		_id += 1;
		string sub_name = substancje[_id].get_name();

		if (sub_name == name) run = false;

		if ((_id + 1 == count) and (run == true))
		{
			cout << "Nie znaleziono plynu o podanej nazwie: \"" << name << "\"!\n\n";
			run = false;
			_id = -1;
		}
	}
	return _id;
}

void TCup::show()
{
	cout << this->cup_name << ":\n" << endl;
	int count = substances.size();
	for (int i = 0; i < substances.size(); )
	{
		double mass = substances[i].get_ro() * volumes[i] * 1000;
		if (mass == 0)
		{
			substances.erase(substances.begin() + i);
			volumes.erase(volumes.begin() + i);
		}
		else
		{
			cout << substances[i].get_name()
				<< "; volume: " << volumes[i] * 1e6 << "ml"
				<< "; mass: " << mass << " g" << endl;
			i++;
		}
	}
	print_coe_vol();
	print_coe_mass();
	cout << endl;
}

void TCup::print_coe_vol()
{
	double total_volume = 0;
	int count = volumes.size();
	for (int i = 0; i < count; i++)
	{
		total_volume += volumes[i];
	}
	if (total_volume > 0)
	{
		cout << "\nVolume coe: ";
		for (int i = 0; i < count; i++)
		{
			cout << (volumes[i] / total_volume) * 100;
			if (i < count - 1) cout << " - ";
		}
	}

}

void TCup::print_coe_mass()
{
	double total_mass = 0;
	int count = substances.size();
	std::vector<double> partial_masses;
	for (int i = 0; i < count; i++)
	{
		double m = substances[i].get_ro() * volumes[i];
		partial_masses.push_back(m);
		total_mass += m;
	}
	if (total_mass > 0)
	{
		cout << "\nMass coe: ";
		for (int i = 0; i < count; i++)
		{
			cout << (partial_masses[i] / total_mass) * 100;
			if (i < count - 1) cout << " - ";
		}
		cout << "\n" << endl;
	}
}

void TCup::add_to_percentage_volume(std::string name, double target_percentage_volume)
{
	if (target_percentage_volume >= 100.0)
	{
		cout << "Blad: Nie mozna osiagnac 100% (lub wiecej) dolewajac plyn do mieszanki!" << endl;
		return;
	}
	if (target_percentage_volume <= 0.0)
	{
		cout << "Blad: Procent musi byc wiekszy od 0!" << endl;
		return;
	}

	double total_vol = 0;
	int count = volumes.size();
	for (int i = 0; i < count; i++)
	{
		total_vol += volumes[i];
	}

	if (total_vol == 0)
	{
		cout << "Blad: Kubek jest pusty! Niemozliwe jest wyliczenie procentu. Dolej najpierw jakikolwiek plyn." << endl;
		return;
	}

	double sub_vol = 0;
	for (int i = 0; i < count; i++)
	{
		if (substances[i].get_name() == name)
		{
			sub_vol = volumes[i];
			break;
		}
	}

	double f = target_percentage_volume / 100.0;

	double volume_to_add_m3 = (f * total_vol - sub_vol) / (1.0 - f);

	if (volume_to_add_m3 > 0)
	{
		double volume_to_add_ml = volume_to_add_m3 * 1e6;
		double free_space = this->get_free_space_ml(); 

		if (volume_to_add_ml > free_space)
		{
			cout << "Aby osiagnac " << target_percentage_volume << "% objetosci, nalezaloby dolac "
				<< volume_to_add_ml << " ml plynu: " << name
				<< ", ale brakuje miejsca w kubku!" << endl;

			this->add(name, volume_to_add_ml);
		}
		else
		{
			cout << "Aby osiagnac " << target_percentage_volume << "% objetosci, dolewam "
				<< volume_to_add_ml << " ml plynu: " << name << " do " << this->cup_name << endl;

			this->add(name, volume_to_add_ml);
		}
	}
	else
	{
		cout << "Plyn \"" << name << "\" juz stanowi " << target_percentage_volume
			<< "% (lub wiecej) objetosci kubka. Nie trzeba dolewac." << endl;
	}
}

void TCup::add_to_percentage_mass(std::string name, double target_percentage_mass)
{
	int _id = get_substance_id(name);
	if (_id < 0) return;

	double ro = substancje[_id].get_ro();

	double total_mass = 0;
	std::vector<double> partial_masses;
	int count = substances.size();
	for (int i = 0; i < count; i++)
	{
		double mass = substances[i].get_ro() * volumes[i];
		partial_masses.push_back(mass);
		total_mass += mass;
	}

	if (target_percentage_mass >= 100.0)
	{
		cout << "Blad: Nie mozna osiagnac 100% (lub wiecej) dolewajac plyn do mieszanki!" << endl;
		return;
	}
	if (target_percentage_mass <= 0.0)
	{
		cout << "Blad: Procent musi byc wiekszy od 0!" << endl;
		return;
	}

	if (total_mass == 0)
	{
		cout << "Blad: Kubek jest pusty! Niemozliwe jest wyliczenie masy. Dolej najpierw jakikolwiek plyn." << endl;
		return;
	}

	double sub_mass = 0;
	for (int i = 0; i < count; i++)
	{
		if (substances[i].get_name() == name)
		{
			sub_mass = partial_masses[i];
			break;
		}
	}

	double f = target_percentage_mass / 100.0;
	double mass_to_add = (f * total_mass - sub_mass) / (1.0 - f); 

	if (mass_to_add > 0)
	{
		double volume_to_add_ml = mass_to_add / ro * 1e6;
		double free_space = this->get_free_space_ml();

		if (volume_to_add_ml > free_space)
		{
			cout << "Aby osiagnac " << target_percentage_mass << "% masy, nalezaloby dolac "
				<< volume_to_add_ml << " ml plynu: " << name
				<< ", ale brakuje miejsca w kubku!" << endl;

			this->add(name, volume_to_add_ml);
		}
		else
		{
			cout << "Aby osiagnac " << target_percentage_mass << "% masy, dolewam "
				<< volume_to_add_ml << " ml plynu: " << name << " do " << this->cup_name << endl;

			this->add(name, volume_to_add_ml);
		}
	}
	else
	{
		cout << "Plyn \"" << name << "\" juz stanowi " << target_percentage_mass
			<< "% (lub wiecej) masy kubka. Nie trzeba dolewac." << endl;
	}
}

void TCup::add_to_percentage_volume(TSubstance substance, double target_percentage_volume)
{
	this->add_to_percentage_volume(substance.get_name(), target_percentage_volume);
}

void TCup::add_to_percentage_mass(TSubstance substance, double target_percentage_mass)
{
	this->add_to_percentage_mass(substance.get_name(), target_percentage_mass);
}

void TCup::pour_to(TCup& target_cup, double percentage)
{
	if (percentage <= 0.0 || percentage > 100.0)
	{
		cout << "Blad: Procent przelewania musi byc z przedzialu (0, 100]!" << endl;
		return;
	}

	double factor = percentage / 100.0;

	double current_vol_m3 = 0;
	for (double v : volumes) current_vol_m3 += v;

	if (current_vol_m3 <= 1e-12) 
	{
		cout << "Blad: Kubek zrodlowy " << this->cup_name << " jest pusty!\n";
		return;
	}

	double total_vol_to_move_m3 = current_vol_m3 * factor;
	double target_free_space_m3 = target_cup.get_free_space_ml() / 1e6;

	if (target_free_space_m3 <= 1e-12)
	{
		cout << "Blad: Docelowy kubek " << target_cup.get_name() << " jest calkowicie pelny!\n";
		return;
	}

	if (total_vol_to_move_m3 > target_free_space_m3)
	{
		cout << "Ostrzezenie: W kubku " << target_cup.get_name()
			<< " nie ma miejsca na " << percentage << "% mieszanki z " << this->cup_name << ".\n";

		factor = target_free_space_m3 / current_vol_m3;

		cout << "Przelewam maksymalna mozliwa ilosc, czyli " << (factor * 100.0) << "% mieszanki.\n";
	}

	int count = substances.size();
	for (int i = 0; i < count; i++)
	{
		double vol_to_move_sub_m3 = volumes[i] * factor;
		double vol_to_move_sub_ml = vol_to_move_sub_m3 * 1e6;

		target_cup.add(substances[i], vol_to_move_sub_ml);
		volumes[i] -= vol_to_move_sub_m3;
	}

	cout << "Przelano " << (factor * 100.0) << "% mieszanki z " << this->cup_name << " do " << target_cup.get_name() << "\n" << endl;
}
double TCup::get_free_space_ml()
{
	double current_vol_m3 = 0;
	for (double v : volumes)
	{
		current_vol_m3 += v;
	}

	double free_space_ml = (capacity_m3 - current_vol_m3) * 1e6;

	if (free_space_ml < 1e-6) return 0.0;
	return free_space_ml;
}