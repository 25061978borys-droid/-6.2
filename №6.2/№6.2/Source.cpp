#include <iostream>
#include <vector>
#include "Hex.h"

int main() {
    try {
        std::cout << "--- Testing Constructors ---" << std::endl;

        
        Hex h1("1A2B");
        std::cout << "h1 (from string 1A2B): " << h1 << " (double: " << h1.toDouble() << ")" << std::endl;

       
        Hex h2 = h1;
        std::cout << "h2 (copy of h1): " << h2 << std::endl;

      
        unsigned char data[] = { 0xF, 0xE, 0xD }; // Number DEF (LSB first)
        Hex h3(data, data + 3);
        std::cout << "h3 (from array {F, E, D}): " << h3 << std::endl;

        std::cout << "\n--- Testing Arithmetic ---" << std::endl;

        Hex a("FF"); // 255
        Hex b("1");  // 1
        Hex sum = a + b;
        std::cout << a << " + " << b << " = " << sum << " (expected 100)" << std::endl;

        Hex diff = a - b;
        std::cout << a << " - " << b << " = " << diff << " (expected FE)" << std::endl;

        std::cout << "\n--- Testing Comparisons ---" << std::endl;

        Hex c1("ABC");
        Hex c2("DEF");

        std::cout << c1 << " == " << c2 << " : " << (c1 == c2 ? "Yes" : "No") << std::endl;
        std::cout << c1 << " < " << c2 << " : " << (c1 < c2 ? "Yes" : "No") << std::endl;
        std::cout << c2 << " > " << c1 << " : " << (c2 > c1 ? "Yes" : "No") << std::endl;

        std::cout << "\n--- Testing Exceptions ---" << std::endl;

        try {
            std::cout << "Attempting to subtract larger from smaller (10 - FF):" << std::endl;
            Hex small("10");
            Hex big("FF");
            Hex result = small - big;
        }
        catch (const std::underflow_error& e) {
            std::cerr << "Exception (underflow): " << e.what() << std::endl;
        }

        try {
            std::cout << "Attempting out-of-bounds access h1[99]:" << std::endl;
            std::cout << h1[99] << std::endl;
        }
        catch (const std::out_of_range& e) {
            std::cerr << "Exception (out_of_range): " << e.what() << std::endl;
        }

        std::cout << "\n--- Testing Input (operator>>) ---" << std::endl;
        Hex userHex;
        std::cout << "Enter a hex number: ";
        std::cin >> userHex;
        std::cout << "You entered: " << userHex << " (decimal: " << userHex.toDouble() << ")" << std::endl;

    }
    catch (const std::bad_alloc& e) {
        std::cerr << "Memory allocation failed!" << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}