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
class files {
private:
    string file_name;       // Название файла
    string creation_date;   // Дата создания
    int size;               // Размер файла в байтах

public:
    // Общая переменная для всех объектов класса
    // Определяет, по какому параметру сравнивать файлы
    static int sort_type;

    // Конструктор класса
    files(string filename, string date, int file_size) {
        file_name = filename;
        creation_date = date;
        size = file_size;
    }

    // Метод вывода информации о файле
    void display() const {
        cout << "Имя файла: " << file_name << "\t";
        cout << "Дата создания: " << creation_date << "\t";
        cout << "Размер: " << size << " байт" << endl;
    }

    // Перегрузка оператора сравнения
    bool operator<(const files& other) const {

        // Сортировка по размеру от большего к меньшему
        if (sort_type == 1) {
            return size > other.size;
        }

        // Сортировка по дате от старых к новым
        if (sort_type == 2) {
            return creation_date < other.creation_date;
        }

        return false;
    }
};

// Изначально сортировка отключена
int files::sort_type = 0;


// Структура для хранения одного пункта меню
struct MenuItem {
    string name;    // Название пункта меню
    int type;       // Тип сортировки
};


// Функция поиска и извлечения данных из строки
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


// Функция создания объекта из строки
files createfiles(string description) {
    static const regex namePattern("\"[^\"]+\"");
    static const regex datePattern(R"(\d{4}\.\d{2}\.\d{2})");
    static const regex sizePattern(R"(\d+)");

    string name = takeField(description, namePattern, "Не найдено имя");
    string date = takeField(description, datePattern, "Не найдена дата");
    int size = stoi(takeField(description, sizePattern, "Не найден размер"));

    name = name.substr(1, name.size() - 2);
    return files(name, date, size);
}

// Создание и добавление объекта в вектор
void addFile(vector<files>& fileList, const string& description) {
    try {
        files obj = createfiles(description);
        fileList.push_back(obj);
    }
    catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
}


// Чтение данных из файла
vector<files> readFiles(ifstream& inputFile) {
    vector<files> fileList;
    string description;

    while (getline(inputFile, description)) {
        addFile(fileList, description);
    }

    return fileList;
}

// Создание и добавление объекта в вектор
void addFile(vector<files>& fileList, const string& description) {
    try {
        files obj = createfiles(description);
        fileList.push_back(obj);
    }
    catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
}

// Чтение данных из файла
vector<files> readFiles(ifstream& inputFile) {
    vector<files> fileList;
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


// Функция получения выбора пользователя
int getChoice() {
    int choice;
    cout << "Введите номер способа сортировки файлов: ";

    if (!(cin >> choice) || menu.count(choice) == 0) {
        cerr << "Такого пункта меню нет" << endl;
        return -1;
    }
    return menu.at(choice).type;
}


// Функция сортировки файлов
void sortFiles(vector<files>& fileList, int type) {
    files::sort_type = type;

    if (files::sort_type != 0) {
        sort(fileList.begin(), fileList.end());
    }
}

int main() {

    // Открываем файл для чтения
    ifstream inputFile("in.txt");

    // Проверяем успешность открытия файла
    if (!inputFile.is_open()) {
        cerr << "Ошибка открытия файла" << endl;
        return 1;
    }

    // Получаем вектор объектов из файла
    vector<files> fileList = readFiles(inputFile);

    // Закрываем входной файл
    inputFile.close();


    // Создаём меню выбора сортировки
    // Ключ - номер пункта меню
    // Значение - название и тип сортировки
    map<int, MenuItem> menu = {
        {1, {"По размеру файла", 1}},
        {2, {"По дате создания", 2}},
        {3, {"Без сортировки", 0}}
    };

    cout << "Выберите метод сортировки:" << endl;

    // Выводим все пункты меню
    for (const auto& item : menu) {
        cout << item.first << ") "
             << item.second.name << endl;
    }

    // Ввод выбора пользователя
    int choice;

    cout << "Введите номер способа сортировки файлов: ";

    // Проверяем, что введено число и такой пункт существует
    if (!(cin >> choice) || menu.count(choice) == 0) {
        cerr << "Такого пункта меню нет" << endl;
        return 1;
    }

    // Устанавливаем выбранный тип сортировки
    files::sort_type = menu.at(choice).type;

    // Если выбрана сортировка, сортируем вектор
    if (files::sort_type != 0) {
        sort(fileList.begin(), fileList.end());
    }

    // Выводим все объекты на экран
    for (const auto& file : fileList) {
        file.display();
    }

    return 0;
}