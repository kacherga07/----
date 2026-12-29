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


// Функция создания объекта из строки
files createfiles(string description) {

    string filename;
    string date;
    int size = 0;

    // Регулярные выражения для поиска данных
    regex namePattern("\"[^\"]+\"");
    regex datePattern(R"(\d{4}\.\d{2}\.\d{2})");
    regex sizePattern(R"(\d+)");

    // Переменная для хранения результата поиска
    smatch result;

    // Поиск названия файла
    if (regex_search(description, result, namePattern)) {

        // Сохраняем найденное название
        filename = result.str();

        // Удаляем найденное название из исходной строки
        description = regex_replace(description, namePattern, " ");
    }
    else {
        throw runtime_error("Не найдено название файла");
    }

    // Поиск даты создания файла
    if (regex_search(description, result, datePattern)) {

        // Сохраняем найденную дату
        date = result.str();

        // Удаляем дату из исходной строки
        description = regex_replace(description, datePattern, " ");
    }
    else {
        throw runtime_error("Не найдена дата создания");
    }

    // Поиск размера файла
    if (regex_search(description, result, sizePattern)) {

        // Преобразуем найденную строку в целое число
        size = stoi(result.str());
    }
    else {
        throw runtime_error("Не найден размер файла");
    }

    // Создаём и возвращаем объект класса files
    return files(filename, date, size);
}


int main() {

    // Открываем файл для чтения
    ifstream inputFile("in.txt");

    // Проверяем успешность открытия файла
    if (!inputFile.is_open()) {
        cerr << "Ошибка открытия файла" << endl;
        return 1;
    }

    // Вектор для хранения объектов класса files
    vector<files> fileList;

    // Переменная для хранения прочитанной строки
    string description;

    // Построчно читаем входной файл
    while (getline(inputFile, description)) {

        try {
            // Создаём объект из строки
            files obj = createfiles(description);

            // Добавляем объект в вектор
            fileList.push_back(obj);
        }

        catch (const exception& e) {
            // Выводим сообщение об ошибке
            cerr << "Ошибка: " << e.what() << endl;
        }
    }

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