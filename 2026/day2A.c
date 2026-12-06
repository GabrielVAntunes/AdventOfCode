// The robot follows this pattern: r -> o -> y -> g -> b -> v -> REPEAT...

// Our objective it to calculate the distance between jumps in this sequence

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct lligada {
char letter;
struct lligada *prox;
} *LInt;

LInt newNode(char val) {
    LInt new = malloc(sizeof(struct lligada));
    new->letter = val;
    new->prox = NULL;
    return new;
}

LInt fromArrayCircular(char arr[], int size) {
    if (size == 0) return NULL;

    LInt head = newNode(arr[0]), tail = head;
    for (int i = 1; i < size; i++) {
        tail->prox = newNode(arr[i]);
        tail = tail->prox;
    }

    tail->prox = head; 

    return head;
}

int getDistance(char *list, int listSize, LInt path) {
    int sum = 0;
    int isFirst = 1;
    for (int i = 0; i < listSize; i++) {
        isFirst = 1;
        while(list[i] != path->letter) {
            isFirst = 0;
            sum++;
            path = path->prox;
            printf(">> Currently on [ %c ] and traveled %d meters\n", path->letter, sum);
        }

        if (isFirst) {
            sum += 6;
            printf(">> Currently on [ %c ] and traveled %d meters\n", path->letter, sum);
        } 
    }
    return sum;
}

int main() {
    
    char pattern[] = "roygbv";
    LInt path = fromArrayCircular(pattern, 6);

    char INPUT[] = "rbvvbgvvvbbgorrbrrgvvbvrbrvbbgobvrbvbboggovvgovorbvvobrrrvgrbbovbvbbvovvgvbbvrgbbobvbrrbogobbobgrbvgbvrrvgvvbvbrovbvboovoovbgbboovoobobobvovogvrobvvvvvvbvrbvbbooroogobrorvobrovovgbvbvbborrrbvrorobvogvvrvbgbbvbrgboobbrgbvbrvbggbogovrvrvrbvbvvvbvogrvbvrvorovbvorobovrvogrvrgbgvvrrbrbvvvbvvovvorrvbvbrvbvogvgvrrggrgrvbgvbbvobrogrbbvrrggobvvvbvvbgbrvgovbbgrbvgrvobvbbbvrgovrvbbvooobrrrrgvvbgooggrvvbvrobvrvbobvbvrorbvoobrbrvvvoooovoggbbborgrgobvgorobvvbvborgvovvrrrgvgvbgobobobvborgrbvovovvvbvgrrbvbggbrvobogovvrvvgvrbvgvobvvbbbrrvrgbvvbovbbgvobvvgbbovrogbogbvgbbbvvvobrbvvbgvvboboggbbrborbbbvbvbobogovvvboovbvbrvovvgbbrroroobobvbgvrgbroogrovbrrrbobvvrobbgogrbrvvbrggvvrogoorvvovbggbovvgvbvrorvbovrvboorbrvbrrborbvovrvbovvvbvbrbrvvgorvbovbvvbgorvvvvbrorvgrovvvrbbbvggobbvobvvbbgbbrbgboogrobrooobbogbgbovovrbvvogrrrvvrbbvvbrovogogobrvgvovbovogbrovbobrobrvvbooovvobbvvgbgboobbrvbbovvbbrvbbbovvbobooovvbobgvvvovvggrvbrbbbvbvbrbogbrgvgovrvbrgvovbrvvvvovovvvvorrbvgogrvbbbrborrvbvvogvv";

    int distance = getDistance(INPUT, strlen(INPUT), path);

    printf(">> The distance traveled by the robot was: %d\n", distance);
}

// Output:
// >> Currently on [ r ] and traveled 6 meters
// >> Currently on [ o ] and traveled 7 meters
// >> Currently on [ y ] and traveled 8 meters
// ...
// >> Currently on [ b ] and traveled 3520 meters
// >> Currently on [ v ] and traveled 3521 meters
// >> Currently on [ v ] and traveled 3527 meters
// >> The distance traveled by the robot was: 3527

// Answer:
// 3527