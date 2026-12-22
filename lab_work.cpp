
#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <cstdio>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const int MAX = 200;
const char DB_FILE[] = "scheta.txt";

// Структура WORK: вид работы, единица измерения, стоимость за единицу
struct WORK {
    char type[50];
    char unit[20];
    double price;
};

// Структура FIRMA: содержит поле типа WORK и дополнительные поля
struct FIRMA {
    int number;        // номер счёта
    char name[50];     // название фирмы
    WORK work;         // вид работы
    int day, month, year; // дата исполнения работы
    double volume;     // объём выполненной работы
};

// Вспомогательная структура для функции 8 (перечень видов работ)
struct WorkCount {
    char type[50];
    int count;
};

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
    if (!f) {
        cout << "Не удалось открыть файл " << DB_FILE << ". Файл пустой или отсутствует." << endl;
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
    cout << "Загружено записей: " << n << endl;
}

// ---------- 2. Сохранение результатов обработки в файл ----------
void saveList(const FIRMA arr[], int n, const char* fname) {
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
}

// ---------- 5. Вывод одной записи на экран ----------
void printRecord(const FIRMA& r) {
    double sum = r.work.price * r.volume;
    printf("%-8d %-20s %-26s %-9s %8.2f  %02d.%02d.%04d  %8.2f %12.2f\n",
           r.number, r.name, r.work.type, r.work.unit,
           r.work.price, r.day, r.month, r.year, r.volume, sum);
}

void printHeader() {
    printf("%-8s %-20s %-26s %-9s %8s  %-10s  %8s %12s\n",
           "N счетa", "Фирма", "Вид работы", "Ед.изм.", "Цена", "Дата", "Объем", "Сумма");
    printf("---------------------------------------------------------------------------------------------------\n");
}

// ---------- 5. Вывод на экран данных и результатов обработки ----------
void printAll(const FIRMA arr[], int n) {
    if (n == 0) {
        cout << "Данных нет. Сначала загрузите файл." << endl;
        return;
    }
    printHeader();
    for (int i = 0; i < n; i++) printRecord(arr[i]);
    printf("---------------------------------------------------------------------------------------------------\n");
    cout << "Всего записей: " << n << endl;
}

// ---------- 3. Добавление записи ----------
void addRecord(FIRMA arr[], int& n) {
    if (n >= MAX) {
        cout << "Массив заполнен, добавить запись нельзя." << endl;
        return;
    }
    FIRMA r;
    cout << "Номер счёта: ";
    cin >> r.number;
    cin.ignore(10000, '\n');
    cout << "Название фирмы: ";
    cin.getline(r.name, 50);
    cout << "Вид работы: ";
    cin.getline(r.work.type, 50);
    cout << "Единица измерения: ";
    cin.getline(r.work.unit, 20);
    cout << "Стоимость за единицу: ";
    cin >> r.work.price;
    cout << "Дата исполнения (день месяц год): ";
    cin >> r.day >> r.month >> r.year;
    cout << "Объём выполненной работы: ";
    cin >> r.volume;
    cin.ignore(10000, '\n');
    arr[n++] = r;
    saveList(arr, n, DB_FILE);
    cout << "Запись добавлена." << endl;
}

// ---------- 4. Удаление записи ----------
void deleteRecord(FIRMA arr[], int& n) {
    if (n == 0) {
        cout << "Данных нет, удалять нечего." << endl;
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
    saveList(arr, n, DB_FILE);
    cout << "Запись удалена." << endl;
}

// ---------- 6. Алфавитная сортировка по названию фирмы ----------
void sortByName(FIRMA arr[], int n) {
    if (n == 0) { cout << "Данных нет." << endl; return; }
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (strcmp(arr[j].name, arr[j + 1].name) > 0) {
                FIRMA tmp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = tmp;
            }
    cout << "\nСписок, отсортированный по названию фирмы:\n";
    printAll(arr, n);
    saveList(arr, n, "sorted_by_name.txt");
}

// ---------- 7. Числовая сортировка по номеру счёта ----------
void sortByNumber(FIRMA arr[], int n) {
    if (n == 0) { cout << "Данных нет." << endl; return; }
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (arr[j].number > arr[j + 1].number) {
                FIRMA tmp = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = tmp;
            }
    cout << "\nСписок, отсортированный по номеру счёта:\n";
    printAll(arr, n);
    saveList(arr, n, "sorted_by_number.txt");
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
        } else {
            wc[found].count++;
        }
    }
    for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < m - 1 - i; j++)
            if (wc[j].count < wc[j + 1].count) {
                WorkCount tmp = wc[j]; wc[j] = wc[j + 1]; wc[j + 1] = tmp;
            }
    cout << "\nПеречень видов работ (по убыванию количества):\n";
    for (int i = 0; i < m; i++)
        printf("%-30s %d счетов\n", wc[i].type, wc[i].count);
    ofstream f("work_types.txt");
    for (int i = 0; i < m; i++)
        f << wc[i].type << ";" << wc[i].count << endl;
    f.close();
    cout << "Результат сохранён в файл work_types.txt" << endl;
}

// Ключ для сравнения дат: год*10000 + месяц*100 + день
long dateKey(const FIRMA& r) {
    return (long)r.year * 10000L + r.month * 100L + r.day;
}

// ---------- 9. Поиск по названию фирмы (результат отсортирован по дате исполнения) ----------
void searchByFirmByDate(const FIRMA arr[], int n) {
    if (n == 0) { cout << "Данных нет." << endl; return; }
    char name[50];
    cout << "Введите название фирмы (можно часть названия): ";
    cin.getline(name, 50);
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
            if (dateKey(tmp[j]) > dateKey(tmp[j + 1])) {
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
    cout << "Введите название фирмы (можно часть названия): ";
    cin.getline(name, 50);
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
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    FIRMA arr[MAX];
    int n = 0;
    int choice;

    loadDatabase(arr, n);

    do {
        cout << "\n================= МЕНЮ =================\n";
        cout << "1 - Перезагрузить базу из файла\n";
        cout << "2 - Добавить запись\n";
        cout << "3 - Удалить запись\n";
        cout << "4 - Вывести все данные на экран\n";
        cout << "5 - Сортировка по названию фирмы (алфавитная)\n";
        cout << "6 - Сортировка по номеру счёта (числовая)\n";
        cout << "7 - Перечень видов работ с их числом\n";
        cout << "8 - Поиск по фирме (сортировка по дате)\n";
        cout << "9 - Поиск по фирме (сортировка по объёму работ)\n";
        cout << "0 - Выход\n";
        cout << "Выберите действие: ";

        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
        } else {
            cin.ignore(10000, '\n');
        }

        switch (choice) {
            case 1: loadDatabase(arr, n); break;
            case 2: addRecord(arr, n); break;
            case 3: deleteRecord(arr, n); break;
            case 4: printAll(arr, n); break;
            case 5: sortByName(arr, n); break;
            case 6: sortByNumber(arr, n); break;
            case 7: printWorkCounts(arr, n); break;
            case 8: searchByFirmByDate(arr, n); break;
            case 9: searchByFirmByVolume(arr, n); break;
            case 0: cout << "Выход." << endl; break;
            default: cout << "Нет такого пункта меню." << endl;
        }
    } while (choice != 0);

    return 0;
}
