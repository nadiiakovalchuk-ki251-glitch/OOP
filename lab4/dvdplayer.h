// dvdplayer.h - оголошення класу "DVD-плеєр для домашнього кінотеатру"
#ifndef DVDPLAYER_H
#define DVDPLAYER_H

// можливі стани програвача
enum PlayerState { NO_DISC, IDLE, PLAYING, END_OF_DISC };

// назви станів (для виводу на екран і у файл)
const char PlayerStateName[4][12] = { "NO DISC", "IDLE", "PLAYING", "END OF DISC" };

class DvdPlayer
{
private:
    // ----- властивості (закриті, доступ лише через методи) -----
    bool power;          // стан: true - увімкнено, false - вимкнено
    bool hasDisc;        // наявність диску
    int trackCount;      // кількість треків на диску (X)
    int activeTrack;     // активний трек (1 ... X), 0 - якщо диску немає
    PlayerState state;   // стан програвача

    // закритий метод зміни стану (використовується лише іншими методами)
    void SetState(PlayerState newState);

public:
    // ініціалізація властивостей початковими значеннями
    void Reset();

    // вмикання / вимикання
    void TurnOn();
    void TurnOff();

    // встановлення / витягнення диску
    bool InsertDisc(int tracks);
    bool EjectDisc();

    // старт / завершення програвання
    bool StartPlay();
    bool FinishPlay();

    // зміна треку
    bool ChangeTrack(int track);

    // методи читання властивостей (inline-реалізація)
    bool GetPower()       { return power; }
    bool GetHasDisc()     { return hasDisc; }
    int  GetTrackCount()  { return trackCount; }
    int  GetActiveTrack() { return activeTrack; }
    PlayerState GetState() { return state; }
    const char* GetStateName() { return PlayerStateName[state]; }

    // ----- перевантажені оператори (методи класу) -----
    DvdPlayer& operator=(bool on);     // "=" true/false - вмикання/вимикання
    DvdPlayer& operator+=(int tracks); // "+=" число - встановлення диску
    DvdPlayer& operator++();           // префіксний "++" - старт програвання
    DvdPlayer& operator--();           // префіксний "--" - завершення програвання

    // ----- перевантажений оператор (дружня функція) -----
    // "-=" число - витягнення диску
    friend DvdPlayer& operator-=(DvdPlayer& player, int count);
};

#endif
