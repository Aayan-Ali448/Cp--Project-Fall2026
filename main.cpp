
#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdio>
#include "cipher_tool.h"

using namespace std;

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
        cin.ignore(10000, '\n');
        buffer[0] = '\0';
        cout << "Input was too long. Please try again next time.\n";
    }
}

void clearInput() {
    cin.clear();
    cin.ignore(10000, '\n');
}

int main() {
    CipherRecord records[MAX_RECORDS];
    int recordCount = 0;
    int choice = 0;

    cout << "==============================================\n";
    cout << "   INTERACTIVE TEXT CIPHER & CRYPTANALYSIS TOOL\n";
    cout << "==============================================\n";
    cout << "A simple C++ tool for encryption, decryption,\n";
    cout << "and character frequency analysis.\n";

    do {
        showMenu();
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            clearInput();
            cout << "Invalid input. Please enter a number.\n";
            choice = -1;
            continue;
        }

        clearInput();

        if (choice == 1 || choice == 2) {
            CipherRecord rec;
            bool encrypt = (choice == 1);

            inputLine("Enter title for this record: ", rec.title, 50);

            if (encrypt) {
                strcpy_s(rec.cipherType, sizeof(rec.cipherType),
                    "Caesar Encrypt");

                inputLine("Enter plain text: ", rec.inputText, MAX_TEXT);
            }
            else {
                strcpy_s(rec.cipherType, sizeof(rec.cipherType),
                    "Caesar Decrypt");

                inputLine("Enter cipher text: ", rec.inputText, MAX_TEXT);
            }

            int shift;

            while (true) {
                cout << "Enter shift key (1-25): ";

                if (!(cin >> shift)) {
                    clearInput();
                    cout << "Invalid shift. Please enter a number.\n";
                    continue;
                }

                clearInput();

                if (shift >= 1 && shift <= 25) {
                    break;
                }

                cout << "Shift must be between 1 and 25.\n";
            }

            snprintf(rec.key, sizeof(rec.key), "%d", shift);

            caesarCipher(rec.inputText, rec.outputText, shift, encrypt);

            if (encrypt) {
                cout << "\nEncrypted Text: " << rec.outputText << "\n";
            }
            else {
                cout << "\nDecrypted Text: " << rec.outputText << "\n";
            }

            addRecord(records, &recordCount, &rec);
        }

        else if (choice == 3) {
            CipherRecord rec;

            inputLine("Enter title for this record: ", rec.title, 50);
            inputLine("Enter plain text: ", rec.inputText, MAX_TEXT);
            inputLine("Enter keyword (letters only): ", rec.key, 100);

            strcpy_s(rec.cipherType, sizeof(rec.cipherType),
                "Vigenere Encrypt");

            bool hasLetter = false;

            for (int i = 0; rec.key[i] != '\0'; i++) {
                if (isalpha((unsigned char)rec.key[i])) {
                    hasLetter = true;
                    break;
                }
            }

            if (!hasLetter) {
                cout << "Invalid key. Keyword must contain letters.\n";
                continue;
            }

            vigenereCipher(rec.inputText, rec.outputText, rec.key, true);

            cout << "\nEncrypted Text: " << rec.outputText << "\n";

            addRecord(records, &recordCount, &rec);
        }

        else if (choice == 4) {
            char text[MAX_TEXT];
            int freq[ALPHA_SIZE];

            inputLine("Enter text for frequency analysis: ", text, MAX_TEXT);

            frequencyAnalysis(text, freq);

            int totalLetters = 0;

            for (int i = 0; i < ALPHA_SIZE; i++) {
                totalLetters += freq[i];
            }

            if (totalLetters == 0) {
                cout << "No alphabet letters found in the text.\n";
            }
            else {
                displayFrequency(freq, totalLetters);
                displayBar(freq);
            }
        }

        else if (choice == 5) {
            viewRecords(records, recordCount);
        }

        else if (choice == 0) {
            cout << "Exiting program. Goodbye!\n";
        }

        else {
            cout << "Invalid choice. Please select a valid option.\n";
        }

    } while (choice != 0);

    return 0;
}
