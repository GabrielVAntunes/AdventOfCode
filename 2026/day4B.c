#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void getShortestPattern(char line[], int size, char *pattern){
    
    for (int minLength = 1; minLength <= size; minLength++){

        // Firstly we write the current pattern
        for (int i = 0; i < minLength; i++){
            pattern[i] = line[i];
        }

        // Now we test the current pattern
        int isValid = 0;
        for (int i = 0; i < size; i++){
            isValid = (line[i] == pattern[i % minLength]) || (pattern[i % minLength] == '?') || (line[i] == '?');
            if (!isValid){
                break;
            } 
            if ((pattern[i % minLength] == '?') && line[i] != '?'){
                pattern[i % minLength] = line[i];
            }
        }

        if (isValid) return;
    }
    return;
}

void trim(char *string, int size){
    int i = 0;
    while (i < size - 1) i++;
    string[i] = '\0';
}

void main(){
    FILE* file = fopen("day4Input.txt", "r");

    char line[20];
    int answer = 0;
    char acc[20000];

    // Check if the file was opened successfully.
    if (file != NULL) {

        while (fgets(line, sizeof(line), file)) {
            // Line by line
            printf(">> Reading Following: %s", line);
            trim(line, strlen(line));
            strcat(acc, line);
        }

        fclose(file);
    }
    else {
        fprintf(stderr, "Unable to open file!\n");
    }

    char pattern[20000] = "";
    // printf(">> Full String: %s\n", acc);
    getShortestPattern(acc, strlen(acc) - 1, pattern);
    int size = strlen(pattern);
    answer += size;
    printf(">> Found Pattern: %s\n", pattern);
    printf(">> Pattern Size: %d\n\n", size);

    printf(">> We need to know %d Instructions!\n", answer);
}

// Output:
// >> Reading Following: ???og??
// >> Reading Following: ?????
// >> Reading Following: ??yy????
// >> Found Pattern: ygvybrrrvrvbobbrroyygoyyoyboovbyyvvrobyvobv (...)
// >> Pattern Size: 1989
//
// >> We need to know 1989 Instructions!

// Answer: 1989