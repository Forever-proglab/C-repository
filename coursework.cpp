#include <iostream>
#include <math.h>
#include <string>
#include <clocale>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <iomanip>
#include <string.h>
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
using namespace std;

struct date
{
    int day;
    int month;
    int year;
    double hours;
};
const int MAX = 300;
const char DB_FILE[] = "scheta.txt";

// Структура WORK: вид работы, единица измерения, стоимость за единицу
struct WORK {
    char type[60];
    char unit[40];
    double price;
};

// Структура FIRMA: содержит поле типа WORK и дополнительные поля
struct FIRMA {
    int number;        // номер счёта
    char name[60];     // название фирмы
    WORK work;         // вид работы
    int day;
    int month;
    int year; // дата исполнения работы
    double volume;     // объём выполненной работы
};

// Вспомогательная структура для функции 8 (перечень видов работ)
struct WorkCount {
    char type[50];
    int count;
};
// ---------- вспомогательные функции для ровных колонок ----------

// Видимая длина строки: кириллица в UTF-8 занимает 2 байта на символ,
// поэтому считаем только "начальные" байты (не продолжения 10xxxxxx)
int visLen(const string& s) {
    int w = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) ++w;
    return w;
}

// Текст: дополнить пробелами СПРАВА до нужной ширины
string padL(const string& s, int width) {
    int w = visLen(s);
    if (w >= width) return s;
    return s + string(width - w, ' ');
}

// Числа: дополнить пробелами СПРАВА (выравнивание по правому краю)
string padR(const string& s, int width) {
    int w = visLen(s);
    if (w >= width) return s;
    return s + string(width - w, ' ');
}

// ---------- ячейки таблицы ----------

string cellText(const string& s, int width) { return padL(s, width); }
string cellNum(double v, int width, int prec = 2) {
    ostringstream oss;
    oss << fixed << setprecision(prec) << v;
    return padR(oss.str(), width);
}
string cellNum(int v, int width) {
    return padR(to_string(v), width);
}

// ---------- ширины колонок (меняй только здесь) ----------
// Итог: 1+7+1+26+1+16+1+16+1+16+1+12+1+16+1+16+1 = 133 символа
const int W_NUM    = 10;
const int W_NAME   = 26;
const int W_TYPE   = 30;
const int W_UNIT   = 16;
const int W_PRICE  = 16;
const int W_DATE   = 20;
const int W_VOLUME = 16;
const int W_SUM    = 16;

// Разбор одной строки файла: номер;фирма;работа;ед.изм.;цена;день;месяц;год;объём
bool parseLine(char* buf, FIRMA& r) {
    char* p = strtok(buf, ";");
    if (!p) return false;
    r.number = atoi(p);
    p = strtok(NULL, ";"); if (!p) return false; strncpy(r.name, p, 49); r.name[49] = '\0';
    p = strtok(NULL, ";"); if (!p) return false; strncpy(r.work.type, p, 49); r.work.type[49] = '\0';
    p = strtok(NULL, ";"); if (!p) return false; strncpy(r.work.unit, p, 19); r.work.unit[19] = '\0';
    p = strtok(NULL, ";"); if (!p) return false; r.work.price = atof(p);
    p = strtok(NULL, ";"); if (!p) return false; r.day = atoi(p);
    p = strtok(NULL, ";"); if (!p) return false; r.month = atoi(p);
    p = strtok(NULL, ";"); if (!p) return false; r.year = atoi(p);
    p = strtok(NULL, ";"); if (!p) return false; r.volume = atof(p);
    return true;
}

// ---------- 1. Чтение из файла ----------
void loadDatabase(FIRMA arr[], int& n) {
    ifstream f(DB_FILE);
    if (f.fail()) {
        cout << "Не удалось открыть файл " << DB_FILE << ". Файл пустой или отсутствует.\n";
        n = 0;
        return;
    }
    char buf[512];
    n = 0;
    while (f.getline(buf, 512) && n < MAX) {
        if (buf[0] == '\0') continue;
        FIRMA r;
        if (parseLine(buf, r)) arr[n++] = r;
    }
    f.close();
    cout << "\nЗагружено "<< n << " записей из файла " << DB_FILE << endl;
}

void printSeparator() {
    cout << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
}

void printHeader() {
    printSeparator();
    cout << "|" << cellText("N", W_NUM)
         << "|" << cellText("Фирма", W_NAME)
         << "|" << cellText("Вид работы", W_TYPE)
         << "|" << cellText("Ед.изм.", W_UNIT)
         << "|" << cellText("Цена, руб.", W_PRICE)
         << "|" << cellText("Дата", W_DATE)
         << "|" << cellText("Объём", W_VOLUME)
         << "|" << cellText("Сумма, руб.", W_SUM)
         << "|\n";
    printSeparator();
}

