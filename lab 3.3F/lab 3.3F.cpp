#include <iostream>
#include <string>
#include <sstream>

using namespace std;

// ======================================
// Базовий клас Fraction
// ======================================

class Fraction {
private:
    long integerPart;
    unsigned short fractionalPart;

public:

    // Конструктор без параметрів
    Fraction() {
        integerPart = 0;
        fractionalPart = 0;
    }

    // Конструктор ініціалізації
    Fraction(long i, unsigned short f) {
        Init(i, f);
    }

    // Конструктор копіювання
    Fraction(const Fraction& other) {
        integerPart = other.integerPart;
        fractionalPart = other.fractionalPart;
    }

    // Метод ініціалізації
    void Init(long i, unsigned short f) {
        SetIntegerPart(i);
        SetFractionalPart(f);
    }

    // Set-методи
    void SetIntegerPart(long i) {
        integerPart = i;
    }

    void SetFractionalPart(unsigned short f) {
        if (f > 9999) {
            cout << "Fractional part error!\n";
            exit(1);
        }

        fractionalPart = f;
    }

    // Get-методи
    long GetIntegerPart() const {
        return integerPart;
    }

    unsigned short GetFractionalPart() const {
        return fractionalPart;
    }

    // Ввід
    void Read() {
        long i;
        unsigned short f;

        cout << "Integer part: ";
        cin >> i;

        cout << "Fractional part: ";
        cin >> f;

        Init(i, f);
    }

    // Вивід
    void Display() const {
        cout << integerPart << "." << fractionalPart << endl;
    }

    // toString
    string toString() const {
        stringstream sout;
        sout << integerPart << "." << fractionalPart;
        return sout.str();
    }

    // Перетворення до string
    operator string() const {
        return toString();
    }

    // Оператор присвоєння
    Fraction& operator=(const Fraction& other) {

        if (this != &other) {
            integerPart = other.integerPart;
            fractionalPart = other.fractionalPart;
        }

        return *this;
    }

    // Префіксний ++
    Fraction& operator++() {
        ++integerPart;
        return *this;
    }

    // Постфіксний ++
    Fraction operator++(int) {
        Fraction temp(*this);
        integerPart++;
        return temp;
    }

    // Префіксний --
    Fraction& operator--() {
        --integerPart;
        return *this;
    }

    // Постфіксний --
    Fraction operator--(int) {
        Fraction temp(*this);
        integerPart--;
        return temp;
    }

    // Дружні оператори
    friend Fraction operator+(const Fraction& a, const Fraction& b);
    friend Fraction operator-(const Fraction& a, const Fraction& b);
    friend Fraction operator*(const Fraction& a, const Fraction& b);

    friend bool operator>(const Fraction& a, const Fraction& b);
    friend bool operator<(const Fraction& a, const Fraction& b);
    friend bool operator==(const Fraction& a, const Fraction& b);

    friend ostream& operator<<(ostream& out, const Fraction& f);
    friend istream& operator>>(istream& in, Fraction& f);
};

// ======================================
// Арифметичні оператори
// ======================================

Fraction operator+(const Fraction& a, const Fraction& b) {

    double x = a.integerPart + a.fractionalPart / 10000.0;
    double y = b.integerPart + b.fractionalPart / 10000.0;

    double result = x + y;

    long i = (long)result;
    unsigned short f = (result - i) * 10000;

    return Fraction(i, f);
}

Fraction operator-(const Fraction& a, const Fraction& b) {

    double x = a.integerPart + a.fractionalPart / 10000.0;
    double y = b.integerPart + b.fractionalPart / 10000.0;

    double result = x - y;

    long i = (long)result;
    unsigned short f = abs((result - i) * 10000);

    return Fraction(i, f);
}

Fraction operator*(const Fraction& a, const Fraction& b) {

    double x = a.integerPart + a.fractionalPart / 10000.0;
    double y = b.integerPart + b.fractionalPart / 10000.0;

    double result = x * y;

    long i = (long)result;
    unsigned short f = abs((result - i) * 10000);

    return Fraction(i, f);
}

// ======================================
// Оператори порівняння
// ======================================

bool operator>(const Fraction& a, const Fraction& b) {

    double x = a.integerPart + a.fractionalPart / 10000.0;
    double y = b.integerPart + b.fractionalPart / 10000.0;

    return x > y;
}

bool operator<(const Fraction& a, const Fraction& b) {

    double x = a.integerPart + a.fractionalPart / 10000.0;
    double y = b.integerPart + b.fractionalPart / 10000.0;

    return x < y;
}

bool operator==(const Fraction& a, const Fraction& b) {

    double x = a.integerPart + a.fractionalPart / 10000.0;
    double y = b.integerPart + b.fractionalPart / 10000.0;

    return x == y;
}

// ======================================
// Оператори вводу/виводу
// ======================================

ostream& operator<<(ostream& out, const Fraction& f) {

    out << f.integerPart << "." << f.fractionalPart;

    return out;
}

istream& operator>>(istream& in, Fraction& f) {

    long i;
    unsigned short fr;

    cout << "Integer part: ";
    in >> i;

    cout << "Fractional part: ";
    in >> fr;

    f.Init(i, fr);

    return in;
}

// ======================================
// Public успадкування
// ======================================

class CalculatorPublic : public Fraction {

public:

    CalculatorPublic() : Fraction() {}

    CalculatorPublic(long i, unsigned short f)
        : Fraction(i, f) {
    }

    void Show() {
        cout << "Public inheritance: "
            << toString() << endl;
    }
};

// ======================================
// Private успадкування
// ======================================

class CalculatorPrivate : private Fraction {

public:

    CalculatorPrivate() : Fraction() {}

    CalculatorPrivate(long i, unsigned short f)
        : Fraction(i, f) {
    }

    void Show() {
        cout << "Private inheritance: "
            << Fraction::toString() << endl;
    }
};

// ======================================
// Головна функція
// ======================================

int main() {

    Fraction a(10, 2500);
    Fraction b(5, 5000);

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;

    Fraction c;

    c = a + b;
    cout << "a + b = " << c << endl;

    c = a - b;
    cout << "a - b = " << c << endl;

    c = a * b;
    cout << "a * b = " << c << endl;

    cout << "\nComparisons:\n";

    if (a > b)
        cout << "a > b\n";

    if (a < b)
        cout << "a < b\n";

    if (a == b)
        cout << "a == b\n";

    cout << "\nIncrement/decrement:\n";

    cout << "a = " << a << endl;

    ++a;
    cout << "++a = " << a << endl;

    a++;
    cout << "a++ = " << a << endl;

    --a;
    cout << "--a = " << a << endl;

    a--;
    cout << "a-- = " << a << endl;

    cout << "\nPublic inheritance:\n";

    CalculatorPublic pub(7, 1234);
    pub.Show();

    cout << "\nPrivate inheritance:\n";

    CalculatorPrivate priv(9, 4321);
    priv.Show();

    cout << "\nArray of objects:\n";

    Fraction arr[3] = {
        Fraction(1,1000),
        Fraction(2,2000),
        Fraction(3,3000)
    };

    for (int i = 0; i < 3; i++) {
        cout << arr[i] << endl;
    }

#pragma pack(push,1)

    class PackedFraction {
        long integerPart;
        unsigned short fractionalPart;
    };

#pragma pack(pop)

    cout << "\nSize without pack: "
        << sizeof(Fraction) << endl;

    cout << "Size with pack(1): "
        << sizeof(PackedFraction) << endl;

    return 0;
}