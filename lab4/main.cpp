// main.cpp - тестуюча програма для класу DvdPlayer (ЛР4)
// Виклики методів замінено на перевантажені оператори
// Вхідні дані (перелік дисків) читаються з файлу input.txt,
// усі результати виводяться на екран і у файл output.txt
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

// формує рядок з поточним станом плеєра (усі властивості)
string StateText(DvdPlayer& player)
{
    ostringstream s;
    s << "  Power: " << (player.GetPower() ? "ON" : "OFF")
      << " | Disc: " << (player.GetHasDisc() ? "YES" : "NO")
      << " | Tracks: " << player.GetTrackCount()
      << " | Active track: " << player.GetActiveTrack()
      << " | State: " << player.GetStateName() << "\n";
    return s.str();
}

// повідомлення про результат виконання операції
void Result(bool ok)
{
    if (ok) Show("  -> Done\n");
    else    Show("  -> Operation is not possible!\n");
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
    const int MAX_DISCS = 10;
    string discName[MAX_DISCS];
    int discTracks[MAX_DISCS];
    int discCount = 0;
    fin >> discCount;
    if (discCount > MAX_DISCS) discCount = MAX_DISCS;
    for (int i = 0; i < discCount; i++)
        fin >> discName[i] >> discTracks[i];
    fin.close();

    fout.open("output.txt");

    DvdPlayer player;   // створення об'єкта класу
    player.Reset();     // початкові значення

    Show("===== DVD player with overloaded operators (variant 9) =====\n");
    Show("Discs read from input.txt:\n");
    for (int i = 0; i < discCount; i++)
    {
        ostringstream s;
        s << "  " << i + 1 << ") " << discName[i] << " - " << discTracks[i] << " tracks\n";
        Show(s.str());
    }

    char key;
    do
    {
        cout << "\n----------------------------------------------\n";
        cout << "[1] Turn on      [2] Turn off\n";
        cout << "[3] Insert disc  [4] Eject disc\n";
        cout << "[5] Start play   [6] Finish play\n";
        cout << "[7] Change track [0] Exit\n";
        cout << "Your choice: ";
        string choice;
        cin >> choice;
        key = (choice.length() == 1) ? choice[0] : '?';

        switch (key)
        {
        case '1':
            Show("\n> player = true   (turn on)\n");
            player = true;
            break;
        case '2':
            Show("\n> player = false  (turn off)\n");
            player = false;
            break;
        case '3':
        {
            int n;
            cout << "Disc number (1-" << discCount << "): ";
            cin >> n;
            if (n < 1 || n > discCount)
            {
                Show("\n> Insert disc: wrong disc number!\n");
                break;
            }
            ostringstream s;
            s << "\n> player += " << discTracks[n - 1] << "  (insert disc \"" << discName[n - 1] << "\")\n";
            Show(s.str());
            player += discTracks[n - 1];
            break;
        }
        case '4':
            Show("\n> player -= 1  (eject disc)\n");
            player -= 1;
            break;
        case '5':
            Show("\n> ++player  (start play)\n");
            ++player;
            break;
        case '6':
            Show("\n> --player  (finish play)\n");
            --player;
            break;
        case '7':
        {
            int t;
            cout << "Track number: ";
            cin >> t;
            ostringstream s;
            s << "\n> player.ChangeTrack(" << t << ")\n";
            Show(s.str());
            Result(player.ChangeTrack(t));
            break;
        }
        case '0':
            Show("\n> Exit\n");
            break;
        default:
            cout << "Wrong choice!\n";
            continue;   // стан не виводимо, повертаємось до меню
        }
        // вивід поточного стану об'єкта
        if (key != '0')
            Show(StateText(player));
    } while (key != '0');

    fout.close();
    cout << "Results are saved to output.txt\n";
    return 0;
}