void printRecord(const FIRMA r, int i, int n) {
    double sum = r.work.price * r.volume;

    ostringstream ds;
    ds << r.day << "-" << r.month << "-" << r.year;

    cout << "|" << cellNum(r.number, W_NUM)
         << "|" << cellText(r.name, W_NAME)
         << "|" << cellText(r.work.type, W_TYPE)
         << "|" << cellText(r.work.unit, W_UNIT)
         << "|" << cellNum(r.work.price, W_PRICE)
         << "|" << padR(ds.str(), W_DATE)
         << "|" << cellNum(r.volume, W_VOLUME)
         << "|" << cellNum(sum, W_SUM)
         << "|\n";
        if (i < (n-1))
         cout << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
}

// ---------- 2. Сохранение результатов обработки в файл ----------
void saveScheta(const FIRMA arr[], int n, const string fname) {
    ofstream f(fname);
    if (!f) {
        cout << "Не удалось открыть файл для записи: " << fname << endl;
        return;
    }
    f << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
    f << "|" << cellText("N", W_NUM)
         << "|" << cellText("Фирма", W_NAME)
         << "|" << cellText("Вид работы", W_TYPE)
         << "|" << cellText("Ед.изм.", W_UNIT)
         << "|" << cellText("Цена, руб.", W_PRICE)
         << "|" << cellText("Дата", W_DATE)
         << "|" << cellText("Объём", W_VOLUME)
         << "|" << cellText("Сумма, руб.", W_SUM)
         << "|\n";
    f << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
    for (int i = 0; i < n; i++) {
        double cost = (arr[i].work.price) * arr[i].volume;
        FIRMA r = arr[i];
        ostringstream ds;
    ds << r.day << "-" << r.month << "-" << r.year;

     f << "|" << cellNum(r.number, W_NUM)
         << "|" << cellText(r.name, W_NAME)
         << "|" << cellText(r.work.type, W_TYPE)
         << "|" << cellText(r.work.unit, W_UNIT)
         << "|" << cellNum(r.work.price, W_PRICE)
         << "|" << padR(ds.str(), W_DATE)
         << "|" << cellNum(r.volume, W_VOLUME)
         << "|" << cellNum(cost, W_SUM)
         << "|\n";
        if (i < (n-1))
         f << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
}
    f << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
    f.close();
    cout << "Результат сохранён в файл " << fname << endl;
}
void saveList(const FIRMA arr[], int n, const string fname) {
    ofstream f(fname);
    if (!f) {
        cout << "Не удалось открыть файл для записи: " << fname << endl;
        return;
    }
    f << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
    f << "|" << cellText("N", W_NUM)
         << "|" << cellText("Фирма", W_NAME)
         << "|" << cellText("Вид работы", W_TYPE)
         << "|" << cellText("Ед.изм.", W_UNIT)
         << "|" << cellText("Цена, руб.", W_PRICE)
         << "|" << cellText("Дата", W_DATE)
         << "|" << cellText("Объём", W_VOLUME)
         << "|" << cellText("Сумма, руб.", W_SUM)
         << "|\n";
    f << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
    for (int i = 0; i < n; i++) {
        double cost = (arr[i].work.price) * arr[i].volume;
        FIRMA r = arr[i];
        ostringstream ds;
    ds << r.day << "-" << r.month << "-" << r.year;

     f << "|" << cellNum(r.number, W_NUM)
         << "|" << cellText(r.name, W_NAME)
         << "|" << cellText(r.work.type, W_TYPE)
         << "|" << cellText(r.work.unit, W_UNIT)
         << "|" << cellNum(r.work.price, W_PRICE)
         << "|" << padR(ds.str(), W_DATE)
         << "|" << cellNum(r.volume, W_VOLUME)
         << "|" << cellNum(cost, W_SUM)
         << "|\n";
        if (i < (n-1))
         f << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
}
    f << "+" << string(W_NUM, '-')
         << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << string(W_UNIT, '-')
         << "+" << string(W_PRICE, '-')
         << "+" << string(W_DATE, '-')
         << "+" << string(W_VOLUME, '-')
         << "+" << string(W_SUM, '-')
         << "+" << "\n";
    f.close();
    cout << "Результат сохранён в файл " << fname << endl;
}

