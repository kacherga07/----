#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <regex>
#include <map>
#include <stdexcept>

using namespace std;

// Класс для хранения информации о файле
class File {
private:
    string fileName;       // Название файла
    string creationDate;   // Дата создания
    int size;               // Размер файла в байтах

public:
    // Общая переменная для всех объектов класса
    // Определяет, по какому параметру сравнивать файлы
    static int sortType;

    // Конструктор класса
    File(string filename, string date, int file_size) {
        fileName = filename;
        creationDate = date;
        size = file_size;
    }

    // Метод вывода информации о файле
    void display() const {
        cout << "Имя файла: " << fileName << "\t";
        cout << "Дата создания: " << creationDate << "\t";
        cout << "Размер: " << size << " байт" << endl;
    }

    // Сравнение объектов по выбранному параметру
    bool operator<(const File& other) const {
        if (sortType == 1) {
            return size > other.size;
        }
        if (sortType == 2) {
            return creationDate < other.creationDate;
        }
        return false;
    }
};

// Изначально сортировка отключена
int File::sortType = 0;


// Структура для хранения одного пункта меню
struct MenuItem {
    string name;    // Название пункта меню
    int type;       // Тип сортировки
};

// Извлечение свойства из строки
string takeField(string& description, const regex& pattern,
                 const string& error) {
    smatch result;
    if (!regex_search(description, result, pattern)) {
        throw runtime_error(error);
    }
    string field = result.str();
    description = regex_replace(description, pattern, " ");
    return field;
}

// Создание объекта из строки
File createFile(string description) {
    static const regex namePattern("\"[^\"]+\"");
    static const regex datePattern(R"(\d{4}\.\d{2}\.\d{2})");
    static const regex sizePattern(R"(\d+)");
    string name = takeField(description, namePattern, "Не найдено имя");
    string date = takeField(description, datePattern, "Не найдена дата");
    int size = stoi(takeField(description, sizePattern, "Не найден размер"));
    name = name.substr(1, name.size() - 2);
    return File(name, date, size);
}

// Создание и добавление объекта в вектор
void addFile(vector<File>& fileList, const string& description) {
    try {
        File obj = createFile(description);
        fileList.push_back(obj);
    }
    catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
}


// Чтение данных из файла
vector<File> readFile(ifstream& inputFile) {
    vector<File> fileList;
    string description;

    while (getline(inputFile, description)) {
        addFile(fileList, description);
    }

    return fileList;
}

// Создание и добавление объекта в вектор
void addFile(vector<File>& fileList, const string& description) {
    try {
        File obj = createFile(description);
        fileList.push_back(obj);
    }
    catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
}

// Чтение данных из файла
vector<File> readFile(ifstream& inputFile) {
    vector<File> fileList;
    string description;

    while (getline(inputFile, description)) {
        addFile(fileList, description);
    }

    return fileList;
}

// Меню выбора сортировки
const map<int, MenuItem> menu = {
    {1, {"По размеру файла", 1}},
    {2, {"По дате создания", 2}},
    {3, {"Без сортировки", 0}}
};


// Функция вывода меню
void showMenu() {
    cout << "Выберите метод сортировки:" << endl;

    for (const auto& item : menu) {
        cout << item.first << ") " << item.second.name << endl;
    }
}


// Получение и проверка выбора пользователя
int getChoice() {
    int choice;
    cout << "Введите номер способа сортировки файлов: ";
    if (!(cin >> choice) || menu.count(choice) == 0) {
        throw runtime_error("Такого пункта меню нет");
    }
    return menu.at(choice).type;
}


// Функция сортировки файлов
void sortFile(vector<File>& fileList, int type) {
    File::sortType = type;

    if (File::sortType != 0) {
        sort(fileList.begin(), fileList.end());
    }
}

// Открытие файла и загрузка данных
vector<File> loadFile() {
    ifstream inputFile("in.txt");
    if (!inputFile.is_open()) {
        throw runtime_error("Ошибка открытия файла");
    }
    vector<File> fileList = readFile(inputFile);
    inputFile.close();
    return fileList;
}


// Вывод всех объектов на экран
void printFile(const vector<File>& fileList) {
    for (const auto& file : fileList) {
        file.display();
    }
}


// Основная последовательность действий программы
void run() {
    vector<File> fileList = loadFile();
    showMenu();
    int type = getChoice();
    sortFile(fileList, type);
    printFile(fileList);
}

int main() {
    try {
        run();
    }
    catch (const exception& e) {
        cerr << e.what() << endl;
        return 1;
    }
    return 0;
}