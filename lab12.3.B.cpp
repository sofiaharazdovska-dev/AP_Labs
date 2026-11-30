#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <limits>
using namespace std;

// Лабораторна 10.3, Рівень В, варіант 2.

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
// Ці п'ять функцій потрібні лише для рівної таблиці: звичайний setw рахує байти,
// а кирилична літера в UTF-8 це 2 байти, тому таблиця "пливла" б.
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

// ---------- робота з файлами (записи читаються й пишуться за номером) ----------
// fileName - ім'я основного файлу, indexName - ім'я індексного файлу,
// f, g - відкриті файлові потоки, pos - номер запису у файлі (нумерація з 0).
// Будує ім'я індексного файлу: до імені основного дописує ".idx"
string MakeIndexName(const string& fileName);
// Повертає кількість елементів розміру itemSize у файлі (розмір файлу / розмір запису)
int CountItems(istream& f, const size_t itemSize);
// Перевіряє, що файл існує і в ньому є хоча б один елемент
bool FileHasItems(const string& fileName, const size_t itemSize);
// Читає зі файлу студента з номером pos; повертає false, якщо прочитати не вдалося
bool ReadRecord(istream& f, const int pos, Student& s);
// Записує студента s у файл на місце з номером pos; повертає false при помилці
bool WriteRecord(ostream& f, const int pos, const Student& s);
// Читає з індексного файлу число з номером pos (номер запису в основному файлі)
bool ReadIndex(istream& f, const int pos, int& value);
// Записує в індексний файл число value на місце з номером pos
bool WriteIndex(ostream& f, const int pos, const int value);

// ---------- основні дії ----------
// Створює файл: вводить N студентів з клавіатури й записує їх у файл
bool CreateFile(const string& fileName, const int N);
// Виводить увесь файл на екран у вигляді таблиці (читає студентів по одному)
bool PrintFile(const string& fileName);
// Повертає true, якщо студенти a і b стоять у неправильному порядку
// для фізичного впорядкування (курс, спеціальність - зростання, прізвище - спадання)
bool IsWrongOrder(const Student& a, const Student& b);
// Фізично впорядковує файл методом "бульбашки" (міняє записи місцями у файлі)
bool SortFile(const string& fileName);
// Порівнює двох студентів за ключами (курс, спеціальність, прізвище - усе за зростанням);
// повертає -1, 0 або 1
int CompareByKey(const Student& a, const Student& b);
// Створює індексний файл і заповнює його числами 0, 1, 2, ... N-1
bool InitIndexFile(const string& fileName, const string& indexName);
// Впорядковує числа в індексному файлі за ключами; основний файл не змінюється
bool SortIndexFile(const string& fileName, const string& indexName);
// Виводить студентів у порядку, який задає індексний файл
bool PrintIndexed(const string& fileName, const string& indexName);
// Бінарний пошук по індексному файлу; повертає номер запису в основному файлі
// (з 0) або -1, якщо такого студента немає
int BinSearch(const string& fileName, const string& indexName,
              const string& surname, const int course, const Speciality speciality);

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

int main()
{
    // ім'я файлу вводиться з клавіатури
    string fileName = ReadString("Введіть ім'я файлу (наприклад, students.dat): ", 100);
    string indexName = MakeIndexName(fileName);

    bool indexReady = false; // чи актуальний індексний файл
    int menuItem;
    int found;

    do {
        cout << endl << endl;
        cout << "Виберіть дію:" << endl << endl;
        cout << " [1] - створення файлу (введення даних з клавіатури)" << endl;
        cout << " [2] - вивід файлу на екран" << endl;
        cout << " [3] - фізичне впорядкування файлу (курс, спеціальність, прізвище за спаданням)" << endl;
        cout << " [4] - побудова індексного файлу" << endl;
        cout << " [5] - вивід даних за індексним файлом" << endl;
        cout << " [6] - бінарний пошук студента (прізвище, курс, спеціальність)" << endl << endl;
        cout << " [0] - вихід та завершення роботи програми" << endl << endl;
        menuItem = ReadInt("Введіть значення: ", 0, 6);
        cout << endl;

        // без даних пункти 2-6 не мають сенсу
        if (menuItem >= 2 && !FileHasItems(fileName, sizeof(Student)))
        {
            cout << "Файл порожній або не існує. Спочатку створіть його (пункт 1)." << endl;
            continue;
        }
        if ((menuItem == 5 || menuItem == 6) && !indexReady)
        {
            cout << "Спочатку побудуйте індексний файл (пункт 4)." << endl;
            continue;
        }

        switch (menuItem)
        {
        case 1:
        {
            int N = ReadInt("Введіть кількість студентів N: ", 1, 1000);
            if (CreateFile(fileName, N))
                cout << "Файл створено." << endl;
            else
                cout << "Помилка: не вдалося записати файл." << endl;
            indexReady = false;
            break;
        }
        case 2:
            if (!PrintFile(fileName))
                cout << "Помилка: не вдалося прочитати файл." << endl;
            break;
        case 3:
            if (SortFile(fileName))
                cout << "Файл впорядковано." << endl;
            else
                cout << "Помилка: не вдалося впорядкувати файл." << endl;
            indexReady = false; // позиції студентів змінились
            break;
        case 4:
            if (InitIndexFile(fileName, indexName) && SortIndexFile(fileName, indexName))
            {
                indexReady = true;
                cout << "Індексний файл " << indexName << " побудовано." << endl;
            }
            else
                cout << "Помилка: не вдалося побудувати індексний файл." << endl;
            break;
        case 5:
            if (!PrintIndexed(fileName, indexName))
                cout << "Помилка: не вдалося прочитати файли." << endl;
            break;
        case 6:
        {
            cout << "Введіть ключі пошуку:" << endl;
            string surname = ReadString("  прізвище: ", SURNAME_LEN - 1);
            int course = ReadInt("  курс (1-6): ", 1, 6);
            Speciality speciality = ReadSpeciality();
            cout << endl;
            if ((found = BinSearch(fileName, indexName, surname, course, speciality)) != -1)
                cout << "Так, такий студент навчається (позиція " << found + 1
                     << " у файлі)." << endl;
            else
                cout << "Такого студента не знайдено." << endl;
            break;
        }
        case 0:
            break;
        default:
            cout << "Ви ввели помилкове значення! "
                    "Слід ввести число - номер вибраного пункту меню" << endl;
        }
    } while (menuItem != 0);

    return 0;
}

