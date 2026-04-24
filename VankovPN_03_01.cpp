// VankovPN_03_01.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>

#include <windows.h>

using namespace std;


HANDLE sem;
int mas[10] = {0};


DWORD WINAPI Fill(LPVOID) {
    for (int i = 0; i < 10; i++) {
        mas[i] = i;
        Sleep(500);
        ReleaseSemaphore(sem, 1, NULL);

    }
    return 0;
}


DWORD WINAPI print(LPVOID) {
    for (int i = 0; i < 9; i++) {
        WaitForSingleObject(sem, INFINITE);
        for (int i = 0; i < 10; i++) {
            cout << mas[i] << " ";
        }
        cout << endl;
    }
    return 0;
}


int main()
{
    setlocale(0, "ru");

    sem = CreateSemaphore(NULL, 0, 10, NULL);
    cout << "изначальные значения:" << endl;
    for (int i = 0; i < 10; i++) {
        cout << mas[i] << " ";
    }
    cout << endl;

    cout << "заполнение массива:" << endl;
    HANDLE h1;
    HANDLE h2;
    if (!(h1 = CreateThread(NULL, 0, Fill, NULL, 0, NULL)))
    {
        cout << GetLastError();
    }
    if (!(h2 = CreateThread(NULL, 0, print, NULL, 0, NULL)))
    {
        cout << GetLastError();
    }
 


    WaitForSingleObject(h1, INFINITE);
    WaitForSingleObject(h2, INFINITE);

    CloseHandle(h1);
    CloseHandle(h2);
    CloseHandle(sem);
    return 0;

}
