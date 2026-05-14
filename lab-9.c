#include <stdio.h>
#include <string.h>
#include <ctype.h>

int isVowel(char c);
int hasVowelSecondLast(const char *word);
void deleteAfterCommas(const char *str);
void deleteVowelSecondLast(const char *str);

int main() {
    char str[512] = "";
    int choice;

    do {
        printf("\n=== Меню ===\n");
        printf("1. Ввести текст\n");
        printf("2. Видалити слова, які розташовані після ком\n");
        printf("3. Видалити слова, передостання літера яких голосна\n");
        printf("0. Вийти з програми\n");
        printf("Ваш вибір: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                printf("Введіть текст: ");
                fgets(str, sizeof(str), stdin);
                str[strcspn(str, "\n")] = '\0';
                printf("Рядок збережено.\n");
                break;
            case 2:
                if (strlen(str) == 0) {
                    printf("Помилка: Спочатку введіть текст (пункт 1).\n");
                } else {
                    deleteAfterCommas(str);
                }
                break;
            case 3:
                if (strlen(str) == 0) {
                    printf("Помилка: Спочатку введіть текст (пункт 1).\n");
                } else {
                    deleteVowelSecondLast(str);
                }
                break;
            case 0:
                printf("Завершення роботи\n");
                break;
            default:
                printf("Невірний вибір, спробуйте ще раз.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

int isVowel(char c) {
    char lower = tolower((unsigned char)c);
    if (lower=='a' || lower=='e' || lower=='i' || lower=='o' || lower=='u')
        return 1;
        
    unsigned char u = (unsigned char)c;
    return 0;
}

int isVowelStr(const char *s) {
    char lower = tolower((unsigned char)s[0]);
    if (lower=='a'||lower=='e'||lower=='i'||lower=='o'||lower=='u') return 1;

    const char *vowels[] = {
        "а","е","є","и","і","ї","о","у","ю","я",
        "А","Е","Є","И","І","Ї","О","У","Ю","Я"
    };
    int count = 20;
    for (int i = 0; i < count; i++) {
        if (strncmp(s, vowels[i], strlen(vowels[i])) == 0)
            return 1;
    }
    return 0;
}

int charSize(const char *s) {
    unsigned char c = (unsigned char)s[0];
    if (c < 0x80) return 1;      
    if (c >= 0xC0) return 2;    
    return 1;
}

int wordCharLen(const char *word) {
    int len = 0;
    int i = 0;
    int bytes = strlen(word);
    while (i < bytes) {
        i += charSize(word + i);
        len++;
    }
    return len;
}

int hasVowelSecondLast(const char *word) {
    int charLen = wordCharLen(word);
    if (charLen < 2) return 0;

    int i = 0;
    int bytes = strlen(word);
    int charIdx = 0;
    int prevPos = 0, lastPos = 0;
    int positions[512];
    int posCount = 0;
    while (i < bytes) {
        positions[posCount++] = i;
        i += charSize(word + i);
    }
    int secondLastPos = positions[posCount - 2];
    return isVowelStr(word + secondLastPos);
}

void deleteAfterCommas(const char *str) {
    char result[512] = "";
    int i = 0;
    int len = strlen(str);
    int skip = 0;
    int firstToken = 1;

    while (i < len) {
        while (i < len && str[i] == ' ') i++;
        if (i >= len) break;

        if (str[i] == ',') {
            skip = 1;
            i++;
        } else if (ispunct((unsigned char)str[i]) && str[i] != ',') {
            char tmp[3] = {str[i], '\0'};
            strcat(result, tmp);
            i++;
        } else {
            char word[256] = "";
            int wlen = 0;
            while (i < len && str[i] != ' ' && str[i] != ',') {
                word[wlen++] = str[i++];
            }
            word[wlen] = '\0';

            if (!skip) {
                if (!firstToken && strlen(result) > 0 &&
                    result[strlen(result)-1] != ' ' &&
                    result[strlen(result)-1] != ',')
                    strcat(result, " ");
                else if (!firstToken && result[strlen(result)-1] == ',')
                    strcat(result, " ");
                strcat(result, word);
                firstToken = 0;
            } else {
                skip = 0;
            }
        }
    }

    char cleaned[512] = "";
    int ri = 0, ci = 0;
    int rlen = strlen(result);
    while (result[ri] == ' ') ri++;
    while (ri < rlen) {
        if (result[ri] == ' ' && ri + 1 < rlen &&
            (result[ri+1] == ',' || result[ri+1] == '.' ||
             result[ri+1] == '!' || result[ri+1] == '?')) {
            ri++;
        } else {
            cleaned[ci++] = result[ri++];
        }
    }
    cleaned[ci] = '\0';
    printf("Результат: %s\n", cleaned);
}

void deleteVowelSecondLast(const char *str) {
    char result[512] = "";
    int i = 0;
    int len = strlen(str);
    int firstToken = 1;

    while (i < len) {
        while (i < len && str[i] == ' ') i++;
        if (i >= len) break;

        if (str[i] == ',' || str[i] == '.' || str[i] == '!' || str[i] == '?') {
            char tmp[3] = {str[i], '\0'};
            strcat(result, tmp);
            i++;
        } else {
            char word[256] = "";
            int wlen = 0;
            while (i < len && str[i] != ' ' && str[i] != ',' &&
                   str[i] != '.' && str[i] != '!' && str[i] != '?') {
                word[wlen++] = str[i++];
            }
            word[wlen] = '\0';

            if (!hasVowelSecondLast(word)) {
                if (!firstToken && strlen(result) > 0 &&
                    result[strlen(result)-1] != ',' &&
                    result[strlen(result)-1] != ' ')
                    strcat(result, " ");
                else if (!firstToken && result[strlen(result)-1] == ',')
                    strcat(result, " ");
                strcat(result, word);
                firstToken = 0;
            }
        }
    }

    printf("Результат: %s\n", result);
}