// ===================== допоміжні функції =====================
size_t Utf8Length(const string& s)
{
    size_t len = 0;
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
    static const int widths[9] = { 3, 15, 4, 23, 6, 10, 13, 15, 10 };
    return widths[col];
}

int TableWidth()
{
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
        if (cin >> value && value >= minValue && value <= maxValue)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Помилка: введіть ціле число від " << minValue
             << " до " << maxValue << "." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// рядок не порожній і не довший за maxBytes байтів (щоб влізти в char[])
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
    return (Speciality)ReadInt("  введіть номер спеціальності: ", 0, 4);
}

// Вводить дані одного студента з клавіатури і повертає їх як структуру
Student ReadStudent()
{
    Student s = {}; // обнулення, щоб у файл не потрапило сміття
    string surname = ReadString("  прізвище: ", SURNAME_LEN - 1);
    strcpy(s.surname, surname.c_str());
    s.course = ReadInt("  курс (1-6): ", 1, 6);
    s.speciality = ReadSpeciality();
    s.physics = ReadInt("  оцінка з фізики (0-100): ", 0, 100);
    s.math = ReadInt("  оцінка з математики (0-100): ", 0, 100);

    switch (s.speciality)
    {  
         s.programming = ReadInt("  оцінка з програмування (0-100): ", 0, 100);
        break;
    }
            return s;
        }

// ===================== робота з файлами =====================
// ім'я індексного файлу: до імені основного дописуємо ".idx"
string MakeIndexName(const string& fileName)
{
    return fileName + ".idx";
}

// скільки елементів розміру itemSize міститься у файлі
int CountItems(istream& f, const size_t itemSize)
{
    f.clear();                            // скидаємо стан помилки потоку
    f.seekg(0, ios::end);                 // ставимо позицію в кінець файлу
    return (int)(f.tellg() / (streamoff)itemSize); // розмір файлу / розмір запису
}

bool FileHasItems(const string& fileName, const size_t itemSize)
{
    ifstream f(fileName, ios::binary);
    return f && CountItems(f, itemSize) > 0;
}

// читає запис з номером pos (нумерація з 0): спочатку переходимо на потрібне місце
bool ReadRecord(istream& f, const int pos, Student& s)
{
    f.clear();
    f.seekg((streamoff)pos * sizeof(Student), ios::beg);
    f.read((char*)&s, sizeof(Student));
    return (bool)f;
}

bool WriteRecord(ostream& f, const int pos, const Student& s)
{
    f.clear();
    f.seekp((streamoff)pos * sizeof(Student), ios::beg);
    f.write((const char*)&s, sizeof(Student));
    return (bool)f;
}

bool ReadIndex(istream& f, const int pos, int& value)
{
    f.clear();
    f.seekg((streamoff)pos * sizeof(int), ios::beg);
    f.read((char*)&value, sizeof(int));
    return (bool)f;
}

bool WriteIndex(ostream& f, const int pos, const int value)
{
    f.clear();
    f.seekp((streamoff)pos * sizeof(int), ios::beg);
    f.write((const char*)&value, sizeof(int));
    return (bool)f;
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
    cout << "| " << (alignLeft ? PadRight(text, width) : PadLeft(text, width)) << " ";
}

void PrintLine(const char symbol)
{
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

    // третя оцінка лише у "своєму" стовпці (усі поля об'єднання - це одне й те саме число)
    for (int col = 6; col <= 8; col++)
        PrintCell(col == gradeColumn ? to_string(s.programming) : "", ColumnWidth(col), false);

    cout << "|" << endl;
}

// читаємо файл запис за записом - у пам'ять потрапляє лише один студент
bool PrintFile(const string& fileName)
{
    ifstream f(fileName, ios::binary);
    if (!f) return false;
    Student s;
    int i = 0;
    cout << "Список студентів групи" << endl;
    PrintHeader();
    while (ReadRecord(f, i, s))
    {
        PrintRow(s, i + 1);
        i++;
    }
    PrintLine('=');
    cout << endl;
    return true;
}

