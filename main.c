#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define max_text 2000
#define max_words 500

struct wordinfo {
    char word[50];
    int count;
    int length;
    int position[100];
    int poscount;
};

struct wordinfo dictionary[max_words];
int wordcount = 0;

// Clean word: remove non-letter characters and convert to lowercase
void cleanword(char *word) {
    int i, j = 0;
    char temp[50];
    for (i = 0; word[i] != '\0'; i++) {
        if (isalpha(word[i])) {
            temp[j++] = tolower(word[i]);
        }
    }
    temp[j] = '\0';
    strcpy(word, temp);
}

// Add word to dictionary
void addword(char *word, int position) {
    if (strlen(word) == 0) return;

    for (int i = 0; i < wordcount; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            dictionary[i].count++;
            dictionary[i].position[dictionary[i].poscount++] = position;
            return;
        }
    }
    strcpy(dictionary[wordcount].word, word);
    dictionary[wordcount].count = 1;
    dictionary[wordcount].length = strlen(word);
    dictionary[wordcount].position[0] = position;
    dictionary[wordcount].poscount = 1;
    wordcount++;
}

// Analyze text and fill dictionary
void analyzetext(char *text) {
    char *token;
    int position = 1;

    token = strtok(text, " \n\t,.!?;:-\"()");
    while (token != NULL) {
        cleanword(token);
        addword(token, position);
        position++;
        token = strtok(NULL, " \n\t,.!?;:-\"()");
    }
}

// Display dictionary
void displaydictionary() {
    printf("\n----- Dictionary -----\n");
    for (int i = 0; i < wordcount; i++) {
        printf("word: %s | count: %d | length: %d | positions: ",
               dictionary[i].word,
               dictionary[i].count,
               dictionary[i].length);
        for (int j = 0; j < dictionary[i].poscount; j++) {
            printf("%d ", dictionary[i].position[j]);
        }
        printf("\n");
    }
}

// Search exact word
void searchexact(char *word) {
    cleanword(word);
    for (int i = 0; i < wordcount; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            printf("Found: %s | count: %d | length: %d | positions: ",
                   dictionary[i].word, dictionary[i].count, dictionary[i].length);
            for (int j = 0; j < dictionary[i].poscount; j++)
                printf("%d ", dictionary[i].position[j]);
            printf("\n");
            return;
        }
    }
    printf("Word not found.\n");
}

// Search partial word
void searchpartial(char *word) {
    cleanword(word);
    int found = 0;
    for (int i = 0; i < wordcount; i++) {
        if (strstr(dictionary[i].word, word) != NULL) {
            printf("%s | count: %d | length: %d\n",
                   dictionary[i].word, dictionary[i].count, dictionary[i].length);
            found = 1;
        }
    }
    if (!found) printf("No matching word found.\n");
}

// Sorting functions
int cmpalpha(const void *a, const void *b) {
    return strcmp(((struct wordinfo*)a)->word, ((struct wordinfo*)b)->word);
}
int cmpfreq(const void *a, const void *b) {
    return ((struct wordinfo*)b)->count - ((struct wordinfo*)a)->count;
}
int cmplength(const void *a, const void *b) {
    return ((struct wordinfo*)a)->length - ((struct wordinfo*)b)->length;
}

void sortalphabetical() { qsort(dictionary, wordcount, sizeof(struct wordinfo), cmpalpha); displaydictionary(); }
void sortfrequency() { qsort(dictionary, wordcount, sizeof(struct wordinfo), cmpfreq); displaydictionary(); }
void sortlength() { qsort(dictionary, wordcount, sizeof(struct wordinfo), cmplength); displaydictionary(); }

// Statistics
void showstatistics() {
    if (wordcount == 0) { printf("Dictionary is empty.\n"); return; }

    int total = 0, totalLen = 0, maxLen = 0, minLen = 100, maxFreq = 0;
    char longest[50], shortest[50], mostFreq[50];

    for (int i = 0; i < wordcount; i++) {
        total += dictionary[i].count;
        totalLen += dictionary[i].length * dictionary[i].count;

        if (dictionary[i].length > maxLen) { maxLen = dictionary[i].length; strcpy(longest, dictionary[i].word); }
        if (dictionary[i].length < minLen) { minLen = dictionary[i].length; strcpy(shortest, dictionary[i].word); }
        if (dictionary[i].count > maxFreq) { maxFreq = dictionary[i].count; strcpy(mostFreq, dictionary[i].word); }
    }

    printf("Total words: %d\n", total);
    printf("Unique words: %d\n", wordcount);
    printf("Average length: %.2f\n", (float)totalLen / total);
    printf("Longest word: %s\n", longest);
    printf("Shortest word: %s\n", shortest);
    printf("Most frequent word: %s (%d times)\n", mostFreq, maxFreq);
}


int main() {
    int choice;
    char text[max_text];

    do {
        printf("\n===== Main Menu =====\n");
        printf("1. Enter text and analyze\n");
        printf("2. Display dictionary\n");
        printf("3. Search exact word\n");
        printf("4. Search partial word\n");
        printf("5. Sort words\n");
        printf("6. Statistics\n");
        printf("7. Analyses (palindromes, anagrams, word cloud)\n");
        printf("8. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                wordcount = 0;
                printf("Enter text (up to 2000 chars):\n");
                fgets(text, max_text, stdin);
                analyzetext(text);
                printf("Text analyzed successfully!\n");
                break;
            case 2: displaydictionary(); break;
            case 3:
                printf("Enter word to search: ");
                scanf("%s", text);
                searchexact(text);
                break;
            case 4:
                printf("Enter partial word: ");
                scanf("%s", text);
                searchpartial(text);
                break;


    return 0;
}
