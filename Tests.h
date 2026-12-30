#pragma once
#include "FileReader.h"
#include "Menu.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <regex>

// Тесты работают со строковыми потоками и не меняют in.txt.
namespace tests {
using namespace std;
inline int total = 0, failed = 0;

inline void check(bool ok, const string& name) {
    ++total;
    if (!ok) ++failed;
    if (!ok) cerr << "[FAIL] " << name << '\n';
}

inline void badLine(const string& line) {
    try {
        FileParser::createFile(line);
        check(false, "Принята ошибочная строка " + line);
    } catch (const invalid_argument& error) {
        check(true, "Отклонено " + line + " — " + error.what());
    }
}

inline void testParser() {
    vector<string> parts = {"\"File 123.txt\"", "2024.02.29", "0"};
    sort(parts.begin(), parts.end());
    do {
        string line = "File   " + parts[0] + "  " + parts[1] + " " + parts[2];
        File f = FileParser::createFile(line);
        check(f.getName() == "File 123.txt" && f.getSize() == 0 &&
              f.getDate() == "2024.02.29", line);
    } while (next_permutation(parts.begin(), parts.end()));
    for (string s : {"", "a 2024.01.01 2", "\"\" 2024.01.01 2",
                     "\" \" 2024.01.01 2", "\"x\" 1", "\"x\" 2024.01.01",
                     "\"x\" 2024.01.01 -5", "\"x\" 2024.01.01 5.6",
                     "\"x\" 2024.01.01 999999999999999999999",
                     "\"x\" 2024.01.01 1 2", "\"x\" 2024.01.01 1 extra",
                     "\"x\" 2025.02.29 1", "\"x\"2024.01.01 1",
                     "\"x\" 2024.01.01 1abc", "\"x\" \"y\" 2024.01.01 1"})
        badLine(s);
}

inline void testDates() {
    for (string s : {"2000.02.29", "2024.02.29", "2025.04.30", "2026.12.31"})
        check(DateValidator::valid(s), "Допустимая дата " + s);
    for (string s : {"1900.02.29", "2025.04.31", "2025.13.01", "2025.00.01",
                     "2025.01.00", "0000.01.01", "2025.1.1"})
        check(!DateValidator::valid(s), "Ошибочная дата " + s);
}

inline void testReader() {
    istringstream input("\"a\" 2020.01.01 1\nbad\n\"b\" 2021.01.01 2");
    ostringstream errors;
    auto files = FileReader::read(input, errors);
    check(files.size() == 2 && files.back().getName() == "b" &&
          errors.str().find("Строка 2") != string::npos, "Пропуск ошибочной записи");
    for (string s : {"", "bad"}) {
        istringstream empty(s);
        try {
            FileReader::read(empty, errors);
            check(false, "Нет записей");
        } catch (const runtime_error&) {
            check(true, "Нет корректных строк [" + s + "]");
        }
    }
    istringstream broken;
    broken.setstate(ios::badbit);
    try { FileReader::read(broken, errors); check(false, "Ошибка чтения"); }
    catch (const runtime_error& e) { check(string(e.what()) == "Ошибка чтения файла", e.what()); }
    try { FileReader::load("", errors); check(false, "Ошибка открытия"); }
    catch (const runtime_error&) { check(true, "Ошибка открытия"); }
}

inline void testMenu() {
    Menu menu;
    ostringstream text;
    menu.show(text);
    check(text.str().find("Без сортировки") != string::npos, "Вывод меню");
    for (auto pair : map<string, Order>{{"1", BySize}, {"2", ByDate}, {"3", Original}}) {
        istringstream input(pair.first);
        check(menu.getChoice(input) == pair.second, "Пункт " + pair.first);
    }
    for (string s : {"0", "9", "abc", "1abc", ""}) {
        istringstream input(s);
        try { menu.getChoice(input); check(false, "Неверный выбор"); }
        catch (const invalid_argument&) { check(true, "Ошибка выбора [" + s + "]"); }
    }
}

inline void testSort() {
    vector<File> files = {{"A","2025.01.01",4},{"B","2026.01.01",8},{"C","2024.01.01",2}};
    File::sortFiles(files, Original);
    check(files[0].getName()=="A" && files[1].getName()=="B" &&
          files[2].getName()=="C", "Исходный порядок");
    check(!(files[0] < files[1]), "Сравнение отключено");
    File::sortFiles(files, BySize);
    check(files[0].getSize()==8 && files[1].getSize()==4 && files[2].getSize()==2,
          "По убыванию размера");
    File::sortFiles(files, ByDate);
    check(files[0].getName()=="C" && files[1].getName()=="A" &&
          files[2].getName()=="B", "По возрастанию даты");
    ostringstream output;
    printFiles(files, output);
    check(output.str().find("Имя файла: C") == 0, "Печать списка");
}

inline void testBoundaries() {
    for (string prefix : {"File", "file", "Files", "files", "Файл", "файл", "Файлы", "файлы"}) {
        File f = FileParser::createFile("  " + prefix + "\t\"Мой 2.txt\"  0001.01.01 0007\r");
        check(f.getName()=="Мой 2.txt" && f.getSize()==7 && f.getDate()=="0001.01.01",
              "Префикс и пробелы " + prefix);
    }
    string limit = to_string(numeric_limits<int>::max());
    File f = FileParser::createFile("\"x\" 9999.12.31 " + limit);
    check(f.getSize()==numeric_limits<int>::max(), "Максимальный размер");
    badLine("\"x\" 9999.12.31 " + to_string(stoll(limit)+1));
    for (string s : {"\"x\" 2025.01.01 2025.02.01 7", "\"x\" 2025.01.01 7 7",
                     "\"x\" 2025.01.01 7x", "\"broken 2025.01.01 7",
                     "wrong \"x\" 2025.01.01 7", "\"a\" 2025.01.017",
                     "\"x\" 2025-01-01 7", "\"x\" 2025.01.01 -1"})
        badLine(s);
    int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    for (int month=1; month<=12; ++month) {
        string prefix = string("2025.") + (month<10 ? "0" : "") + to_string(month) + ".";
        check(DateValidator::valid(prefix + to_string(days[month-1])) &&
              !DateValidator::valid(prefix + to_string(days[month-1]+1)), "Граница " + prefix);
    }
}

inline void testEqualKeys() {
    File a("A","2024.01.01",5), b("B","2024.01.01",8), c("C","2021.01.01",5);
    vector<File> files = {a,b,c};
    File::sortFiles(files, BySize);
    check(!(a<c) && !(c<a) && b<a && !(a<b), "Сравнение по размеру при разных датах");
    File::sortFiles(files, ByDate);
    check(!(a<b) && !(b<a) && c<a && !(a<c), "Сравнение по дате при разных размерах");
    vector<File> empty;
    File::sortFiles(empty, BySize);
    check(empty.empty(), "Пустой вектор");
    empty.push_back(a);
    File::sortFiles(empty, ByDate);
    ostringstream out;
    printFiles(empty, out);
    check(out.str()=="Имя файла: A\tДата создания: 2024.01.01\tРазмер: 5 байт\n",
          "Одна запись и точный формат вывода");
    istringstream valid("  2  \r\n");
    check(Menu().getChoice(valid)==ByDate, "Выбор с пробелами");
}

const string controlData = R"data("Document.txt" 2025.12.15 1500
"Photo.jpg" 2023.05.10 4500
"Music.mp3" 2024.01.20 3200
"Video.mp4" 2022.11.05 12000
"Моя курсовая работа.docx" 2026.02.14 2300
500 "Test.txt" 2021.03.25
2024.06.12 800 "File123.txt"
)data";
const string mixedSample = R"data("Document.txt" 2025.12.15 1500
"Photo.jpg" 2023.05.10 4500
"Music.mp3" 2024.01.20 3200
"Video.mp4" 2022.11.05 12000
"Моя курсовая работа.docx" 2026.02.14 2300
500 "Test.txt" 2021.03.25
2024.06.12 800 "File123.txt"
"Negative" 2025.12.15 -10
"Date" 2025.02.29 2
"Duplicate" 2025.12.15 2 3
"Last file" 2024.02.29 0
)data";
inline void testRecords() {
    ostringstream errors;
    istringstream first(controlData), second(mixedSample);
    auto files = FileReader::read(first, errors);
    check(files.size()==7 && files.front().getName()=="Document.txt" &&
          files.back().getSize()==800 && errors.str().empty(), "Чтение обычных записей");
    auto mixed = FileReader::read(second, errors);
    check(mixed.size()==8 && mixed.back().getName()=="Last file" &&
          mixed.back().getSize()==0, "Чтение после трех ошибок");
    check(errors.str()=="Строка 8. Нужен целый неотрицательный размер\n"
                        "Строка 9. Несуществующая дата\nСтрока 10. Лишние данные\n",
          "Номера строк и сообщения об ошибках");
}

