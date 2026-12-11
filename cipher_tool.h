#ifndef CIPHER_TOOL_H
#define CIPHER_TOOL_H

const int MAX_TEXT = 1000;
const int MAX_RECORDS = 50;
const int ALPHA_SIZE = 26;

struct CipherRecord {
    char title[50];
    char cipherType[30];
    char inputText[MAX_TEXT];
    char outputText[MAX_TEXT];
    char key[100];
};

// Menu and input functions
void showMenu();
void inputLine(const char* prompt, char* buffer, int size);
void clearInput();

// Cipher helper functions
int alphabetIndex(char c);
int mod26(int value);
void caesarCipher(const char* input, char* output, int shift, bool encrypt);
void vigenereCipher(const char* input, char* output, const char* key, bool encrypt);

// Frequency analysis functions
void frequencyAnalysis(const char* text, int* freqArray);
void displayFrequency(const int* freqArray, int totalLetters);
void displayBar(const int* freqArray);

// Record functions
void addRecord(CipherRecord* records, int* count, const CipherRecord* newRecord);
void viewRecords(const CipherRecord* records, int count);

#endif
#pragma once
