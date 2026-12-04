// AirportSearchEngine.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <cmath>
#include "Airport.h"

using namespace std;

	// display airport details 
	void Airport::print() const {
		cout << "\n";
		cout << "Ident:" << ident
			<< "   Type: " << type
			<< "   Name: " << name
			<< "   ElevationFt: " << elevation_ft
			<< "   Continent: " << continent
			<< "   IsoCountry: " << iso_country
			<< "   IsoRegion: " << iso_region
			<< "   Municipality: " << municipality
			<< "   ICAO Code: " << icao_code
			<< "   IATA Code: " << iata_code
			<< "   GPS Code: " << gps_code
			<< "   Local Code:" << local_code
			<< "   Coordinates: " << coordinates
			<< endl;
	}

// function declaration 
void LoadAirports(vector<Airport>& airports);
void searchByCountryCode(const vector<Airport>& airports);
void searchByPartialName(const vector<Airport>& airports);
void searchByIATACode(const vector<Airport>& airports);
void countByType(const vector<Airport>& airports);
void addAirport(vector<Airport>& airports);
void saveAirports(const vector<Airport>& airports);
void sortByName(vector<Airport>& airports);
void sortByCountry(vector<Airport>& airports);
void sortByType(vector<Airport>& airports);
void sortByLatitude(vector<Airport>& airports);
void sortByElevation(vector<Airport>& airports);
void displayHighandLowElevation(const vector<Airport>& airports);
void missingIATACode(const vector<Airport>& airports);
void groupByMunicipality(const vector<Airport>& airports);
void CalculateDistance(const vector<Airport>& airports);
void findNearestAirport(const vector<Airport>& airports);
void findAirportsWithinRadius(const vector<Airport>& airports);

int main()
{
	vector<Airport> airports;
	// Load csv data 
	LoadAirports(airports);

	int choice = 0;

	do {
		cout << "\n====== Nottingham SkyRoute Explorer ======\n";
		cout << "1. Search airports by country\n";
		cout << "2. Search airports by name\n";
		cout << "3. Search airports by IATA code\n";
		cout << "4. Count airports by type\n";
		cout << "5. Add a new airport record\n";
		cout << "6. Save changes\n";
		cout << "7. Advanced Options\n";
		cout << "8. Exit\n";

		cout << "\nEnter a menu option: ";
		cin >> choice;

		// Handle invalid user input 
		if (cin.fail()) {
			cout << "Invalid input! Please enter a number.\n";
			cin.clear();
			cin.ignore(1000, '\n');
			continue;
		}
		cin.ignore();

		switch (choice) {

		case 1: searchByCountryCode(airports); break;
		case 2: searchByPartialName(airports); break;
		case 3: searchByIATACode(airports); break;
		case 4: countByType(airports); break;
		case 5: addAirport(airports); break;
		case 6: saveAirports(airports); break;
		case 7: {
			int secondchoice = 0;
			do {
				cout << "\n===== Advanced Options =====\n";
				cout << "1. Sort airports by name\n";
				cout << "2. Sort airports by country\n";
				cout << "3. Sort airports by type\n";
				cout << "4. Sort airports by latitude\n";
				cout << "5. Sort airports by elevation\n";
				cout << "6. Display Highest and Lowest Elevation Airports\n";
				cout << "7. Airports with missing IATA Codes\n";
				cout << "8. Group airports by municipality\n";
				cout << "9. Calculate distance between airports.\n";
				cout << "10. Find Nearest airport\n";
				cout << "11. List airports within radius\n";
				cout << "12. Back\n";

				cout << "\nEnter a menu option:";
				cin >> secondchoice;

				if (cin.fail()) {
					cout << "Invalid input! Please enter a number.\n";
					cin.clear();
					cin.ignore(1000, '\n');
					continue;
				}
				cin.ignore();

				switch (secondchoice) {
				case 1: sortByName(airports); break;
				case 2: sortByCountry(airports); break;
				case 3: sortByType(airports); break;
				case 4: sortByLatitude(airports); break;
				case 5: sortByElevation(airports); break;
				case 6: displayHighandLowElevation(airports); break;
				case 7: missingIATACode(airports); break;
				case 8: groupByMunicipality(airports); break;
				case 9: CalculateDistance(airports); break;
				case 10: findNearestAirport(airports); break;
				case 11: findAirportsWithinRadius(airports); break;
				case 12: break;
				default: cout << "Invalid option\n";

				}
			} while (secondchoice != 12);
			break;
		}

		case 8:cout << "\nExiting program"; break;
		default: cout << "\nInvalid option.";
		}

	} while (choice != 8);

	return 0;
}

		
	
