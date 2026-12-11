
#include <iostream>
#include <cstring>
#include <cctype>
#include <iomanip>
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
int alphabetIndex(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a';
    return -1;
}

int mod26(int value) {
    int result = value % 26;
    if (result < 0) result += 26;
    return result;
}

void caesarCipher(const char* input, char* output, int shift, bool encrypt) {
    const char* inPtr = input;
    char* outPtr = output;
    int actualShift = encrypt ? mod26(shift) : mod26(-shift);

    while (*inPtr != '\0') {
        if (isupper((unsigned char)*inPtr)) {
            *outPtr = (char)('A' + mod26((*inPtr - 'A') + actualShift));
        }
        else if (islower((unsigned char)*inPtr)) {
            *outPtr = (char)('a' + mod26((*inPtr - 'a') + actualShift));
        }
        else {
            *outPtr = *inPtr;
        }

        inPtr++;
        outPtr++;
    }

    *outPtr = '\0';
}

void vigenereCipher(const char* input, char* output, const char* key, bool encrypt) {
    const char* inPtr = input;
    char* outPtr = output;
    const char* keyStart = key;

    while (*keyStart != '\0' && !isalpha((unsigned char)*keyStart)) {
        keyStart++;
    }

    if (*keyStart == '\0') {
        strcpy_s(output, MAX_TEXT, input);
        return;
    }

    const char* keyPtr = keyStart;

    while (*inPtr != '\0') {
        if (isalpha((unsigned char)*inPtr)) {
            int keyIndex = alphabetIndex(*keyPtr);
            int shift = encrypt ? keyIndex : -keyIndex;

            if (isupper((unsigned char)*inPtr)) {
                *outPtr = (char)('A' + mod26((*inPtr - 'A') + shift));
            }
            else {
                *outPtr = (char)('a' + mod26((*inPtr - 'a') + shift));
            }

            keyPtr++;

            while (*keyPtr != '\0' && !isalpha((unsigned char)*keyPtr)) {
                keyPtr++;
            }

            if (*keyPtr == '\0') {
                keyPtr = keyStart;
            }
        }
        else {
            *outPtr = *inPtr;
        }

        inPtr++;
        outPtr++;
    }

    *outPtr = '\0';
}

void frequencyAnalysis(const char* text, int* freqArray) {
    for (int i = 0; i < ALPHA_SIZE; i++) {
        *(freqArray + i) = 0;
    }

    const char* ptr = text;

    while (*ptr != '\0') {
        int index = alphabetIndex(*ptr);

        if (index != -1) {
            *(freqArray + index) = *(freqArray + index) + 1;
        }

        ptr++;
    }
}

void displayFrequency(const int* freqArray, int totalLetters) {
    cout << "\n--------- Character Frequency Table ---------\n";
    cout << left << setw(8) << "Letter" << setw(10) << "Count" << "Percentage\n";
    cout << "---------------------------------------------\n";

    for (int i = 0; i < ALPHA_SIZE; i++) {
        int count = *(freqArray + i);

        if (count > 0) {
            double percent = (count * 100.0) / totalLetters;

            cout << left << setw(8) << (char)('A' + i)
                << setw(10) << count
                << fixed << setprecision(2) << percent << "%\n";
        }
    }

    cout << "---------------------------------------------\n";
    cout << "Total letters: " << totalLetters << "\n";
}

void displayBar(const int* freqArray) {
    cout << "\n------------- Frequency Bar Chart -------------\n";

    int maxCount = 0;

    for (int i = 0; i < ALPHA_SIZE; i++) {
        if (*(freqArray + i) > maxCount) {
            maxCount = *(freqArray + i);
        }
    }

    if (maxCount == 0) return;

    for (int i = 0; i < ALPHA_SIZE; i++) {
        int count = *(freqArray + i);

        if (count == 0) continue;

        cout << (char)('A' + i) << " | ";

        int barLen = (count * 40) / maxCount;

        for (int b = 0; b < barLen; b++) {
            cout << '#';
        }

        cout << " (" << count << ")\n";
    }

    cout << "----------------------------------------------\n";
}

void addRecord(CipherRecord* records, int* count, const CipherRecord* newRecord) {
    if (*count >= MAX_RECORDS) {
        cout << "Record storage is full. Cannot save more records.\n";
        return;
    }

    records[*count] = *newRecord;
    (*count)++;

    cout << "Record saved in memory. Total records: " << *count << "\n";
}

void viewRecords(const CipherRecord* records, int count) {
    if (count == 0) {
        cout << "No records available.\n";
        return;
    }

    cout << "\n=============== STORED RECORDS ===============\n";

    for (int i = 0; i < count; i++) {
        const CipherRecord* r = &records[i];

        cout << "Record #" << (i + 1) << "\n";
        cout << "  Title : " << r->title << "\n";
        cout << "  Type  : " << r->cipherType << "\n";
        cout << "  Key   : " << r->key << "\n";
        cout << "  Input : " << r->inputText << "\n";
        cout << "  Output: " << r->outputText << "\n";
        cout << "----------------------------------------------\n";
    }
}