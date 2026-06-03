#include "task1.h"

using namespace std;

template<typename Comparator>
void Task1<Comparator>::input() {
    clear();
    int n;
    cout << "Enter the number of cylinders: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Cylinder " << i + 1 << ":" << endl;
        ms.insert(inputCylinderFromConsole());
    }
}

template<typename Comparator>
void Task1<Comparator>::load(const std::string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Error: file not found!");
    }
    clear();
    int count = 0;
    try {
        while (!file.eof()) {
            file >> ws;
            if (file.eof()) break;
            ms.insert(inputCylinderFromFile(file));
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

template<typename Comparator>
void Task1<Comparator>::add(const Cylinder& a) {
    ms.insert(a);
}

template<typename Comparator>
void Task1<Comparator>::removeGreater(const Cylinder& c) {
    ms.erase(ms.upper_bound(c), ms.end());
}

template<typename Comparator>
void Task1<Comparator>::findGreater(const Cylinder& c) {
    auto it = ms.upper_bound(c);
    for (auto i = it; i != ms.end(); ++i) {
        outputCylinderToConsole(*i);
    }
}

template<typename Comparator>
void Task1<Comparator>::printToConsole() {
    if (ms.empty()) {
        cout << "Container is empty!" << endl;
        return;
    }
    for (const auto& c : ms) {
        outputCylinderToConsole(c);
    }
}

template<typename Comparator>
void Task1<Comparator>::printToFile(const std::string& filename) {
    for (const auto& c : ms) {
        outputCylinderToFile(c, filename);
    }
}

template<typename Comparator>
void Task1<Comparator>::menu() {
    int choice = 0;
    while (true) {
        cout << "\n=== Task 1 (multiset) ===" << endl;
        cout << "1. Input from console" << endl;
        cout << "2. Load from file" << endl;
        cout << "3. Add element" << endl;
        cout << "4. Remove elements greater than specified" << endl;
        cout << "5. Find elements greater than specified" << endl;
        cout << "6. Print to console" << endl;
        cout << "7. Print to file" << endl;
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
        case 3:
            add(inputCylinderFromConsole());
            break;
        case 4:
            cout << "Enter threshold cylinder:" << endl;
            removeGreater(inputCylinderFromConsole());
            break;
        case 5:
            cout << "Enter threshold cylinder:" << endl;
            findGreater(inputCylinderFromConsole());
            break;
        case 6:
            printToConsole();
            break;
        case 7: {
            string filename;
            cout << "Enter filename: ";
            cin.ignore();
            getline(cin, filename);
            printToFile(filename);
            break;
        }
        case 0:
            return;
        default:
            cout << "Invalid choice!" << endl;
        }
    }
}


template class Task1<CmpByVolume>;
template class Task1<CmpByBaseArea>;