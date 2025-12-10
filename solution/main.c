#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

bool isDigit(int c) {
    return (c >= '0') && (c <= '9');
}

bool isSpace(char c) {
    return ((c == ' ' || c == '\t' || c == '\n'));
}

char prev_number[100] = {0};
const char* findDigit() {
    char current_word[100] = {0};
    int len = 0;
    char last_number[100] = {0};
    int c;

    while ((c = getchar()) != EOF) {
        if (!(isSpace(c))) {
            if (len < 99) {
                current_word[len++] = c;
            }
        } else {
            if (len > 0) {
                int is_number = 1;
                for (int i = 0; i < len; i++) {
                    if (current_word[0] == '-')
                        continue;
                    if (!isDigit(current_word[i])) {
                        is_number = 0;
                        break;
                    }
                }

                if (is_number) {
                    strcpy(prev_number, last_number);
                    strncpy(last_number, current_word, len);
                    last_number[len] = '\0';
                }
            }
            len = 0; 
        }
    }

    if (len > 0) {
        int is_number = 1;
        for (int i = 0; i < len; i++) {
            if (current_word[0] == '-')
                continue;
            if (!isDigit(current_word[i])) {
                is_number = 0;
                break;
            }
        }
        if (is_number) {
            strcpy(prev_number, last_number);
            strncpy(last_number, current_word, len);
            last_number[len] = '\0';
        }
    }
    return prev_number;
}

void convertToBase( int num, int base, char *result) {
    int index = 0;
    char digits[] = "0123456789A";

    if (num == 0) {
        result[index++] = '0';
        result[index] = '\0';
        return;
    }

    while (num > 0) {
        int remind = num % base;
        result[index++] = digits[remind];
        num = num / base;
    }

    result[index] = '\0';
    for (int i = 0, j = index - 1; i < j; i++, j--) {
        char temp = result[i];
        result[i] = result[j];
        result[j] = temp;
    }
}


int main() {
    const char* dg = findDigit();

    for (int y = 0; dg[y] != '\0'; y++) {
        if (dg[y] == '-')
            continue;
        int num3 = dg[y] - '0';
        char result3[33];
        convertToBase(num3, 3, result3);
        printf("\nnumber %d, base %d, result %s\n", num3, 3, result3);
    }

    for (int y = 0; dg[y] != '\0'; y++) {
        if (dg[y] == '-')
            continue;
        int num7 = dg[y] - '0';
        char result7[33];
        convertToBase(num7, 7, result7);
        printf("\nnumber %d, base %d, result %s\n", num7, 7, result7);
    }

    for (int y = 0; dg[y] != '\0'; y++) {
        if (dg[y] == '-')
            continue;
        int num11 = dg[y] - '0';
        char result11[33];
        convertToBase(num11, 11, result11);
        printf("\nnumber %d, base %d, result %s\n", num11, 11, result11);
    }
}

