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
            continue;
        }
        clearInput();

        if (choice == 1 || choice == 2) {
            CipherRecord rec;
            bool encrypt = (choice == 1);

            if (encrypt) {
                inputLine("Enter title for this record: ", rec.title, 50);
                strcpy(rec.cipherType, "Caesar");
                inputLine("Enter plain text: ", rec.inputText, MAX_TEXT);
                int shift;
                cout << "Enter shift key (1-25): ";

                if (!(cin >> shift)) {
                    clearInput();
                    cout << "Invalid shift. Returning to menu.\n";
                    continue;
                }
                clearInput();
                shift = mod26(shift);
                if (shift == 0) shift = 1;
                snprintf(rec.key, sizeof(rec.key), "%d", shift);
                caesarCipher(rec.inputText, rec.outputText, shift, true);
                strcpy(rec.cipherType, "Caesar Encrypt");
                cout << "\nEncrypted Text: " << rec.outputText << "\n";
                addRecord(records, &recordCount, &rec);
            }
            else {
                inputLine("Enter title for this record: ", rec.title, 50);
                inputLine("Enter cipher text: ", rec.inputText, MAX_TEXT);
                int shift;
                cout << "Enter shift key (1-25): ";

                if (!(cin >> shift)) {
                    clearInput();
                    cout << "Invalid shift. Returning to menu.\n";
                    continue;
                }
                clearInput();
                shift = mod26(shift);
                if (shift == 0) shift = 1;
                snprintf(rec.key, sizeof(rec.key), "%d", shift);
                caesarCipher(rec.inputText, rec.outputText, shift, false);
                strcpy(rec.cipherType, "Caesar Decrypt");
                cout << "\nDecrypted Text: " << rec.outputText << "\n";
                addRecord(records, &recordCount, &rec);
            }
        }

        else if (choice == 3) {
            CipherRecord rec;

            inputLine("Enter title for this record: ", rec.title, 50);
            inputLine("Enter plain text: ", rec.inputText, MAX_TEXT);
            inputLine("Enter keyword (letters only): ", rec.key, 100);
            strcpy(rec.cipherType, "Vigenere Encrypt");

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
                displayBar(freq, totalLetters);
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

