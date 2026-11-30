#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstring>
#include <limits>
using namespace std;

// Лабораторна 10.1, Рівень В, варіант 2.
// Усі дії виконуються безпосередньо у бінарному файлі (без копіювання файлу в масив).
// Працює на macOS/Linux (UTF-8 термінал).
// На Windows додайте <Windows.h> та SetConsoleCP(1251) / SetConsoleOutputCP(1251).

enum Speciality
{
    COMPUTER_SCIENCE,    // Комп'ютерні науки
    INFORMATICS,         // Інформатика
    MATH_ECONOMICS,      // Математика та економіка
    PHYSICS_INFORMATICS, // Фізика та інформатика
    LABOR_TRAINING       // Трудове навчання
};

const string specialityStr[] = {
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та економіка",
    "Фізика та інформатика",
    "Трудове навчання"
};

// Максимальна довжина прізвища в БАЙТАХ (кирилична літера = 2 байти).
// У бінарний файл не можна писати string, тому прізвище - масив char.
const int SURNAME_LEN = 50;

struct Student
{
    char surname[SURNAME_LEN];
    int course;
    Speciality speciality;
    int physics;
    int math;
    union
    {
        int programming;      // Комп'ютерні науки
        int numericalMethods; // Інформатика
        int pedagogy;         // решта спеціальностей
    };
};

// ---------- допоміжні функції (вирівнювання кирилиці в UTF-8) ----------
// Прототип = "анонс" функції: що вона повертає, як називається і що приймає.
// Саме тіло функції написане нижче, після main.
// Рахує, скільки ЛІТЕР (а не байтів) у тексті
size_t Utf8Length(const string& s);
// Дописує пробіли СПРАВА до ширини width: текст притиснутий вліво (прізвища, назви)
string PadRight(const string& s, const int width);
// Дописує пробіли ЗЛІВА до ширини width: текст притиснутий вправо (числа)
string PadLeft(const string& s, const int width);
// Повертає ширину колонки за її номером (0 - перша колонка)
int ColumnWidth(const int col);
// Повертає загальну ширину таблиці (потрібна для ліній ==== і ----)
int TableWidth();

// ---------- введення з контролем помилок ----------
// Перепитує користувача, поки він не введе ціле число від minValue до maxValue
int ReadInt(const string& prompt, const int minValue, const int maxValue);
// Перепитує, поки рядок не буде непорожнім і не довшим за maxBytes байтів
string ReadString(const string& prompt, const int maxBytes);
// Показує список спеціальностей і повертає вибрану (число 0-4 перетворює на enum)
Speciality ReadSpeciality();
// Вводить з клавіатури всі дані одного студента і повертає їх як структуру
Student ReadStudent();

// ---------- робота з файлами ----------
// f - відкритий файловий потік, pos - номер запису у файлі (нумерація з 0)
// Читає зі файлу студента з номером pos; повертає false, якщо прочитати не вдалося
bool ReadRecord(istream& f, const int pos, Student& s);
// Повертає кількість студентів у файлі (розмір файлу / розмір запису), або 0
int CountRecords(const string& fileName);
// Створює файл: вводить N студентів з клавіатури й записує їх у файл
bool CreateFile(const string& fileName, const int N);

// ---------- вивід таблиці (кожна функція друкує свою частину) ----------
// Друкує одну клітинку таблиці: alignLeft = true - вліво, false - вправо
void PrintCell(const string& text, const int width, const bool alignLeft);
// Друкує горизонтальну лінію таблиці із символів symbol
void PrintLine(const char symbol);
// Друкує шапку таблиці (назви дев'яти колонок між лініями)
void PrintHeader();
// Друкує один рядок таблиці: студента s під номером number;
// третю оцінку ставить у колонку, що відповідає спеціальності
void PrintRow(const Student& s, const int number);
// Виводить увесь файл на екран у вигляді таблиці (читає студентів по одному)
bool PrintFile(const string& fileName);

// ---------- обчислення ----------
// Повертає третю оцінку студента (програмування / чисельні методи / педагогіка).
// Поля об'єднання займають одне місце в пам'яті, тому достатньо прочитати одне з них
int ThirdGrade(const Student& s);
// Повертає середній бал студента за трьома предметами
double AverageGrade(const Student& s);
// Повертає кількість студентів без трійок (усі три оцінки 4 або 5) або -1, якщо файл не відкрито
int CountWithoutThrees(const string& fileName);
// Повертає відсоток студентів із середнім балом менше 4 або -1, якщо файл не відкрито
double PercentAverageBelow4(const string& fileName);

