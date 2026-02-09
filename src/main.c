#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCE_LENGTH 1024
#define MAX_WORD_LENGTH 256
#define MAX_PAIRS 200
#define MAX_CHARACTERS 128
#define MAX_WORDS 128

int maxWordLength(char *sentence) {
    int maxLen = 0;
    int len = 0;
    char temp[MAX_SENTENCE_LENGTH];
    strcpy(temp, sentence);
    char *token = strtok(temp, " ");
    while (token != NULL) {
        len = strlen(token);
        if (len > maxLen) {
            maxLen = len;
        }
        token = strtok(NULL, " ");
    }
    return maxLen;
}

int get_max_word_length(char questions[MAX_PAIRS][MAX_SENTENCE_LENGTH], char answers[MAX_PAIRS][MAX_SENTENCE_LENGTH], int pairCount) {
    int max_len = 0;
    int i;
    int len;
    
    for (i = 0; i < pairCount; i++) {
        len = maxWordLength(questions[i]);
        if (len > max_len) {
            max_len = len;
        }
        len = maxWordLength(answers[i]);
        if (len > max_len) {
            max_len = len;
        }
    }
    return max_len;
}

int get_max_words(char questions[MAX_PAIRS][MAX_SENTENCE_LENGTH], char answers[MAX_PAIRS][MAX_SENTENCE_LENGTH], int pairCount) {
    int max_words = 0, word_count = 0;
    int i;
    char temp[MAX_SENTENCE_LENGTH];

    for (i = 0; i < pairCount; i++) {
        strcpy(temp, questions[i]);
        char *token = strtok(temp, " ");
        word_count = 0;
        while (token != NULL) {
            word_count++;
            token = strtok(NULL, " ");
        }
        if (word_count > max_words) max_words = word_count;

        strcpy(temp, answers[i]);
        token = strtok(temp, " ");
        word_count = 0;
        while (token != NULL) {
            word_count++;
            token = strtok(NULL, " ");
        }
        if (word_count > max_words) max_words = word_count;
    }
    return max_words;
}

void get_unique_chars(char questions[MAX_PAIRS][MAX_SENTENCE_LENGTH], char answers[MAX_PAIRS][MAX_SENTENCE_LENGTH], int pairCount, char *unique_chars, int *num_unique) {
    int char_map[MAX_CHARACTERS] = {0};
    int i, j;
    char c;
    *num_unique = 0;
    for (i = 0; i < pairCount; i++) {
        char q[MAX_SENTENCE_LENGTH];
        char a[MAX_SENTENCE_LENGTH];
        strcpy(q, questions[i]);
        strcpy(a, answers[i]);

        for (j = 0; q[j] != '\0'; j++) {
            c = q[j];
            if (c >= 32 && c < 127 && c != ' ' && !char_map[c]) {
                char_map[c] = 1;
                unique_chars[(*num_unique)++] = c;
            }
        }

        for (j = 0; q[j] != '\0'; j++) {
            c = a[j];
            if (c >= 32 && c < 127 && c != ' ' && !char_map[c]) {
                char_map[c] = 1;
                unique_chars[(*num_unique)++] = c;
            }
        }
    }
}

int tokenizeSentence(char *sentence, char words[MAX_WORDS][MAX_WORD_LENGTH]) {

    int wordCount = 0;
    char temp[MAX_SENTENCE_LENGTH];

    strcpy(temp, sentence);
    char *token = strtok(temp, " ");

    while (token != NULL && wordCount < MAX_WORDS) {

        strncpy(words[wordCount], token, MAX_WORD_LENGTH - 1);
        words[wordCount][MAX_WORD_LENGTH - 1] = '\0';
        wordCount++;
        token = strtok(NULL, " ");
        
    }
    return wordCount;
}

void oneHotEncodeWord(char *word, int maxWordLength, int wordLength, char *unique_chars, int num_unique, int encoding[MAX_WORD_LENGTH][MAX_CHARACTERS]) {
    int i, j;
    for (i = 0; i < maxWordLength; i++) {
        for (j = 0; j < num_unique; j++) {

            encoding[i][j] = 0;

        }
    }
    for (i = 0; i < wordLength && i < maxWordLength; i++) {

        char c = word[i];

        for (j = 0; j < num_unique; j++) {

            if (c == unique_chars[j]) {
                encoding[i][j] = 1;
                break;
            }

        }
    }
}

