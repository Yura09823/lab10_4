#include <iostream>
#include <fstream>
#include <iomanip>
#include <windows.h>

using namespace std;

void CreateMatrix(const char* fname) {
    ofstream fout(fname);
    int n, m;
    cout << "Введіть розміри матриці (рядки стовпці): ";
    cin >> n >> m;
    fout << n << " " << m << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            double val;
            cout << "[" << i << "][" << j << "] = ";
            cin >> val;
            fout << val << " ";
        }
        fout << endl;
    }
    fout.close();
}

void PrintMatrix(const char* fname) {
    ifstream fin(fname);
    if (!fin.is_open()) {
        cout << "Помилка: файл " << fname << " не знайдено." << endl;
        return;
    }
    int n, m;
    fin >> n >> m;
    cout << "Матриця " << fname << " (" << n << "x" << m << "):" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            double val;
            fin >> val;
            cout << setw(8) << val;
        }
        cout << endl;
    }
    fin.close();
}

double GetElement(const char* fname, int row, int col) {
    ifstream fin(fname);
    int n, m;
    fin >> n >> m;
    double val = 0;
    for (int i = 0; i <= row; i++) {
        for (int j = 0; j < m; j++) {
            fin >> val;
            if (i == row && j == col) {
                fin.close();
                return val;
            }
        }
    }
    fin.close();
    return 0;
}

bool MultiplyMatrices(const char* f1, const char* f2, const char* fres) {
    ifstream fin1(f1), fin2(f2);
    if (!fin1.is_open() || !fin2.is_open()) return false;

    int n1, m1, n2, m2;
    fin1 >> n1 >> m1;
    fin2 >> n2 >> m2;
    fin1.close(); fin2.close();

    if (m1 != n2) return false; 

    ofstream fout(fres);
    fout << n1 << " " << m2 << endl;

    for (int i = 0; i < n1; i++) {
        for (int j = 0; j < m2; j++) {
            double sum = 0;
            for (int k = 0; k < m1; k++) {
                
                sum += GetElement(f1, i, k) * GetElement(f2, k, j);
            }
            fout << sum << " ";
        }
        fout << endl;
    }
    fout.close();
    return true;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fileA[100], fileB[100], fileRes[100];
    int choice;

    cout << "Введіть ім'я файлу для матриці А: "; cin >> fileA;
    cout << "Введіть ім'я файлу для матриці B: "; cin >> fileB;
    cout << "Введіть ім'я файлу для результату: "; cin >> fileRes;

    do {
        cout << "1. Створити/переписати матрицю А" << endl;
        cout << "2. Створити/переписати матрицю B" << endl;
        cout << "3. Виконати множення А * B" << endl;
        cout << "4. Переглянути вміст файлів" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: "; cin >> choice;

        switch (choice) {
        case 1: CreateMatrix(fileA); break;
        case 2: CreateMatrix(fileB); break;
        case 3:
            if (MultiplyMatrices(fileA, fileB, fileRes))
                cout << " Результат у файлі " << fileRes << endl;
            else
                cout << "Помилка: неможливо помножити матриці або файли не існують." << endl;
            break;
        case 4:
            PrintMatrix(fileA);
            PrintMatrix(fileB);
            PrintMatrix(fileRes);
            break;
        }
    } while (choice != 0);

    return 0;
}