int main()
{
    // ім'я файлу вводиться з клавіатури
    string fileName = ReadString("Введіть ім'я файлу (наприклад, students.dat): ", 100);

    int N = ReadInt("Введіть кількість студентів N: ", 1, 1000);
    if (!CreateFile(fileName, N))
    {
        cout << "Помилка: не вдалося створити файл." << endl;
        return 1;
    }
    if (!PrintFile(fileName))
    {
        cout << "Помилка: не вдалося прочитати файл." << endl;
        return 1;
    }

    int withoutThrees = CountWithoutThrees(fileName);
    double percent = PercentAverageBelow4(fileName);
    if (withoutThrees == -1 || percent < 0)
    {
        cout << "Помилка: не вдалося опрацювати файл." << endl;
        return 1;
    }

    cout << "Кількість студентів, які вчаться без трійок: " << withoutThrees << endl;
    cout << "Відсоток студентів із середнім балом менше 4: "
         << fixed << setprecision(2) << percent << "%" << endl;
    return 0;
}

// ===================== допоміжні функції =====================
size_t Utf8Length(const string& s)
{
    size_t len = 0;
    // Кожну літеру кодує один початковий байт і, для кирилиці, ще один "продовжувальний"
    // (його біти починаються з 10). Рахуємо лише початкові байти = кількість літер.
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80) len++;
    return len;
}

string PadRight(const string& s, const int width)
{
    int len = (int)Utf8Length(s);
    return s + string(len < width ? width - len : 0, ' ');
}

string PadLeft(const string& s, const int width)
{
    int len = (int)Utf8Length(s);
    return string(len < width ? width - len : 0, ' ') + s;
}

int ColumnWidth(const int col)
{
    // static const: масив створюється один раз і не змінюється.
    // Він лежить усередині функції, тому це не глобальна змінна.
    static const int widths[9] = { 3, 15, 4, 23, 6, 10, 13, 15, 10 };
    return widths[col];
}

int TableWidth()
{
    // 1 - остання вертикальна риска; кожна колонка = ширина + "| " + " " (3 символи)
    int total = 1;
    for (int i = 0; i < 9; i++)
        total += ColumnWidth(i) + 3;
    return total;
}

