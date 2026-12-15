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

void main(){
    FILE* file = fopen("day4Input.txt", "r");

    char line[20];
    int answer = 0;

    // Check if the file was opened successfully.
    if (file != NULL) {

        while (fgets(line, sizeof(line), file)) {
            // Line by line
            printf(">> Reading Following: %s", line);
            // printf("Size Line: %ld\n", strlen(line) - 1);
            char pattern[20] = "";
            getShortestPattern(line, strlen(line) - 1, pattern);
            int size = strlen(pattern);
            answer += size;
            printf(">> Found Pattern: %s\n", pattern);
            printf(">> Pattern Size: %d\n\n", size);
        }

        fclose(file);
    }
    else {
        fprintf(stderr, "Unable to open file!\n");
    }

    printf(">> We need to know %d Instructions!\n", answer);
}

// Output:
// >> Reading Following: ???og??
// >> Found Pattern: go
// >> Pattern Size: 2
//
// >> Reading Following: ?????
// >> Found Pattern: ?
// >> Pattern Size: 1
//
// >> Reading Following: ??yy????
// >> Found Pattern: y
// >> Pattern Size: 1
//
// >> We need to know 7909 Instructions!
//
// Answer: 7909