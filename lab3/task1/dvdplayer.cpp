// dvdplayer.cpp - реалізація методів класу DvdPlayer
#include "dvdplayer.h"

// конструктор за замовчуванням: плеєр вимкнений, диску немає
DvdPlayer::DvdPlayer()
{
    Reset();
}

// конструктор ініціалізації з одним аргументом:
// задає стан живлення, диску немає
DvdPlayer::DvdPlayer(bool powerOn)
{
    Reset();
    power = powerOn;
}

// конструктор ініціалізації з двома аргументами:
// задає стан живлення і встановлює диск із заданою кількістю треків
DvdPlayer::DvdPlayer(bool powerOn, int tracks)
{
    Reset();
    power = powerOn;
    if (tracks >= 1)
    {
        hasDisc = true;
        trackCount = tracks;
        activeTrack = 1;
        SetState(IDLE);
    }
}

// конструктор копіювання: створює точну копію іншого плеєра
DvdPlayer::DvdPlayer(const DvdPlayer& other)
{
    power = other.power;
    hasDisc = other.hasDisc;
    trackCount = other.trackCount;
    activeTrack = other.activeTrack;
    state = other.state;
}

// ... далі — SetState, Reset, TurnOn, TurnOff, InsertDisc, EjectDisc,
//     StartPlay, FinishPlay, ChangeTrack (без змін, див. ЛР2)