bool PrintIndexed(const string& fileName, const string& indexName)
{
    ifstream f(fileName, ios::binary);
    ifstream g(indexName, ios::binary);
    if (!f || !g) return false;
    Student s;
    int pos, i = 0;
    cout << "Список студентів (індексне впорядкування; № - позиція у файлі)" << endl;
    PrintHeader();
    // i-те число індексного файлу - номер запису в основному файлі
    while (ReadIndex(g, i, pos) && ReadRecord(f, pos, s))
    {
        PrintRow(s, pos + 1);
        i++;
    }
    PrintLine('=');
    cout << endl;
    return true;
}

// ===================== впорядкування =====================
// true, якщо a і b стоять у неправильному порядку для фізичного впорядкування:
// курс - за зростанням, спеціальність (за назвою) - за зростанням,
// прізвище - за спаданням
bool IsWrongOrder(const Student& a, const Student& b)
{
    if (a.course != b.course)
        return a.course > b.course;
    int c = specialityStr[a.speciality].compare(specialityStr[b.speciality]);
    if (c != 0)
        return c > 0;
    return strcmp(a.surname, b.surname) < 0;
}

// фізичне впорядкування: метод "бульбашки" просто у файлі.
// Читаємо двох сусідів, а якщо вони стоять неправильно - записуємо їх навхрест.
bool SortFile(const string& fileName)
{
    fstream f(fileName, ios::in | ios::out | ios::binary);
    if (!f) return false;
    int N = CountItems(f, sizeof(Student));
    Student a, b;
    for (int i0 = 0; i0 < N - 1; i0++)
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
        {
            if (!ReadRecord(f, i1, a) || !ReadRecord(f, i1 + 1, b))
                return false;
            if (IsWrongOrder(a, b))
            {
                WriteRecord(f, i1, b);
                WriteRecord(f, i1 + 1, a);
            }
        }
    return true;
}

// порівняння за ключами: курс, назва спеціальності, прізвище (усе за зростанням)
// повертає -1, 0 або 1
int CompareByKey(const Student& a, const Student& b)
{
    if (a.course != b.course)
        return a.course < b.course ? -1 : 1;
    int c = specialityStr[a.speciality].compare(specialityStr[b.speciality]);
    if (c != 0)
        return c < 0 ? -1 : 1;
    c = strcmp(a.surname, b.surname);
    if (c != 0)
        return c < 0 ? -1 : 1;
    return 0;
}

// створює індексний файл: числа 0, 1, 2, ... N-1 (поки що за порядком у файлі)
bool InitIndexFile(const string& fileName, const string& indexName)
{
    ifstream f(fileName, ios::binary);
    if (!f) return false;
    int N = CountItems(f, sizeof(Student));
    ofstream g(indexName, ios::binary | ios::trunc);
    if (!g) return false;
    for (int i = 0; i < N; i++)
        g.write((const char*)&i, sizeof(int));
    return (bool)g;
}

// індексне впорядкування: основний файл НЕ змінюється,
// впорядковуються лише числа в індексному файлі
bool SortIndexFile(const string& fileName, const string& indexName)
{
    ifstream f(fileName, ios::binary);
    fstream g(indexName, ios::in | ios::out | ios::binary);
    if (!f || !g) return false;
    int N = CountItems(g, sizeof(int));
    Student a, b;
    int ia, ib;
    for (int i0 = 0; i0 < N - 1; i0++)
        for (int i1 = 0; i1 < N - i0 - 1; i1++)
        {
            if (!ReadIndex(g, i1, ia) || !ReadIndex(g, i1 + 1, ib))
                return false;
            if (!ReadRecord(f, ia, a) || !ReadRecord(f, ib, b))
                return false;
            if (CompareByKey(a, b) > 0)
            {
                WriteIndex(g, i1, ib);
                WriteIndex(g, i1 + 1, ia);
            }
        }
    return true;
}

// бінарний пошук по індексному файлу; повертає номер запису в основному файлі
// (з 0) або -1, якщо студента не знайдено
int BinSearch(const string& fileName, const string& indexName,
              const string& surname, const int course, const Speciality speciality)
{
    ifstream f(fileName, ios::binary);
    ifstream g(indexName, ios::binary);
    if (!f || !g) return -1;

    Student key = {};
    strcpy(key.surname, surname.c_str());
    key.course = course;
    key.speciality = speciality;

    Student cur;
    int pos;
    int L = 0, R = CountItems(g, sizeof(int)) - 1, m;
    while (L <= R)
    {
        m = (L + R) / 2;
        if (!ReadIndex(g, m, pos) || !ReadRecord(f, pos, cur))
            return -1;
        int c = CompareByKey(cur, key);
        if (c == 0)
            return pos;
        if (c < 0)
            L = m + 1;   // середній менший за шуканого: шукаємо правіше
        else
            R = m - 1;   // середній більший: шукаємо лівіше
    }
    return -1;
}