// ===================== введення =====================
int ReadInt(const string& prompt, const int minValue, const int maxValue)
{
    int value;
    while (true)
    {
        cout << prompt;
        // cin >> value дає false, якщо ввели не число (наприклад, літери)
        if (cin >> value && value >= minValue && value <= maxValue)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Помилка: введіть ціле число від " << minValue
             << " до " << maxValue << "." << endl;
        // clear знімає стан помилки cin, ignore викидає зайвий текст до кінця рядка
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string ReadString(const string& prompt, const int maxBytes)
{
    string s;
    while (true)
    {
        cout << prompt;
        getline(cin, s);
        if (s.empty())
            cout << "Помилка: рядок не може бути порожнім." << endl;
        else if ((int)s.size() > maxBytes)
            cout << "Помилка: рядок задовгий (не більше " << maxBytes << " байтів)." << endl;
        else
            return s;
    }
}

Speciality ReadSpeciality()
{
    cout << "  спеціальність: 0 - Комп'ютерні науки, 1 - Інформатика,\n"
         << "                 2 - Математика та економіка, 3 - Фізика та інформатика,\n"
         << "                 4 - Трудове навчання" << endl;
    // користувач вводить число 0-4, а (Speciality) перетворює його на значення enum
    return (Speciality)ReadInt("  введіть номер спеціальності: ", 0, 4);
}

Student ReadStudent()
{
    Student s = {}; // обнулення, щоб у файл не потрапило сміття
    string surname = ReadString("  прізвище: ", SURNAME_LEN - 1);
    strcpy(s.surname, surname.c_str());
    s.course = ReadInt("  курс (1-6): ", 1, 6);
    s.speciality = ReadSpeciality();
    // оцінки за 5-бальною шкалою
    s.physics = ReadInt("  оцінка з фізики (1-5): ", 1, 5);
    s.math = ReadInt("  оцінка з математики (1-5): ", 1, 5);

    switch (s.speciality)
    {
        s.programming = ReadInt("  оцінка з програмування (1-5): ", 1, 5);
        break;
    }
    return s;
}

// ===================== робота з файлами =====================
bool ReadRecord(istream& f, const int pos, Student& s)
{
    f.clear();                                          // скидаємо стару помилку потоку
    f.seekg((streamoff)pos * sizeof(Student), ios::beg); // переходимо на запис з номером pos
    f.read((char*)&s, sizeof(Student));                 // читаємо рівно один запис
    return (bool)f;                                     // true, якщо прочитати вдалося
}

int CountRecords(const string& fileName)
{
    ifstream f(fileName, ios::binary);
    if (!f) return 0;
    f.seekg(0, ios::end);                               // стаємо в кінець файлу
    return (int)(f.tellg() / (streamoff)sizeof(Student)); // розмір файлу / розмір запису
}

bool CreateFile(const string& fileName, const int N)
{
    ofstream f(fileName, ios::binary | ios::trunc);
    if (!f) return false;
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;
        Student s = ReadStudent();
        f.write((const char*)&s, sizeof(Student));
        cout << endl;
    }
    return (bool)f;
}

// ===================== вивід =====================
void PrintCell(const string& text, const int width, const bool alignLeft)
{
    // alignLeft = true: текст вліво (PadRight), false: вправо (PadLeft)
    cout << "| " << (alignLeft ? PadRight(text, width) : PadLeft(text, width)) << " ";
}

void PrintLine(const char symbol)
{
    // string(n, c) створює рядок із n однакових символів c
    cout << string(TableWidth(), symbol) << endl;
}

void PrintHeader()
{
    const string titles[9] = {
        "№", "Прізвище", "Курс", "Спеціальність", "Фізика",
        "Математика", "Програмування", "Чисельні методи", "Педагогіка"
    };
    PrintLine('=');
    for (int i = 0; i < 9; i++)
        PrintCell(titles[i], ColumnWidth(i), true);
    cout << "|" << endl;
    PrintLine('-');
}

void PrintRow(const Student& s, const int number)
{
    // номер стовпця, у якому виводиться третя оцінка
    int gradeColumn;
    switch (s.speciality)
    {
    case COMPUTER_SCIENCE: gradeColumn = 6; break;
    case INFORMATICS:      gradeColumn = 7; break;
    default:               gradeColumn = 8; break;
    }

    PrintCell(to_string(number), ColumnWidth(0), false);
    PrintCell(s.surname, ColumnWidth(1), true);
    PrintCell(to_string(s.course), ColumnWidth(2), false);
    PrintCell(specialityStr[s.speciality], ColumnWidth(3), true);
    PrintCell(to_string(s.physics), ColumnWidth(4), false);
    PrintCell(to_string(s.math), ColumnWidth(5), false);

    // третя оцінка лише у "своєму" стовпці, в інших порожньо
    for (int col = 6; col <= 8; col++)
        PrintCell(col == gradeColumn ? to_string(ThirdGrade(s)) : "", ColumnWidth(col), false);

    cout << "|" << endl;
}

bool PrintFile(const string& fileName)
{
    ifstream f(fileName, ios::binary);
    if (!f) return false;
    Student s;
    int i = 0;
    cout << "Список студентів групи" << endl;
    PrintHeader();
    // у пам'яті лише один студент: читаємо запис, друкуємо, читаємо наступний
    while (ReadRecord(f, i, s))
    {
        PrintRow(s, i + 1);
        i++;
    }
    PrintLine('=');
    cout << endl;
    return true;
}

// ===================== обчислення =====================
int ThirdGrade(const Student& s)
{
    return s.programming;
}

double AverageGrade(const Student& s)
{
    return (s.physics + s.math + ThirdGrade(s)) / 3.0;
}

int CountWithoutThrees(const string& fileName)
{
    ifstream f(fileName, ios::binary);
    if (!f) return -1;
    Student s;
    int count = 0;
    for (int i = 0; ReadRecord(f, i, s); i++)
        if (s.physics >= 4 && s.math >= 4 && ThirdGrade(s) >= 4)
            count++;
    return count;
}

double PercentAverageBelow4(const string& fileName)
{
    ifstream f(fileName, ios::binary);
    if (!f) return -1;
    int N = CountRecords(fileName);
    if (N == 0) return 0;
    Student s;
    int count = 0;
    for (int i = 0; ReadRecord(f, i, s); i++)
        if (AverageGrade(s) < 4)
            count++;
    return 100.0 * count / N;
}