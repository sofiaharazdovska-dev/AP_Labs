#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Функція, яка підраховує кількість символів '+', '-', '=' у файлі
int CountSigns(const char* fname) //передаємо назву файлу
{
    ifstream fin(fname); // відкриваємо файл для читання
    string s;
    int k = 0;
    while (getline(fin, s))
    {
        for (unsigned i = 0; i < s.length(); i++)
            if (s[i] == '+' || s[i] == '-' || s[i] == '=')
                k++;
    }
    return k;
}

int main()
{
    char fname[100];
    cout << "enter file name: ";
    cin >> fname;

    cout << "k(+-=) = " << CountSigns(fname) << endl;
    return 0;
}