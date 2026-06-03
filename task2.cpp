#include "task2.h"

using namespace std;

void Task2::input() {
    clear();
    int n;
    cout << "Enter the number of components: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Enter component key: ";
        int key;
        cin >> key;
        cout << "Component " << i + 1 << ":" << endl;
        append(key, inputComponentFromConsole());
    }
}

void Task2::load(const std::string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Error: file not found!");
    }
    clear();
    int count = 0;
    int key;
    try {
        while (!file.eof()) {
            file >> ws;
            if (file.eof()) break;
            if (!(file >> key)) {
                throw invalid_argument("Error: invalid key format!");
            }
            file.ignore(1000, '\n');
            components.insert({ key, inputComponentFromFile(file) });
            count++;
        }
    }
    catch (const invalid_argument& e) {
        throw runtime_error(string("Error in file at record ") +
            to_string(count + 1) + ": " + e.what());
    }
    if (count == 0) {
        throw runtime_error("Error: file is empty!");
    }
}

void Task2::append(int key, const Component& a) {
    components.insert({ key, a });
}

void Task2::erase(int key) {
    components.erase(key);
}

void Task2::find(int key) {
    auto it = components.find(key);
    if (it != components.end()) {
        cout << "\nComponent found: ";
        outputComponentToConsole(it->second);
    }
    else {
        cout << "\nComponent not found!" << endl;
    }
}

void Task2::print() {
    if (components.empty()) {
        cout << "Container is empty!" << endl;
        return;
    }
    for (const auto& pair : components) {
        cout << "Key: " << pair.first << " ";
        outputComponentToConsole(pair.second);
    }
}

void Task2::saveToFile(const std::string& filename) {
    ofstream file(filename, ios::app);
    if (!file.is_open()) {
        throw runtime_error("Error: failed to open file!");
    }
    for (const auto& pair : components) {
        file << pair.first << " " << pair.second.name << " "
            << pair.second.category << " " << pair.second.price << endl;
    }
}

void Task2::menu() {
    int choice = 0;
    while (true) {
        cout << "\n=== Task 2 (map) ===" << endl;
        cout << "1. Input from console" << endl;
        cout << "2. Load from file" << endl;
        cout << "3. Add element" << endl;
        cout << "4. Remove element by key" << endl;
        cout << "5. Find element by key" << endl;
        cout << "6. Print to console" << endl;
        cout << "7. Save to file" << endl;
        cout << "0. Back" << endl;
        cout << "Your choice: ";
        choice = safeInputInt();
        switch (choice) {
        case 1:
            input();
            break;
        case 2: {
            string filename;
            cout << "Enter filename: ";
            cin.ignore();
            getline(cin, filename);
            load(filename);
            break;
        }
        case 3: {
            int key;
            cout << "Enter key: ";
            cin >> key;
            append(key, inputComponentFromConsole());
            break;
        }
        case 4: {
            int key;
            cout << "Enter key: ";
            cin >> key;
            erase(key);
            break;
        }
        case 5: {
            int key;
            cout << "Enter key: ";
            cin >> key;
            find(key);
            break;
        }
        case 6:
            print();
            break;
        case 7: {
            string filename;
            cout << "Enter filename: ";
            cin.ignore();
            getline(cin, filename);
            saveToFile(filename);
            break;
        }
        case 0:
            return;
        default:
            cout << "Invalid choice!" << endl;
        }
    }
}