// Вместо запуска внешнего процесса передаем текст в поток ввода.
inline void checkOrder(string key, const string& data, vector<int> expected, bool hasErrors) {
    istringstream input(key);
    ostringstream output, errors;
    Order mode = Menu().getChoice(input);
    istringstream records(data);
    auto files = FileReader::read(records, errors);
    File::sortFiles(files, mode);
    printFiles(files, output);
    string text = output.str();
    regex sizePattern(R"(Размер: (\d+) байт)");
    vector<int> actual;
    for (sregex_iterator it(text.begin(), text.end(), sizePattern), end; it != end; ++it)
        actual.push_back(stoi((*it)[1].str()));
    check(actual == expected && (!errors.str().empty()) == hasErrors, "Вывод, пункт " + key);
}

inline void testScenarios() {
    checkOrder("1",controlData,{12000,4500,3200,2300,1500,800,500},false);
    checkOrder("2",controlData,{500,12000,4500,3200,800,1500,2300},false);
    checkOrder("3",controlData,{1500,4500,3200,12000,2300,500,800},false);
    checkOrder("3",mixedSample,{1500,4500,3200,12000,2300,500,800,0},true);
    for (string s : {"9\n","1abc\n","\n",""}) {
        istringstream input(s);
        try { Menu().getChoice(input); check(false,"Ошибочный ввод"); }
        catch (const invalid_argument& e) {
            check(string(e.what())=="Такого пункта меню нет","Диагностика неверного ввода");
        }
    }
    ostringstream out, errors;
    try { FileReader::load("",errors); check(false,"Ошибка открытия"); }
    catch (const runtime_error& e) {
        check(string(e.what()).find("Не удалось открыть")==0 && out.str().empty(),"Диагностика открытия");
    }
    for (string s : {"", "bad\n"}) {
        istringstream input(s);
        ostringstream log;
        try { FileReader::read(input,log); check(false,"Ожидалась ошибка"); }
        catch (const runtime_error& e) {
            check(string(e.what())=="Нет корректных записей" && log.str().empty()==s.empty(),
                  "Диагностика пустого файла или неверных записей");
        }
    }
}

inline int runTests() {
    total = failed = 0;

    testBoundaries();
    testEqualKeys();
    testRecords();
    testParser();
    testDates();
    testReader();
    testMenu();
    testSort();
    testScenarios();
    istringstream bom("\xEF\xBB\xBF" "\"a\" 2024.01.01 1\r\n");
    ostringstream errors;
    auto data = FileReader::read(bom, errors);
    check(data.size() == 1 && data.front().getName() == "a", "UTF-8 с BOM");
    File::sortFiles(data, Original);
    cout << "Проверки: " << total - failed << " из " << total << endl;
    return failed ? 1 : 0;
}
} // namespace tests
