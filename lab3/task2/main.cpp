// main.cpp - тестування класу RegisterRing (ЛР3, завдання 2)
// Вхідні дані читаються з файлу input.txt,
// результати виводяться на екран і у файл output.txt
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "ring.h"
using namespace std;

ofstream fout;   // файл для запису результатів

// вивід тексту одночасно на екран і у файл
void Show(string text)
{
    cout << text;
    fout << text;
}

// виводить усі регістри кільця; вихідний регістр позначено < >
void ShowRing(string name, const RegisterRing& ring)
{
    ostringstream s;
    s << name << " (length " << ring.GetLength()
      << ", output register " << ring.GetOutIndex() << "):\n  ";
    if (ring.GetLength() == 0)
        s << "empty";
    for (int i = 0; i < ring.GetLength(); i++)
    {
        if (i == ring.GetOutIndex())
            s << "<" << ring.GetRegister(i) << "> ";
        else
            s << "[" << ring.GetRegister(i) << "] ";
    }
    s << "\n";
    Show(s.str());
}

// виводить кількість існуючих об'єктів класу
void ShowCount()
{
    ostringstream s;
    s << "Objects of class RegisterRing now: " << RegisterRing::GetObjectCount() << "\n";
    Show(s.str());
}

int main()
{
    // ----- читання вхідних даних з файлу -----
    ifstream fin("input.txt");
    if (!fin)
    {
        cout << "Cannot open file input.txt!\n";
        return 1;
    }
    int len1;            // для конструктора з 1 аргументом
    int len2, out2;      // для конструктора з 2 аргументами
    int len3, out3;      // для конструктора з 3 аргументами
    const int MAX = 100;
    int values[MAX];     // масив значень для конструктора з 3 аргументами
    fin >> len1;
    fin >> len2 >> out2;
    fin >> len3 >> out3;
    if (len3 > MAX) len3 = MAX;
    for (int i = 0; i < len3; i++)
        fin >> values[i];
    fin.close();

    fout.open("output.txt");
    Show("===== Dynamic register ring (variant 9) =====\n\n");

    // ----- створення об'єктів різними конструкторами -----
    RegisterRing r1;                         // за замовчуванням
    RegisterRing r2(len1);                   // 1 аргумент
    RegisterRing r3(len2, out2);             // 2 аргументи
    RegisterRing r4(len3, out3, values);     // 3 аргументи
    RegisterRing r5(r4);                     // копіювання

    ShowRing("R1 = RegisterRing()", r1);
    ShowRing("R2 = RegisterRing(len)", r2);
    ShowRing("R3 = RegisterRing(len, out)", r3);
    ShowRing("R4 = RegisterRing(len, out, array)", r4);
    ShowRing("R5 = RegisterRing(R4) - copy", r5);
    ShowCount();

    // ----- запис вихідного регістра -----
    Show("\nR4.SetOutput(99), R3.SetOutput(7):\n");
    r4.SetOutput(99);
    r3.SetOutput(7);
    ShowRing("R4", r4);
    ShowRing("R3", r3);
    ShowRing("R5 (copy of R4 is not changed - deep copy)", r5);

    // ----- читання вихідного регістра -----
    ostringstream s;
    s << "\nR4.GetOutput() = " << r4.GetOutput() << "\n";
    Show(s.str());

    // ----- обертання кільця -----
    Show("\nR4.RotateClockwise():\n");
    r4.RotateClockwise();
    ShowRing("R4", r4);

    Show("\nR4.RotateCounterClockwise() two times:\n");
    r4.RotateCounterClockwise();
    r4.RotateCounterClockwise();
    ShowRing("R4", r4);

    // ----- перевірка роботи деструктора -----
    Show("\nCreating temporary object inside a block { }:\n");
    {
        RegisterRing temp(3, 1);
        ShowRing("Temp", temp);
        ShowCount();
    }   // тут для temp автоматично викликається деструктор
    Show("After the block (destructor of Temp was called):\n");
    ShowCount();

    // динамічне створення і знищення об'єкта
    Show("\nDynamic object: new RegisterRing(4) ... delete\n");
    RegisterRing* p = new RegisterRing(4);
    ShowCount();
    delete p;   // виклик деструктора
    ShowCount();

    fout.close();
    cout << "\nResults are saved to output.txt\n";
    return 0;
}