// Load csv file 
void LoadAirports(vector<Airport>& airports) {
	ifstream file("airports.csv"); // opens csv files
	string line;

	// Checks if csv fle is opened 
	if (!file.is_open()) {
		cout << "ERROR: Could not find airports.csv! " << endl;
		return;
	}

	getline(file, line); // Skip csv headers

	while (getline(file, line)) {
		stringstream ss(line);
		Airport a;
		string temp;
		
		try { // splits the csv row 
			getline(ss, a.ident, ','); 
			getline(ss, a.type, ',');
			getline(ss, a.name, ',');
			getline(ss, temp, ','); 
			if (temp.empty())
				a.elevation_ft = 0;
			else
				a.elevation_ft = stoi(temp);
			getline(ss, a.continent, ',');
			getline(ss, a.iso_country, ',');
			getline(ss, a.iso_region, ',');
			getline(ss, a.municipality, ',');
			getline(ss, a.icao_code, ',');
			getline(ss, a.iata_code, ',');
			getline(ss, a.gps_code, ',');
			getline(ss, a.local_code, ',');
			getline(ss, a.coordinates);

			airports.push_back(a);
		}
		catch (...) { // skip malformed rows
			//cout << "Skip invalid rows" << endl;
		}
	}

	file.close();
	cout << "Csv file Successfully loaded " << airports.size() << endl;
}

//Function search by Airport country code 
void searchByCountryCode(const vector<Airport>& airports) {
	string country;
	cout << "\nEnter Country code: ";
	getline(cin, country);

	//Loops through all airports in the vector
	for (int i = 0; i < airports.size(); i++) {
		// Checks if airports country code matches user input
		if (airports[i].iso_country == country) {
			airports[i].print();
		}
	}
}

// Function search Airports by partial name 
void searchByPartialName(const vector<Airport>& airports) {
	string name;
	cout << "\nEnter Airports full name or Partial name: ";
	getline(cin, name);

	for (int i = 0; i < airports.size(); i++) {
		//Check if airport name contains text
		if (airports[i].name.find(name) != string::npos) {
			airports[i].print();
		}
	}
}

// Function search Airports by IATA code
void searchByIATACode(const vector<Airport>& airports) {
	string iata;
	cout << "\nEnter IATA Code: ";
	getline(cin, iata);

	//https://bitsanddragons.wordpress.com/2021/06/04/c-check-if-an-entry-exist-in-a-file/
	// Boolean flag to check if IATA Code exists 
	bool is_there = false;

	for (int i = 0; i < airports.size(); i++) {
		if (airports[i].iata_code == iata) {
			airports[i].print();
			is_there = true;
		}
	}
	if (!is_there) {
		cout << "\nNo airport with that IATA Code exist.\n";
	}
}

// Displaying airport counts by type  
void countByType(const vector<Airport>& airports) {

	vector<string> types;
	// store counts for each airport type 
	vector<int> counts;

	for (int i = 0; i < airports.size(); i++) {
		bool found = false;

		for (int j = 0; j < types.size(); j++) {
			if (airports[i].type == types[j]) {
				counts[j]++; //increase count 
				found = true;
			}
		}
		// if type not found add new type 
		if (!found) {
			types.push_back(airports[i].type);
			counts.push_back(1);
		}
	}
	// displays results 
	cout << "\nAirport count by type:\n";
	for (int i = 0; i < types.size(); i++) {
		cout << types[i] << ": " << counts[i] << endl;
	}
}