void printAll(const FIRMA arr[], int n) {
    if (n == 0) {
        cout << "Данных нет. Сначала загрузите файл." << endl;
        return;
    }
    printHeader();
    for (int i = 0; i < n; i++) printRecord(arr[i], i, n);
    printSeparator();
    cout << "Всего записей: " << n << endl;

}
void printScheta(FIRMA a[], int n) {
    if (n == 0) {
        cout << "Данных нет. Сначала загрузите файл." << endl;
        return;
    }

    printHeader();
    for (int i = 0; i < n; i++) printRecord(a[i], i, n);
    printSeparator();
    cout << "Всего записей: " << n << endl;
    //saveScheta(a, n, "schetatable.txt");
}

// ---------- 3. Добавление записи ----------
void addRecord(FIRMA arr[], int& n) {
    if (n >= MAX) {
        cout << "Массив структур заполнен, добавить запись нельзя." << endl;
        return;
    }
    FIRMA r;
    int can;
    cout << "Если вы передумали добавлять запись в файл "<< DB_FILE<< ", введите 0\n"; cin >> can;
    if (!can){
        return;
    }
    can=0;
    while(can!=1){
        can = 1;
        cout << "Введите номер нового счета:\n";
        cin >> r.number;
        for (int cor = 0; cor < n; cor++){
            if (arr[cor].number==r.number){
                cout << "Счёт с этим номером уже существует, введите другой номер счета\n";
                can=0;
            }
    }
    }
    cin.ignore(10000, '\n');
    cout << "\nНазвание фирмы, вместо пробелов пишите _ : ";
    cin.getline(r.name, 50);
    cout << "Вид работы, вместо пробелов пишите _ : ";
    cin.getline(r.work.type, 50);
    cout << "Единица измерения, вместо пробелов пишите _ : ";
    cin.getline(r.work.unit, 20);
    cout << "Стоимость за единицу, вместо пробелов пишите _ : ";
    cin >> r.work.price;
    cout << "Дата исполнения (введите по порядку день, месяц, год через пробел или на отдельных строках): ";
    cin >> r.day >> r.month >> r.year;
    cout << "Объём выполненной работы, вместо пробелов пишите _ : ";
    cin >> r.volume;
    cin.ignore(10000, '\n');
    arr[n++] = r;
    string fname = "scheta.txt";
    ofstream f(fname);
    if (!f) {
        cout << "Не удалось открыть файл для записи: " << fname << endl;
        return;
    }
    for (int i = 0; i < n; i++) {
        f << arr[i].number << ";" << arr[i].name << ";" << arr[i].work.type << ";"
          << arr[i].work.unit << ";" << arr[i].work.price << ";"
          << arr[i].day << ";" << arr[i].month << ";" << arr[i].year << ";"
          << arr[i].volume << endl;
    }
    f.close();
    cout << "Результат сохранён в файл " << fname << endl;
    cout << "Запись с номером "<< r.number << " добавлена." << endl;
}

// ---------- 4. Удаление записи ----------
void deleteRecord(FIRMA arr[], int& n) {
    if (n == 0) {
        cout << "Данных нет, удалять нечего." << endl;
        return;
    }
    int can;
    cout << "Если вы передумали удалять запись из файла "<< DB_FILE<< ", введите 0\n"; cin >> can;
    if (!can){
        return;
    }
    int num;
    cout << "Введите номер счёта для удаления: ";
    cin >> num;
    cin.ignore(10000, '\n');
    int pos = -1;
    for (int i = 0; i < n; i++)
        if (arr[i].number == num) { pos = i; break; }
    if (pos == -1) {
        cout << "Счёт с номером " << num << " не найден." << endl;
        return;
    }
    for (int i = pos; i < n - 1; i++) arr[i] = arr[i + 1];
    n--;
    ofstream f(DB_FILE);
    if (!f) {
        cout << "Не удалось открыть файл для записи: " << DB_FILE << endl;
        return;
    }
    for (int i = 0; i < n; i++) {
        f << arr[i].number << ";" << arr[i].name << ";" << arr[i].work.type << ";"
          << arr[i].work.unit << ";" << arr[i].work.price << ";"
          << arr[i].day << ";" << arr[i].month << ";" << arr[i].year << ";"
          << arr[i].volume << endl;
    }
    f.close();
    cout << "Результат сохранён в файл " << DB_FILE << endl;
    cout << "Запись с номером " << num <<" удалена." << endl;
}
/*void editRecord(FIRMA arr[], int& n){
    if (n == 0) { 
        cout << "Данных нет." << endl; return; 
    }
    int num, choice; FIRMA r;

    cout << "Введите номер записи"; cin >> num;
    cin.ignore(10000, '\n');
    int pos = -1;
    for (int i = 0; i < n; i++)
        if (arr[i].number == num) { pos = i; r=arr[i]; break; }
    if (pos == -1) {
        cout << "Счёт с номером " << num << " не найден." << endl;
        return;
    }
    cout << "\nЧто вы хотите изменить в записи с номером " << num << " ?\n";
        cout << "1 - Изменить название фирмы\n";
        cout << "2 - Изменить вид работы\n";
        cout << "3 - Изменить единицу измерения\n";
        cout << "4 - Изменить цену за единицу работы\n";
        cout << "5 - Изменить дату\n";
        cout << "6 - Изменить объём работы\n";
        cout << "Выберите действие(если хотите выйти в главное меню, введите 0): ";

        cin >> choice;

        switch (choice) {
            case 1: loadDatabase(arr, n); break;
            case 3: addRecord(arr, n); break;
            case 4: deleteRecord(arr, n); break;
            case 5: printScheta(arr, n); break;
            case 6: sortByName(arr, n); break;
            case 0: cout << "До свидания!\n"; return;
            default: cout << "Пункта с этим номером нет.\n"; return;
        }
    
    
}*/

