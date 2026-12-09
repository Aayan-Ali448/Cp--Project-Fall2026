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