// Add a new airport 
void addAirport(vector<Airport>& airports) {
	Airport a;

	cout << "\nEnter airport ident: "; getline(cin, a.ident);
	cout << "\nEnter airport type: "; getline(cin, a.type);
	cout << "\nEnter airport name: "; getline(cin, a.name);

	cout << "\nEnter airport Elevation_ft: ";
	cin >> a.elevation_ft;

	// Check for invalid user input 
	//https://www.geeksforgeeks.org/cpp/how-to-handle-wrong-data-type-input-in-cpp/
	if (cin.fail()) {
		cout << "Invalid input airport not added! Enter an integer."
			<< endl;
		// Clear failbit and ignore the remaining 
		cin.clear();
		cin.ignore(1000, '\n');
		return;
	}
	cin.ignore();
		
	cout << "\nEnter airport continent:  "; getline(cin, a.continent);
	cout << "\nEnter airport iso_country: "; getline(cin, a.iso_country);
	cout << "\nEnter airport iso_region: "; getline(cin, a.iso_region);
	cout << "\nEnter airport Municipality: "; getline(cin, a.municipality);
	cout << "\nEnter airport icao_code:  "; getline(cin, a.icao_code);
	cout << "\nEnter airport iata_code: "; getline(cin, a.iata_code);
	cout << "\nEnter airport gps_code: "; getline(cin, a.gps_code);
	cout << "\nEnter airport local_code: "; getline(cin, a.local_code);
	cout << "\nEnter airport coordinates: "; getline(cin, a.coordinates);

	// Add to the vector 
	airports.push_back(a);

	cout << "\nAirport added successfully\n";
}

// Save all airports to CSV file
void saveAirports(const vector<Airport>& airports) {
	// Creates a file to write to a csv 
	ofstream file("airports_updated.csv");

	// Check if file is opened
	if (!file.is_open()) {
		cout << "\nError: Could not open";
		return;
	}
	
	// Writes CSV headers
	file << "ident,type,name,elevation_ft,continent,iso_country,"
		 <<"\niso_region,municipality,icao_code,iata_code,gps_code,local_code,coordinates";

	// Loops through all airport in the vector
	for (int i = 0; i < airports.size(); i++) {
		// Writes airport data in CSV format
		file << airports[i].ident << ","
			<< airports[i].type << ","
			<< airports[i].name << ","
			<< airports[i].elevation_ft << ","
			<< airports[i].continent << ","
			<< airports[i].iso_country << ","
			<< airports[i].iso_region << ","
			<< airports[i].municipality << ","
			<< airports[i].icao_code << ","
			<< airports[i].iata_code << ","
			<< airports[i].gps_code << ","
			<< airports[i].local_code << ","
			<< airports[i].coordinates << "\n";
	}

	file.close();
	cout << "\nAirports saved sucessfully to airports_updated.csv\n";
}

// Sort airports by name 
void sortByName(vector<Airport>& airports) {
	sort(airports.begin(), airports.end(), [](const Airport& a, const Airport& b) {
		// Compares airport names alphabetically 
		return a.name < b.name;
		});

	// Display first 10 sorted airports 
	for (int i = 0; i < 10 && i < airports.size(); i++) {
		airports[i].print();
	}
	cout << "\nAirports sorted by name sucessfully!";
}

// Sort airports by country
void sortByCountry(vector<Airport>& airports) {
	sort(airports.begin(), airports.end(), [](const Airport& a, const Airport& b) {
		return a.iso_country < b.iso_country;
		});

	for (int i = 0; i < 10 && i < airports.size(); i++) {
		airports[i].print();
	}
	cout << "\nAirports sorted by country sucessfully!";
}

// Sort airports by type 
void sortByType(vector<Airport>& airports) {
	sort(airports.begin(), airports.end(), [](const Airport& a, const Airport& b) {
		return a.type < b.type;
		});

	for (int i = 0; i < 10 && i < airports.size(); i++) {
		airports[i].print();
	}
	cout << "\nAirports sorted by type sucessfully!";
}

