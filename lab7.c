#include <stdio.h>
#include <string.h>

#define MAX_LEN 100

void count_letters(const char *word, int counts[26]) {
    for (int i = 0; word[i] != '\0'; i++) {
        char ch = word[i];

        // Переводим заглавные латинские буквы в строчные
        if (ch >= 'A' && ch <= 'Z') {
            ch = ch - 'A' + 'a';
        }

        if (ch >= 'a' && ch <= 'z') {
            counts[ch - 'a']++;
        }
    }
}

void print_difference(const char *message, const int difference[26]) {
    printf("%s", message);

    int found = 0;
    for (int i = 0; i < 26; i++) {
        if (difference[i] > 0) {
            printf("%s%c (%d)", found ? ", " : " ",
                   'a' + i, difference[i]);
            found = 1;
        }
    }

    if (!found) {
        printf(" нет");
    }

    printf("\n");
}

int main(void) {
    char a[MAX_LEN + 1];
    char b[MAX_LEN + 1];
    int count_a[26] = {0};
    int count_b[26] = {0};
    int missing[26];
    int extra[26];
    int is_anagram = 1;

    printf("Введите два слова: ");
    if (scanf("%100s %100s", a, b) != 2) {
        printf("Ошибка ввода.\n");
        return 1;
    }

    count_letters(a, count_a);
    count_letters(b, count_b);

    for (int i = 0; i < 26; i++) {
        missing[i] = count_b[i] - count_a[i];
        extra[i] = count_a[i] - count_b[i];

        if (missing[i] != 0 || extra[i] != 0) {
            is_anagram = 0;
        }
    }

    if (is_anagram) {
        printf("Слова являются анаграммами.\n");
    } else {
        printf("Слова не являются анаграммами.\n");
        print_difference("В первом слове не хватает букв:", missing);
        print_difference("В первом слове лишние буквы:", extra);
    }

    return 0;
}