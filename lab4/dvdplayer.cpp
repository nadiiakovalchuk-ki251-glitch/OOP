// ===== перевантажені оператори =====

// "=" з true/false: вмикання (true) або вимикання (false)
// (оператор "=" може бути перевантажений лише як метод класу)
DvdPlayer& DvdPlayer::operator=(bool on)
{
    if (on) TurnOn();
    else    TurnOff();
    return *this;
}

// "+=" з числом: встановлення диску із заданою кількістю треків
DvdPlayer& DvdPlayer::operator+=(int tracks)
{
    InsertDisc(tracks);
    return *this;
}

// префіксний "++": старт програвання
DvdPlayer& DvdPlayer::operator++()
{
    StartPlay();
    return *this;
}

// префіксний "--": завершення програвання
DvdPlayer& DvdPlayer::operator--()
{
    FinishPlay();
    return *this;
}

// "-=" з числом (дружня функція): витягнення диску;
// число - кількість дисків, які треба витягти
// (у плеєрі може бути лише один диск, тому достатньо count > 0)
DvdPlayer& operator-=(DvdPlayer& player, int count)
{
    if (count > 0)
        player.EjectDisc();
    return player;
}