// Extract latitude from coordinate string 
double getLatitude(const string& coord) {
	
	//check if coorsinate string is empty 
	if (coord.empty())
		return 0;

	stringstream ss(coord);
	string latitude;
	// get first value 
	getline(ss, latitude, ',');

	// remove unwanted characters 
	// https://shinyu.org/en/cpp/strings/removing-quotes-from-a-string/
	latitude .erase(std::remove(latitude.begin(), latitude.end(), '\"'), latitude.end());

	// error handling using try/catch
	if (latitude.empty())
		return 0;
	try {
		return stold(latitude); // convert to long double 
	}
	catch (...) {
		return 0; 
	}
	
}
// sort airports by latitude 
void sortByLatitude(vector<Airport>& airports) {
	sort(airports.begin(), airports.end(), [](const Airport& a, const Airport& b) {
		// sorting in ascending order 
		return getLatitude(a.coordinates) < getLatitude(b.coordinates);
	});

	for (int i = 0; i < 10 && i < airports.size(); i++) {
		cout << "\n";
		cout << "Ident: " << airports[i].ident
			<< "  Name: " << airports[i].name
			<< "  Latitude: " << getLatitude(airports[i].coordinates)
			<< endl;
	}
	cout << "\nAirports sorted by latitude successfully!";
}

// sort airports by elevation
void sortByElevation(vector<Airport>& airports) {
	sort(airports.begin(), airports.end(), [](const Airport& a, const Airport& b) {
		// sort elevation in descending order
		return a.elevation_ft > b.elevation_ft;
	});

	for (int i = 0; i < 10 && i < airports.size(); i++) {
		airports[i].print();
	}
	cout << "\nAirports sorted by elevation sucessfully!";
}

// Highest and Lowest elevation airports 
void displayHighandLowElevation(const vector<Airport>& airports) {
	if (airports.empty())
		return;
	
	Airport highest = airports[0];
	Airport lowest = airports[0];

	// Loop through airports in vector 
	for (const Airport& a : airports) {
		if (a.elevation_ft > highest.elevation_ft)
			highest = a;
		if (a.elevation_ft < lowest.elevation_ft)
			lowest = a;
	}
	// display elevation
	cout << "\nHigh Elevation Airport \n";
	highest.print();
	cout << "\nLowest Elevation Airport \n";
	lowest.print();
}

// Airports with missing IATA codes 
void missingIATACode(const vector<Airport>& airports) {
	cout << "\nAirports with missing IATA codes:\n";

	int count = 0; 

	for (const Airport& a : airports) {
		if (a.iata_code.empty()) {
			a.print();
			count++;
		}
	}
	cout << "\nTotal airports with missing IATA Code: " << count << endl;
}

// Grouping airports by municipality 
void groupByMunicipality(const vector<Airport>& airports) {
	vector<string> city; // store airport municipality names 
	// store airport count for each municpality
	vector<int> count; 

	for (const Airport& a : airports) {
		bool found = false;

		for (int i = 0; i < city.size(); i++) {
			if (city[i] == a.municipality) {
				count[i]++;
				found = true;
				break;
			}
		}
		if (!found) {
			city.push_back(a.municipality);
			count.push_back(1);
		}
	}
	cout << "\nAirport records grouped by municipality:\n";

	for (int i = 0; i < city.size(); i++) {
		cout << city[i] << ":" << count[i] << endl;
	}
}

// https://lindevs.com/code-snippets/convert-degrees-to-radians-using-cpp
//Convert degrees to radians
double degreetoRadians(double degree) {
	double PI = 3.14159265359;
	return degree * PI / 180;

}
 // Haversine formula to find distance between two points on a sphere - GeeksforGeeks
 // Havesine formula to calculate distance 
double haversineFormula(double lat1, double lon1, double lat2, double lon2) {
	// Calculates difference in longitude and latitude and convert to radians 
	double degreeLat = degreetoRadians(lat2 - lat1);
	double degreeLong = degreetoRadians(lon2 - lon1);

	//Convert latitude to radians 
	lat1 = degreetoRadians(lat1);
	lat2 = degreetoRadians(lat2);

	//Using the havesine formula 
	double a = sin(degreeLat / 2) * sin(degreeLat / 2) +
		cos(lat1) * cos(lat2) * sin(degreeLong / 2) * sin(degreeLong / 2); 

	// Calculate central angle 
	double c = 2 * asin(sqrt(a));
	double radians = 6371;
	return radians  * c;
	
}

