// ring.cpp - реалізація методів класу RegisterRing
#include "ring.h"

// початкове значення лічильника об'єктів
int RegisterRing::objectCount = 0;

// виділення пам'яті під len регістрів і заповнення їх нулями
void RegisterRing::Create(int len)
{
    if (len < 1)
    {
        length = 0;
        data = nullptr;
        return;
    }
    length = len;
    data = new int[length];
    for (int i = 0; i < length; i++)
        data[i] = 0;
}

// звільнення пам'яті
void RegisterRing::Destroy()
{
    delete[] data;
    data = nullptr;
    length = 0;
}

// конструктор за замовчуванням: порожнє кільце
RegisterRing::RegisterRing()
{
    length = 0;
    outIndex = 0;
    data = nullptr;
    objectCount++;
}

// конструктор з одним аргументом: кільце заданої довжини,
// вихідний регістр - нульовий елемент
RegisterRing::RegisterRing(int len)
{
    Create(len);
    outIndex = 0;
    objectCount++;
}

// конструктор з двома аргументами: кільце заданої довжини
// і заданий номер вихідного регістра
RegisterRing::RegisterRing(int len, int out)
{
    Create(len);
    if (out >= 0 && out < length)
        outIndex = out;
    else
        outIndex = 0;   // некоректний номер - беремо нульовий
    objectCount++;
}

// конструктор з трьома аргументами: додатково заповнює кільце
// значеннями із заданого масиву
RegisterRing::RegisterRing(int len, int out, const int* values)
{
    Create(len);
    if (out >= 0 && out < length)
        outIndex = out;
    else
        outIndex = 0;
    for (int i = 0; i < length; i++)
        data[i] = values[i];
    objectCount++;
}

// конструктор копіювання: глибоке копіювання
// (виділяється НОВА пам'ять і копіюються значення)
RegisterRing::RegisterRing(const RegisterRing& other)
{
    Create(other.length);
    outIndex = other.outIndex;
    for (int i = 0; i < length; i++)
        data[i] = other.data[i];
    objectCount++;
}

// деструктор: звільняє динамічну пам'ять
RegisterRing::~RegisterRing()
{
    Destroy();
    objectCount--;
}

// читання регістра з номером index (0 - якщо номер некоректний)
int RegisterRing::GetRegister(int index) const
{
    if (index >= 0 && index < length)
        return data[index];
    return 0;
}

// читання вихідного регістра
int RegisterRing::GetOutput() const
{
    if (length == 0) return 0;
    return data[outIndex];
}

// запис значення у вихідний регістр
void RegisterRing::SetOutput(int value)
{
    if (length > 0)
        data[outIndex] = value;
}

// обертання за годинниковою стрілкою:
// кожне значення переходить у наступний регістр (i -> i+1),
// значення з останнього регістра переходить у нульовий
void RegisterRing::RotateClockwise()
{
    if (length < 2) return;
    int last = data[length - 1];
    for (int i = length - 1; i > 0; i--)
        data[i] = data[i - 1];
    data[0] = last;
}

// обертання проти годинникової стрілки:
// кожне значення переходить у попередній регістр (i -> i-1),
// значення з нульового регістра переходить в останній
void RegisterRing::RotateCounterClockwise()
{
    if (length < 2) return;
    int first = data[0];
    for (int i = 0; i < length - 1; i++)
        data[i] = data[i + 1];
    data[length - 1] = first;
}