// ---------- 6. Алфавитная сортировка по названию фирмы ----------
void sortByName(FIRMA ar[], int n) {
    if (n == 0) { cout << "Данных нет." << endl; return; }
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (strcmp(ar[j].name, ar[j + 1].name) > 0) {
                FIRMA tmp = ar[j]; ar[j] = ar[j + 1]; ar[j + 1] = tmp;
            }
    cout << "\nСписок, отсортированный по названию фирмы:\n";
    printAll(ar, n);
    saveList(ar, n, "sorted_by_name.txt");
}

// ---------- 7. Числовая сортировка по номеру счёта ----------
void sortByNumber(FIRMA ar[], int n) {
    if (n == 0) { cout << "Данных нет." << endl; return; }
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (ar[j].number < ar[j+1].number) {
                FIRMA tmp = ar[j]; ar[j] = ar[j + 1]; ar[j + 1] = tmp;
            }
    cout << "\nСписок, отсортированный по номеру счета:\n";
    printAll(ar, n);
    saveList(ar, n, "sorted_by_number.txt");
}

// ---------- 8. Перечень видов работ с указанием их числа (сортировка по количеству) ----------
void printWorkCounts(const FIRMA arr[], int n) {
    if (n == 0) { cout << "Данных нет." << endl; return; }
    WorkCount wc[MAX];
    int m = 0;
    for (int i = 0; i < n; i++) {
        int found = -1;
        for (int j = 0; j < m; j++)
            if (strcmp(wc[j].type, arr[i].work.type) == 0) { found = j; break; }
        if (found == -1) {
            strncpy(wc[m].type, arr[i].work.type, 49); wc[m].type[49] = '\0';
            wc[m].count = 1;
            m++;
        } 
        else {
            wc[found].count++;
        }
    }
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - 1 - i; j++)
            if (wc[j].count < wc[j + 1].count) {
                WorkCount tmp = wc[j]; wc[j] = wc[j + 1]; wc[j + 1] = tmp;
            }
    cout << "\nПеречень видов работ (по убыванию количества счетов):\n";
    
    cout << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << "\n";
    cout << "|" << cellText("Вид работы", W_NAME)
         << "|" << cellText("Количество счетов", W_TYPE)
         << "|\n";
    cout << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << "\n";
    for (int i = 0; i < m; i++) {

     cout << "|" << cellText(wc[i].type, W_NAME)
         << "|" << cellNum(wc[i].count, W_TYPE)
         << "|" << "\n";
        if (i < (m-1)){

         cout << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << "\n";

        }
}
    cout << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << "\n";
    ofstream f("work_types.txt");
    if (!f) {
        cout << "Не удалось открыть файл для записи: work_types.txt"<<endl;
        return;
    }
    f << "Перечень видов работ (по убыванию количества счетов):\n";
    
    f << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << "\n";
    f << "|" << cellText("Вид работы", W_NAME)
         << "|" << cellText("Количество счетов", W_TYPE)
         << "|\n";
    f << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << "\n";
    for (int i = 0; i < m; i++) {

     f << "|" << cellText(wc[i].type, W_NAME)
         << "|" << cellNum(wc[i].count, W_TYPE)
         << "|" << "\n";
        if (i < (m-1)){
         f << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << "\n";
        }
}
    f << "+" << string(W_NAME, '-')
         << "+" << string(W_TYPE, '-')
         << "+" << "\n";
    f.close();
    cout << "Результат сохранён в файл work_types.txt" << endl;
}

