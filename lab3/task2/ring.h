// ring.h - оголошення класу "Динамічне регістрове кільце"
#ifndef RING_H
#define RING_H

class RegisterRing
{
private:
    int length;      // довжина кільця (кількість регістрів)
    int outIndex;    // номер вихідного регістра (доступного для запису)
    int* data;       // динамічний масив регістрів

    static int objectCount;   // кількість існуючих об'єктів класу

    // закриті допоміжні методи роботи з пам'яттю
    void Create(int len);     // виділення пам'яті і заповнення нулями
    void Destroy();           // звільнення пам'яті

public:
    // ----- конструктори і деструктор -----
    RegisterRing();                                // за замовчуванням
    RegisterRing(int len);                         // 1 аргумент
    RegisterRing(int len, int out);                // 2 аргументи
    RegisterRing(int len, int out, const int* values); // 3 аргументи
    RegisterRing(const RegisterRing& other);       // копіювання
    ~RegisterRing();                               // деструктор

    // ----- методи -----
    int GetLength() const   { return length; }
    int GetOutIndex() const { return outIndex; }
    int GetRegister(int index) const;   // читання регістра з номером index
    int GetOutput() const;              // читання вихідного регістра
    void SetOutput(int value);          // запис вихідного регістра
    void RotateClockwise();             // обертання за годинниковою стрілкою
    void RotateCounterClockwise();      // обертання проти годинникової стрілки

    static int GetObjectCount() { return objectCount; }
};

#endif
