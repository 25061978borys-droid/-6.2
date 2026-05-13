#include "Hex.h"
#include <algorithm>
#include <cmath>

// Приватні методи
unsigned char Hex::charToHex(char c) const {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    throw std::invalid_argument("Invalid hex digit");
}

char Hex::hexToChar(unsigned char h) const {
    return (h < 10) ? (h + '0') : (h - 10 + 'A');
}

void Hex::removeLeadingZeros() {
    while (size > 1 && digits[size - 1] == 0) {
        pop_back();
    }
}


Hex::Hex() throw(std::bad_alloc) : size(1) {
    digits = new unsigned char[1] {0};
}

Hex::Hex(size_t n) throw(std::bad_alloc) : size(n) {
    digits = new unsigned char[size];
    std::fill(digits, digits + size, 0);
}

Hex::Hex(const unsigned char* begin, const unsigned char* end) throw(std::bad_alloc) {
    size = end - begin;
    digits = new unsigned char[size];
    std::copy(begin, end, digits);
}

Hex::Hex(const Hex& other) throw(std::bad_alloc) : size(other.size) {
    digits = new unsigned char[size];
    std::copy(other.digits, other.digits + size, digits);
}

Hex::Hex(const std::string& hexStr) throw(std::bad_alloc) {
    size = hexStr.length();
    digits = new unsigned char[size];
    for (size_t i = 0; i < size; ++i) {
        digits[i] = charToHex(hexStr[size - 1 - i]);
    }
    removeLeadingZeros();
}

Hex::~Hex() { delete[] digits; }

// Управління пам'яттю
void Hex::push_back(unsigned char val) throw(std::bad_alloc) {
    unsigned char* new_data = new unsigned char[size + 1];
    std::copy(digits, digits + size, new_data);
    new_data[size] = val;
    delete[] digits;
    digits = new_data;
    size++;
}

void Hex::pop_back() {
    if (size == 0) return;
    unsigned char* new_data = new unsigned char[size - 1];
    std::copy(digits, digits + size - 1, new_data);
    delete[] digits;
    digits = new_data;
    size--;
}


Hex& Hex::operator=(const Hex& other) {
    if (this != &other) {
        delete[] digits;
        size = other.size;
        digits = new unsigned char[size];
        std::copy(other.digits, other.digits + size, digits);
    }
    return *this;
}

Hex& Hex::operator+=(const Hex& other) {
    *this = *this + other;
    return *this;
}

// Індексування
unsigned char& Hex::operator[](size_t index) {
    if (index >= size) throw std::out_of_range("Out of range");
    return digits[index];
}

const unsigned char& Hex::operator[](size_t index) const {
    if (index >= size) throw std::out_of_range("Out of range");
    return digits[index];
}

// Реалізація toDouble
double Hex::toDouble() const {
    double res = 0;
    for (size_t i = 0; i < size; ++i) {
        res += digits[i] * std::pow(16, i);
    }
    return res;
}

std::string Hex::toString() const {
    std::string s = "";
    for (int i = (int)size - 1; i >= 0; --i) s += hexToChar(digits[i]);
    return s;
}

// Порівняння
bool operator==(const Hex& a, const Hex& b) {
    if (a.size != b.size) return false;
    return std::equal(a.digits, a.digits + a.size, b.digits);
}

bool operator>(const Hex& a, const Hex& b) {
    if (a.size != b.size) return a.size > b.size;
    for (int i = (int)a.size - 1; i >= 0; --i) {
        if (a.digits[i] != b.digits[i]) return a.digits[i] > b.digits[i];
    }
    return false;
}

bool operator<(const Hex& a, const Hex& b) { return b > a; }

// Арифметика
Hex operator+(const Hex& a, const Hex& b) {
    size_t n = std::max(a.size, b.size);
    Hex res(n);
    int carry = 0;
    for (size_t i = 0; i < n || carry; ++i) {
        if (i == res.size) res.push_back(0);
        int sum = carry + (i < a.size ? a.digits[i] : 0) + (i < b.size ? b.digits[i] : 0);
        res.digits[i] = sum % 16;
        carry = sum / 16;
    }
    return res;
}

// Реалізація оператора нерівності
bool operator!=(const Hex& a, const Hex& b) {
    return !(a == b);
}

// Реалізація арифметичного віднімання
Hex operator-(const Hex& a, const Hex& b) {
    if (b > a) {
        throw std::underflow_error("Result cannot be negative for unsigned hex");
    }

    Hex res = a;
    int borrow = 0;

    for (size_t i = 0; i < b.size || borrow; ++i) {
        int sub = res.digits[i] - borrow - (i < b.size ? b.digits[i] : 0);
        if (sub < 0) {
            sub += 16;
            borrow = 1;
        }
        else {
            borrow = 0;
        }
        res.digits[i] = (unsigned char)sub;
    }

    res.removeLeadingZeros();
    return res;
}


Hex& Hex::operator-=(const Hex& other) {
    *this = *this - other;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Hex& h) {
    os << h.toString();
    return os;
}

std::istream& operator>>(std::istream& is, Hex& h) {
    std::string s;
    is >> s;
    h = Hex(s);
    return is;
}

