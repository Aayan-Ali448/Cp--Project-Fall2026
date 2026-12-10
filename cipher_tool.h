#ifndef CIPHER_TOOL_H
#define CIPHER_TOOL_H
#include <iostream>
#include <cstring>
#include <cctype>
#include <iomanip>
using namespace std;
const int MAX_TEXT = 1000;
const int MAX_RECORDS = 50;
const int ALPHA_SIZE = 26;
struct CipherRecord {
char title[50];
char cipherType[30];
char inputText[MAX_TEXT];
char outputText[MAX_TEXT];
char key[100]; };
void showMenu();
void inputLine(const char* prompt, char* buffer, int size);
void toUpperCopy(const char* source, char* destination, int size);
int alphabetIndex(char c);
void caesarCipher(const char* input, char* output, int shift, bool encrypt);
void vigenereCipher(const char* input, char* output, const char* key, bool encrypt);

void frequencyAnalysis(const char* text, int* freqArray);
void displayFrequency(const int* freqArray, int totalLetters);
void displayBar(const int* freqArray, int totalLetters);
void addRecord(CipherRecord* records, int* count, const CipherRecord* newRecord);
void viewRecords(const CipherRecord* records, int count);

int mod26(int value);
void clearInput();

#endif