#ifndef HEX_H
#define HEX_H

#include <iostream>
#include <string>
#include <stdexcept>

class Hex {
private:
    unsigned char* digits;
    size_t size;

    unsigned char charToHex(char c) const;
    char hexToChar(unsigned char h) const;
    void removeLeadingZeros();

public:
    
    Hex() throw(std::bad_alloc);
    Hex(size_t n) throw(std::bad_alloc);
    Hex(const unsigned char* begin, const unsigned char* end) throw(std::bad_alloc); 
    Hex(const Hex& other) throw(std::bad_alloc);
    Hex(const std::string& hexStr) throw(std::bad_alloc);
    ~Hex();

    
    void push_back(unsigned char val) throw(std::bad_alloc);
    void pop_back();


    Hex& operator=(const Hex& other);
    Hex& operator+=(const Hex& other);
    Hex& operator-=(const Hex& other);
    unsigned char& operator[](size_t index);
    const unsigned char& operator[](size_t index) const;

    // Перетворення
    double toDouble() const; 
    std::string toString() const;

    
    friend bool operator==(const Hex& a, const Hex& b);
    friend bool operator!=(const Hex& a, const Hex& b);
    friend bool operator>(const Hex& a, const Hex& b); 
    friend bool operator<(const Hex& a, const Hex& b);

    friend Hex operator+(const Hex& a, const Hex& b);
    friend Hex operator-(const Hex& a, const Hex& b);

    
    friend std::ostream& operator<<(std::ostream& os, const Hex& h);
    friend std::istream& operator>>(std::istream& is, Hex& h); 
};

#endif