// Parsing the coordinates 
void splitCoordinates(const string& coord, double& lat, double& lon) {
		lat = 0;
		lon = 0;

		if (coord.empty())
			return;

	stringstream ss(coord);
	string latStr, lonStr;

	getline(ss, latStr, ',');
	getline(ss, lonStr, ',');

	//remove quotes and backslash
	latStr.erase(std::remove(latStr.begin(), latStr.end(), '\"'), latStr.end());
	lonStr.erase(std::remove(lonStr.begin(), lonStr.end(), '\"'), lonStr.end());

	// handle exceptions safely 
	try {
		lat = stold(latStr);
	}
	catch (...) {
		lat = 0;
	}
	
	try {
		lon = stold(lonStr);
	}
	catch (...) {
		lon = 0;
	}
}

// Calculate distance between aiports 
void CalculateDistance(const vector<Airport>& airports) {
	string gpscode1, gpscode2;

	//Ask user for airport gps_code
	cout << "\nEnter the first airport GPS code:";
	getline(cin, gpscode1);
	cout << "\nEnter the second airport GPS code:";
	getline(cin, gpscode2);

	//store airports 
	Airport a1, a2; 
	// boolean flag check if both airports are found 
	bool found1 = false;
	bool found2 = false;

	for (const Airport& a : airports) {
		if (a.gps_code == gpscode1) {
			a1 = a;
			found1 = true;
		}
		if (a.gps_code == gpscode2) {
			a2 = a;
			found2 = true;
		}
	}
	if (!found1 || !found2) {
		cout << "\nAirports not found!";
		return;
	}
	double lat1, lon1, lat2, lon2;

	//Extract values from coordinate string 
	splitCoordinates(a1.coordinates, lat1, lon1);
	splitCoordinates(a2.coordinates, lat2, lon2);

	// calculates distance using haversine formula 
	double distance = haversineFormula(lat1, lon1, lat2, lon2);

	cout << "\nDistance between airports: " << distance << "km\n";
}

//Find nearest airport to a given location 
//https://www.codewithc.com/c-nearest-neighbor-implementing-efficient-search-algorithms/
void findNearestAirport(const vector<Airport>& airports) {
	double userLat, userLon;

	//Ask user to enter given location
	cout << "\nEnter Latitude:";
	cin >> userLat;
	cout << "\nEnter Longitude:";
	cin >> userLon;

	// store nearest airport 
	Airport nearest;
	// let distance be a very large number 
	double minDistance = 1e9;

	for (const Airport& a : airports) {
		double lat, lon;
		splitCoordinates(a.coordinates, lat, lon);
		double distance = haversineFormula(userLat, userLon, lat, lon);

		if (distance < minDistance) {
			minDistance = distance;
			nearest = a;
		}
	}
	cout << "\nNearest Airport to ( " << userLat << "," << userLon << ")" << " is "; 
	nearest.print();
}

//List airports within a given radius 
void findAirportsWithinRadius(const vector<Airport>& airports) {
	double userLat, userLon, radius;

	cout << "\nEnter Latitude:";
	cin >> userLat;
	cout << "\nEnter Longitude:";
	cin >> userLon;
	cout << "\nEnter Radius (Km): ";
	cin >> radius;

	bool found = false;

	for (const Airport& a : airports) {
		if (a.coordinates.empty())
			continue;
		double lat, lon;

		splitCoordinates(a.coordinates, lat, lon);

		double distance = haversineFormula(userLat, userLon, lat, lon);

		// check if airport distance is within radius 
		if (distance <= radius) {
			a.print();
			cout << "Distance: " << distance << "Km\n\n";
			found = true;
		}

	}
	if (!found) {
		cout << "\nNo airports found within this radius\n";
	}
}

