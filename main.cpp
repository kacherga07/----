#include "FileReader.h"
#include "Menu.h"
#include "Tests.h"
#include <iostream>
using namespace std;

// Данные пользователя читаются только после самопроверки.
void run() {
    vector<File> files = FileReader::load("in.txt", cerr);
    cout << "Принято записей: " << files.size() << endl;
    Menu menu;
    menu.show(cout);
    File::sortFiles(files, menu.getChoice(cin));
    printFiles(files, cout);
}

int main() {
    try {
        if (tests::runTests() != 0) return 1;
        run();
    } catch (const exception& error) {
        cerr << error.what() << endl;
        return 1;
    }
    return 0;
}
