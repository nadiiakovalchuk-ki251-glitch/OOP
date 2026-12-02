// dvdplayer.cpp - реалізація методів класу DvdPlayer
#include "dvdplayer.h"

// закритий метод: встановлює заданий стан програвача
void DvdPlayer::SetState(PlayerState newState)
{
    state = newState;
}

// початкові значення: плеєр вимкнений, диску немає
void DvdPlayer::Reset()
{
    power = false;
    hasDisc = false;
    trackCount = 0;
    activeTrack = 0;
    SetState(NO_DISC);
}

// вмикання: встановлює відповідний стан
void DvdPlayer::TurnOn()
{
    power = true;
}

// вимикання: встановлює відповідний стан,
// якщо йшло програвання - програвач зупиняється
void DvdPlayer::TurnOff()
{
    power = false;
    if (state == PLAYING)
        SetState(IDLE);
}

// встановлення диску із заданою кількістю треків
// (можливо лише в увімкненому стані і якщо диску ще немає)
bool DvdPlayer::InsertDisc(int tracks)
{
    if (!power || hasDisc || tracks < 1)
        return false;
    hasDisc = true;
    trackCount = tracks;
    activeTrack = 1;
    SetState(IDLE);
    return true;
}

// витягнення диску
bool DvdPlayer::EjectDisc()
{
    if (!power || !hasDisc)
        return false;
    hasDisc = false;
    trackCount = 0;
    activeTrack = 0;
    SetState(NO_DISC);
    return true;
}

// старт програвання: запускає програвач
// (якщо плеєр увімкнений, є диск і програвач у стані простою)
bool DvdPlayer::StartPlay()
{
    if (!power || !hasDisc || state != IDLE)
        return false;
    SetState(PLAYING);
    return true;
}

// завершення програвання: збільшує номер треку на одиницю
// та зупиняє програвач; якщо трек був останнім - "кінець диску"
bool DvdPlayer::FinishPlay()
{
    if (state != PLAYING)
        return false;
    if (activeTrack < trackCount)
    {
        activeTrack++;
        SetState(IDLE);
    }
    else
    {
        SetState(END_OF_DISC);
    }
    return true;
}

// зміна треку: зупиняє програвач і встановлює заданий номер треку
bool DvdPlayer::ChangeTrack(int track)
{
    if (!power || !hasDisc || track < 1 || track > trackCount)
        return false;
    activeTrack = track;
    SetState(IDLE);
    return true;
}
