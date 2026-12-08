#include "cipher_tool.h"
void showMenu() {
    cout << "\n---------------- MENU ----------------\n";
    cout << "1.  Caesar Cipher - Encrypt\n";
    cout << "2.  Caesar Cipher - Decrypt\n";
    cout << "3.  Vigenere Cipher - Encrypt\n";
    cout << "4.  Frequency Analysis\n";
    cout << "5.  View Saved Records\n";
    cout << "0.  Exit\n";
    cout << "--------------------------------------\n";
}
void inputLine(const char* prompt, char* buffer, int size) {
    cout << prompt;
    cin.getline(buffer, size);
    if (cin.fail()) {
        cin.clear();
        clearInput();
        buffer[0] = '\0';
    }
}
void clearInput() {
    cin.ignore(10000, '\n');
}