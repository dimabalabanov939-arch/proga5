#include "task1.h"
#include "task2.h"
#include "utils.h"
#include "types.h"

using namespace std;

void run1(const string& filename = "") {
    int comparatorChoice;
    cout << "Select comparator:" << endl;
    cout << "1. By volume (ascending)" << endl;
    cout << "2. By base area (descending)" << endl;
    cin >> comparatorChoice;
    if (comparatorChoice == 1) {
        Task1<CmpByVolume> task1;
        if (filename != "") task1.load(filename);
        task1.menu();
    }
    else {
        Task1<CmpByBaseArea> task1;
        if (filename != "") task1.load(filename);
        task1.menu();
    }
}

void run2(const string& filename = "") {
    Task2 task2;
    if (filename != "") task2.load(filename);
    task2.menu();
}

int main(int argc, char* argv[]) {
    bool runTask1 = false;
    bool runTask2 = false;
    string filename = "";

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--help") {
            cout << "\nUsage: lab5.exe [arguments]";
            cout << "\n  --help          display help";
            cout << "\n  --task1         run task 1";
            cout << "\n  --task2         run task 2";
            cout << "\n  --file <file>   load data from file\n";
            return 0;
        }
        else if (arg == "--task1") {
            runTask1 = true;
        }
        else if (arg == "--task2") {
            runTask2 = true;
        }
        else if (arg == "--file") {
            filename = argv[i + 1];
            i++;
        }
    }

    if (runTask1) {
        run1(filename);
        return 0;
    }
    else if (runTask2) {
        run2(filename);
        return 0;
    }

    while (true) {
        printMenu();
        int choice;
        cin >> choice;
        switch (choice) {
        case 1:
            run1();
            break;
        case 2:
            run2();
            break;
        case 0:
            return 0;
        default:
            cout << "Invalid choice!" << endl;
        }
    }
}