// main.cpp - перевірка конструкторів класу DvdPlayer (ЛР3, завдання 1)
// Аргументи конструкторів читаються з файлу input.txt,
// результати виводяться на екран і у файл output.txt
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "dvdplayer.h"
using namespace std;

ofstream fout;   // файл для запису результатів

// вивід тексту одночасно на екран і у файл
void Show(string text)
{
    cout << text;
    fout << text;
}

// виводить назву об'єкта і всі його властивості
void ShowPlayer(string name, DvdPlayer& player)
{
    ostringstream s;
    s << name << ":\n"
      << "  Power: " << (player.GetPower() ? "ON" : "OFF")
      << " | Disc: " << (player.GetHasDisc() ? "YES" : "NO")
      << " | Tracks: " << player.GetTrackCount()
      << " | Active track: " << player.GetActiveTrack()
      << " | State: " << player.GetStateName() << "\n";
    Show(s.str());
}

int main()
{
    // ----- читання аргументів конструкторів з файлу -----
    ifstream fin("input.txt");
    if (!fin)
    {
        cout << "Cannot open file input.txt!\n";
        return 1;
    }
    bool powerB, powerC;
    int tracksC;
    fin >> powerB;            // аргумент для конструктора з 1 аргументом
    fin >> powerC >> tracksC; // аргументи для конструктора з 2 аргументами
    fin.close();

    fout.open("output.txt");
    Show("===== Constructors of class DvdPlayer =====\n\n");

    // 1) конструктор за замовчуванням
    DvdPlayer a;
    ShowPlayer("Object A - default constructor DvdPlayer()", a);

    // 2) конструктор ініціалізації з одним аргументом
    DvdPlayer b(powerB);
    ShowPlayer("Object B - constructor DvdPlayer(power)", b);

    // 3) конструктор ініціалізації з двома аргументами
    DvdPlayer c(powerC, tracksC);
    ShowPlayer("Object C - constructor DvdPlayer(power, tracks)", c);

    // 4) конструктор копіювання (копія об'єкта C)
    DvdPlayer d(c);
    ShowPlayer("Object D - copy constructor DvdPlayer(C)", d);

    // перевірка, що копія є незалежним об'єктом:
    // змінюємо лише об'єкт C
    Show("\nChanging only object C: StartPlay(), FinishPlay(), StartPlay()\n");
    c.StartPlay();
    c.FinishPlay();
    c.StartPlay();
    ShowPlayer("Object C after changes", c);
    ShowPlayer("Object D (copy) is not changed", d);

    // методи класу працюють для об'єктів, створених будь-яким конструктором
    Show("\nObject B: InsertDisc(5), ChangeTrack(4), StartPlay()\n");
    b.InsertDisc(5);
    b.ChangeTrack(4);
    b.StartPlay();
    ShowPlayer("Object B after changes", b);

    fout.close();
    cout << "\nResults are saved to output.txt\n";
    return 0;
}
