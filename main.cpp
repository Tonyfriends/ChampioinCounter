#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include <map>

using namespace std;

void load_data(map<string, vector<int> >& champion_map);
void display_data(map<string, vector<int> >);

int main() {
	map<string, vector<int> > champion_map;
	load_data(champion_map);
	cout << "FIFA World Cup Winners";
	cout << endl << endl;
	display_data(champion_map);
}

void load_data(map<string, vector<int> >& champion_map){
	ifstream inputfile("world_cup_champions.txt");

	if (inputfile) {
		// skip first line of headers
		string headers;
		getline(inputfile, headers);

		while (!inputfile.eof()){
			int year;
			inputfile >> year;
			inputfile.ignore(); // discard tab between year adn country

			string country;
			inputfile >> country;
			getline(inputfile, headers); //discard rest of line

			auto search = champion_map.find(country);
			if (search == champion_map.end()) { // key is not in map yet
				vector<int> years;
				years.push_back(year);
				champion_map[country] = years; // add vector to map for key
			} else { // key is in map
				champion_map[country].push_back(year); // add year to vector
			}
		}
		inputfile.close();
	}
}

void display_data(map<string, vector<int> > champion_map){
	cout << left << setw(16) << "Country" << setw(6) << "Wins" << setw(6) << "Years" << endl;

	cout << left << setw(16) << "-------" << setw(6) << "----" << setw(6) << "-----" << endl;

	for (pair<string, vector<int> > country_data : champion_map){
		string country = country_data.first;

		vector<int> year_list = country_data.second;

		unsigned int num_wins = year_list.size();

		cout << setw(16) << country << setw(6) << num_wins;

		for (unsigned int i = 0; i < num_wins; i++){
			cout << year_list.at(i);

			if (i != year_list.size() -1) {
				cout << ", ";
			}
		}
		cout << endl;
	}
}
