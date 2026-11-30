#include <stdio.h>t

// Функція, яка підраховує кількість символів '+', '-', '=' у файлі
int CountSigns(const char* fname)
{
    FILE* fin = fopen(fname, "r"); // відкриваємо файл для читання через команду fopen
    if (fin == NULL)
        return -1; // файл не вдалося відкрити

    int k = 0;
    int ch;
    while ((ch = fgetc(fin)) != EOF) // читаємо файл символ за символом
    {
        if (ch == '+' || ch == '-' || ch == '=')
            k++;
    }

    fclose(fin); // закриваємо файл після завершення роботи вручну 
    return k;
}

int main()
{
    char fname[100];
    printf("enter file name: "); // printf замість cout
    scanf("%99s", fname); // обмежуємо введення до 99 символів, щоб уникнути переповнення буфера, scsnf замість cin

    int result = CountSigns(fname);
    if (result == -1)
        printf("Cannot open file %s\n", fname); //
    else
        printf("k(+-=) = %d\n", result);

    return 0;
}