// Ключ для сравнения дат
double dateKey(const FIRMA& r) {
    double n = (r.year)*365 + (r.month)*31 + (r.day);
    return n;
}

// ---------- 9. Поиск по названию фирмы (результат отсортирован по дате исполнения) ----------
void searchByFirmByDate(const FIRMA arr[], int n) {
    if (n == 0) { cout << "Данных нет." << endl; return; }
    char name[50];
    cout << "Введите название фирмы, вместо пробелов пишите _ : \n";
    cin>>name;
    FIRMA tmp[MAX];
    int m = 0;
    for (int i = 0; i < n; i++)
        if (strstr(arr[i].name, name) != NULL) tmp[m++] = arr[i];
    if (m == 0) {
        cout << "Записей для фирмы \"" << name << "\" не найдено." << endl;
        return;
    }
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - 1 - i; j++)
            if (dateKey(tmp[j]) < dateKey(tmp[j + 1])) {
                FIRMA t = tmp[j]; tmp[j] = tmp[j + 1]; tmp[j + 1] = t;
            }
    cout << "\nРезультат поиска (сортировка по дате исполнения):\n";
    printAll(tmp, m);
    saveList(tmp, m, "search_by_date.txt");
}

// ---------- 10. Поиск по названию фирмы (сортировка по объёму выполненной работы по убыванию) ----------
void searchByFirmByVolume(const FIRMA arr[], int n) {
    if (n == 0) { cout << "Данных нет." << endl; return; }
    char name[50];
    cout << "Введите название фирмы, вместо пробелов пишите _ : \n";
    cin>>name;
    FIRMA tmp[MAX];
    int m = 0;
    for (int i = 0; i < n; i++)
        if (strstr(arr[i].name, name) != NULL) tmp[m++] = arr[i];
    if (m == 0) {
        cout << "Записей для фирмы \"" << name << "\" не найдено." << endl;
        return;
    }
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - 1 - i; j++)
            if (tmp[j].volume < tmp[j + 1].volume) {
                FIRMA t = tmp[j]; tmp[j] = tmp[j + 1]; tmp[j + 1] = t;
            }
    cout << "\nРезультат поиска (сортировка по объёму работ, по убыванию):\n";
    printAll(tmp, m);
    saveList(tmp, m, "search_by_volume.txt");
}

int main() {
    
    setlocale(LC_ALL, "Russian");

    FIRMA arr[MAX];
    int n = 0;
    int choice;

    loadDatabase(arr, n);
    for (int i = 0; i < n; i++){
        for (int j = (i+1); j < n; j++){
            if (arr[i].number==arr[j].number) {cout << "В файле "<<DB_FILE<<" есть счета с одинаковыми номерами. Исправьте это, номера не должны повторяться";
                return 0;
            }
        }
    }
    saveScheta(arr, n, "schetatable.txt");

    while (1) {
        
        cout << "\n================= ГЛАВНОЕ МЕНЮ =================\n";
        cout << "1 - Перезагрузить базу из файла scheta.txt\n";
        cout << "3 - Добавить запись\n";
        cout << "4 - Удалить запись\n";
        cout << "5 - Вывести все данные на экран\n";
        cout << "6 - Сортировка по названию фирмы (алфавитная)\n";
        cout << "7 - Сортировка по номеру счёта (числовая)\n";
        cout << "8 - Перечень видов работ с их числом\n";
        cout << "9 - Поиск по фирме (сортировка по дате)\n";
        cout << "10 - Поиск по фирме (сортировка по объёму работ)\n";
        cout << "0 - Выход из программы\n";
        cout << "Выберите действие: ";

        cin >> choice;

        switch (choice) {
            case 1: loadDatabase(arr, n); break;
            case 3: addRecord(arr, n); break;
            case 4: deleteRecord(arr, n); break;
            case 5: printScheta(arr, n); break;
            case 6: sortByName(arr, n); break;
            case 7: sortByNumber(arr, n); break;
            case 8: printWorkCounts(arr, n); break;
            case 9: searchByFirmByDate(arr, n); break;
            case 10: searchByFirmByVolume(arr, n); break;
            case 0: cout << "До свидания!\n"; return 0;
            default: cout << "Пункта меню с этим номером нет\n";
        }
        loadDatabase(arr, n);
        saveScheta(arr, n, "schetatable.txt");

    };

    return 0;
}