int main() {
    char line[MAX_SENTENCE_LENGTH];
    char questions[MAX_PAIRS][MAX_SENTENCE_LENGTH];
    char answers[MAX_PAIRS][MAX_SENTENCE_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    char unique_chars[MAX_CHARACTERS];

    char *newline;

    int pairCount = 0;
    int is_question = 0;
    int max_word_length, max_words;
    int num_unique = 0;
    int max_embedding_len = 0;
    int i, wordCount, j, k, l;

    FILE *file = fopen("dataset.txt", "r");
    if (file == NULL) {
        printf("Error: Unable to open dataset.txt\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)) {
        newline = strchr(line, '\n');

        if (newline != NULL) {
            *newline = '\0';
        }

        if (strncmp(line, "---", 3) == 0) {
            is_question = 0;
            continue;
        }

        if (strncmp(line, "Q:", 2) == 0) {
            strcpy(questions[pairCount], line + 2);
            is_question = 1;
        } else if (strncmp(line, "A:", 2) == 0 && is_question) {
            strcpy(answers[pairCount], line + 2);
            pairCount++;
            is_question = 0;
        }
    }

    fclose(file);

    max_word_length = get_max_word_length(questions, answers, pairCount);
    max_words = get_max_words(questions, answers, pairCount);
    get_unique_chars(questions, answers, pairCount, unique_chars, &num_unique);

    max_embedding_len = max_words * (max_word_length * num_unique);
    

    FILE *outFile = fopen("embeddings.txt", "w");

    if (outFile == NULL) {
        printf("Error: Unable to open embeddings.txt\n");
        return 1;
    }
    
    
    fprintf(outFile, "Metadata part\n");
    fprintf(outFile, "#####\n");
    fprintf(outFile, "Maximum embedding length: %d\n", max_embedding_len);
    fprintf(outFile, "Dimension of word embeddings: %d\n", max_word_length * num_unique);
    fprintf(outFile, "Number of question-answer pairs: %d\n", pairCount);
    fprintf(outFile, "#####\n");

    for (i = 0; i < pairCount; i++) {

        wordCount = tokenizeSentence(questions[i], words);

        fprintf(outFile, "Question: ");

        for (j = 0; j < max_words - wordCount; j++) {

            int padding[MAX_WORD_LENGTH][MAX_CHARACTERS] = {{0}};

            for (k = 0; k < max_word_length; k++) {
                for (l = 0; l < num_unique; l++) {

                    fprintf(outFile, "%d", padding[k][l]);

                }
            }
        }

        for (j = 0; j < wordCount; j++) {

            int wordLength = strlen(words[j]);
            int encoding[MAX_WORD_LENGTH][MAX_CHARACTERS];

            oneHotEncodeWord(words[j], max_word_length, wordLength, unique_chars, num_unique, encoding);

            for (k = 0; k < max_word_length; k++) {
                for (l = 0; l < num_unique; l++) {
                    fprintf(outFile, "%d", encoding[k][l]);
                }
            }
        }

        fprintf(outFile, "\n");

        wordCount = tokenizeSentence(answers[i], words);
        fprintf(outFile, "Answer: ");
        for (j = 0; j < max_words - wordCount; j++) {

            int padding[MAX_WORD_LENGTH][MAX_CHARACTERS] = {{0}};

            for (k = 0; k < max_word_length; k++) {
                for (l = 0; l < num_unique; l++) {

                    fprintf(outFile, "%d", padding[k][l]);

                }
            }
        }


        for (j = 0; j < wordCount; j++) {
            int wordLength = strlen(words[j]);
            int encoding[MAX_WORD_LENGTH][MAX_CHARACTERS];
            oneHotEncodeWord(words[j], max_word_length, wordLength, unique_chars, num_unique, encoding);
            for (k = 0; k < max_word_length; k++) {
                for (l = 0; l < num_unique; l++) {
                    fprintf(outFile, "%d", encoding[k][l]);
                }
            }
        }
        fprintf(outFile, "\n");
        if (i < pairCount - 1) {
            fprintf(outFile, "---\n");
        }
    }

    fclose(outFile);
    return 0;
}