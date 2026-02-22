#include <cstdio>
#include <cstdint>
#include <cstring>
#include <ctype.h>

extern "C" {
// writeInteger(int)
void __dana_writeInteger(int32_t n) {
    printf("%d",n);
}
// writeByte(byte)
void __dana_writeByte(uint8_t c) {
    printf("%u", c);
}
// writeChar(byte)
void __dana_writeChar(uint8_t c) {
    putchar(c);
}
// writeString(byte[])
void __dana_writeString(uint8_t str[]) {
    printf("%s", (char*)str);
}
// readInteger() -> int
int32_t __dana_readInteger() {
    int32_t val;
    scanf("%d", &val);
    return val;
}
// readByte() -> byte
uint8_t __dana_readByte() {
    unsigned int val;
    scanf("%u", &val);
    return (uint8_t)val;
}
// readChar() -> byte
uint8_t __dana_readChar() {
    int c = getchar();
    return (uint8_t)c;
}
// readString(int, byte[])
void __dana_readString(int32_t n, uint8_t s[]) {
    int i = 0;
    int c;
    while (i < n - 1) {
        c = getchar();
        if (c == '\n' || c == EOF) break;
        s[i++] = (uint8_t)c;
    }
    s[i] = '\0';
}


// extend(byte) -> int
int __dana_extend(uint8_t c) {
    return (int32_t) c;
}
// shrink(int) -> byte
uint8_t __dana_shrink(int32_t n) {
    return (uint8_t)(n & 0xFF);
}
// strlen(byte[]) -> int
int __dana_strlen(uint8_t str[]) {
    return (int32_t)std::strlen((char*)str);
}

// strcmp(byte[], byte[]) -> int
int __dana_strcmp(uint8_t s1[], uint8_t s2[]) {
    return (int32_t)std::strcmp((char*)s1, (char*)s2);
}

// strcpy(byte[], byte[])
void __dana_strcpy(uint8_t trg[], uint8_t src[]) {
    strcpy((char*)trg, (char*)src);
}

// strcat(byte[], byte[])
void __dana_strcat(uint8_t trg[], uint8_t src[]) {
    std::strcat((char*)trg, (char*)src);
}

}