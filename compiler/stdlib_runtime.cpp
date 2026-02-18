#include <iostream>

// writeInteger(int)
void writeInteger(int n) {
    std::cout << n;
}
// writeByte(byte)
void writeByte(unsigned char c) {
    std::cout << int(c);
}
// writeChar(byte)
void writeChar(unsigned char c) {
    std::cout << c;
}
// writeString(byte[])
void writeString(unsigned char str[]) {
    std::cout << str;
}
// readInteger() -> int
int readInteger() {
    int n;
    std::cin >> n;
    return n;
}
// readByte() -> byte
unsigned char readByte() {
    int b;
    std::cin >> b;
    return (unsigned char) b;
}
// readChar() -> byte
unsigned char readChar() {
    unsigned char b;
    std::cin >> b;
    return b;
}
// readString(int, byte[])
void readString(int n, unsigned char s[]) {
    int i = 0;
    char c;
    while (i < n - 1 && std::cin.get(c) && c != '\n') {
        s[i++] = (unsigned char) c;
    }
    s[i] = '\0';
}

// extend(byte) -> int
int extend(unsigned char c) {
    return (int) c;
}
// shrink(int) -> byte
unsigned char shrink(int n) {
    return (unsigned char) n;
}
// strlen(byte[]) -> int
int strlen(unsigned char str[]) {
    int i = 0;
    while (str[i++] != '\0');
    return i-1;
}

// strcmp(byte[], byte[]) -> int
int strcmp(unsigned char s1[], unsigned char s2[]) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) return s1[i] - s2[i];
        i++;
    }
    return s1[i] - s2[i];
}

// strcpy(byte[], byte[])
void strcpy(unsigned char trg[], unsigned char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        trg[i] = src[i];
        i++;
    }
    trg[i] = '\0'; 
}

// strcat(byte[], byte[])
void strcat(unsigned char trg[], unsigned char src[]) {
    int i = 0;
    while (trg[i] != '\0') i++;

    int j = 0;
    while (src[j] != '\0') {
        trg[i++] = src[j++];
    }
    trg[i] = '\0';
}

