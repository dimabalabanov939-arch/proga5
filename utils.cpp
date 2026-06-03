#include "utils.h"

const double PI = 3.14159265358979;

using namespace std;

void printMenu() {
	cout << "\n1) Task 1";
	cout << "\n2) Task 2";
	cout << "\n0) Exit";
	cout << "\nSelect option: ";
}

double getVolume(const Cylinder& a) { return PI * a.radius * a.radius * a.height; }
double getArea(const Cylinder& a) { return PI * a.radius * a.radius; }

int safeInputInt() {
	int value;
	while (true) {
		cin >> value;
		if (cin.fail()) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Error: please enter a number!" << endl;
		}
		else {
			return value;
		}
	}
}

double safeInputDouble(const std::string& prompt) {
	double value;
	while (true) {
		cout << prompt;
		cin >> value;
		if (cin.fail() || cin.peek() != '\n') {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Error: please enter a valid number!" << endl;
		}
		else {
			return value;
		}
	}
}

Cylinder inputCylinderFromConsole() {
	Cylinder a;
	do {
		a.radius = safeInputDouble("Enter radius: ");
		if (a.radius <= 0) cout << "Error: radius must be greater than zero!" << endl;
	} while (a.radius <= 0);

	do {
		a.height = safeInputDouble("Enter height: ");
		if (a.height <= 0) cout << "Error: height must be greater than zero!" << endl;
	} while (a.height <= 0);

	return a;
}

Cylinder inputCylinderFromFile(ifstream& file) {
	Cylinder a;
	if (!(file >> a.radius >> a.height)) {
		throw invalid_argument("Error: invalid data format in file!");
	}
	file.ignore(1000, '\n');
	if (a.radius <= 0 || a.height <= 0) {
		throw invalid_argument("Error: radius and height must be greater than zero!");
	}
	return a;
}

Component inputComponentFromConsole() {
	Component a;

	cin.ignore(1000, '\n'); // очищаем буфер перед getline

	do {
		cout << "Enter name: ";
		getline(cin, a.name);
		if (a.name.empty()) cout << "Error: name cannot be empty!" << endl;
	} while (a.name.empty());

	do {
		cout << "Enter category: ";
		getline(cin, a.category);
		if (a.category.empty()) cout << "Error: category cannot be empty!" << endl;
	} while (a.category.empty());

	do {
		a.price = safeInputDouble("Enter price: ");
		if (a.price <= 0) cout << "Error: price must be greater than zero!" << endl;
	} while (a.price <= 0);

	return a;
}

Component inputComponentFromFile(ifstream& file) {
	Component a;
	if (!getline(file, a.name) || a.name.empty()) {
		throw invalid_argument("Error: invalid name in file!");
	}
	if (!getline(file, a.category) || a.category.empty()) {
		throw invalid_argument("Error: invalid category in file!");
	}
	if (!(file >> a.price)) {
		throw invalid_argument("Error: invalid price in file!");
	}
	file.ignore(1000, '\n');
	if (a.price <= 0) {
		throw invalid_argument("Error: price must be greater than zero!");
	}
	return a;
}

void outputCylinderToConsole(const Cylinder& a) {
	cout << "radius: " << a.radius << " height: " << a.height << " volume: " << getVolume(a) << " base area: " << getArea(a) << endl;
}

void outputCylinderToFile(const Cylinder& a, const std::string& filename) {
	ofstream file(filename, ios::app);
	if (!file.is_open()) {
		throw runtime_error("Error: failed to open file!");
	}
	file << "radius: " << a.radius << " height: " << a.height
		<< " volume: " << getVolume(a) << " base area: " << getArea(a) << endl;
}

void outputComponentToConsole(const Component& a) {
	cout << "Name: " << a.name << " Category: " << a.category << " Price: " << a.price << endl;
}

void outputComponentToFile(const Component& a, const std::string& filename) {
	ofstream file(filename, ios::app);
	if (!file.is_open()) {
		throw runtime_error("Error: failed to open file!");
	}
	file << "Name: " << a.name << " Category: " << a.category << " Price: " << a.price << endl;
}

