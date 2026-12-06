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

        if (isFirst == 1) {
            sum += 6;
            printf(">> Currently on [ %c ] and traveled %d meters\n", path->letter, sum);
        } 
    }
    return sum;
}

int getIndex(char *string, char letter){
    int i = 0;
    for (i; i < 6; i++) {
        if (string[i] == letter) return i; 
    }
    return -1;
}

int isLessDistant(char curr, char next){
    char order[] = "rvbgyo";
    return (getIndex(order, curr) > getIndex(order, next)) ? 1 : 0;
}

void swap(char *arr, int i, int j)
{
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// bubbleSort
// r < v < b < g < y < o
void rearrange(char arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {

        for (int j = 0; j < n - i - 1; j++)
        {
            if (isLessDistant(arr[j], arr[j+1]))
                swap(arr, j, j + 1);
        }
    }
}

int main() {
    
    char pattern[] = "roygbv";
    LInt path = fromArrayCircular(pattern, 6);

    char INPUT[] = "rbvvbgvvvbbgorrbrrgvvbvrbrvbbgobvrbvbboggovvgovorbvvobrrrvgrbbovbvbbvovvgvbbvrgbbobvbrrbogobbobgrbvgbvrrvgvvbvbrovbvboovoovbgbboovoobobobvovogvrobvvvvvvbvrbvbbooroogobrorvobrovovgbvbvbborrrbvrorobvogvvrvbgbbvbrgboobbrgbvbrvbggbogovrvrvrbvbvvvbvogrvbvrvorovbvorobovrvogrvrgbgvvrrbrbvvvbvvovvorrvbvbrvbvogvgvrrggrgrvbgvbbvobrogrbbvrrggobvvvbvvbgbrvgovbbgrbvgrvobvbbbvrgovrvbbvooobrrrrgvvbgooggrvvbvrobvrvbobvbvrorbvoobrbrvvvoooovoggbbborgrgobvgorobvvbvborgvovvrrrgvgvbgobobobvborgrbvovovvvbvgrrbvbggbrvobogovvrvvgvrbvgvobvvbbbrrvrgbvvbovbbgvobvvgbbovrogbogbvgbbbvvvobrbvvbgvvboboggbbrborbbbvbvbobogovvvboovbvbrvovvgbbrroroobobvbgvrgbroogrovbrrrbobvvrobbgogrbrvvbrggvvrogoorvvovbggbovvgvbvrorvbovrvboorbrvbrrborbvovrvbovvvbvbrbrvvgorvbovbvvbgorvvvvbrorvgrovvvrbbbvggobbvobvvbbgbbrbgboogrobrooobbogbgbovovrbvvogrrrvvrbbvvbrovogogobrvgvovbovogbrovbobrobrvvbooovvobbvvgbgboobbrvbbovvbbrvbbbovvbobooovvbobgvvvovvggrvbrbbbvbvbrbogbrgvgovrvbrgvovbrvvvvovovvvvorrbvgogrvbbbrborrvbvvogvv";
    rearrange(INPUT, strlen(INPUT));

    printf(">> The rearranged INPUT: %s\n", INPUT);

    int distance = getDistance(INPUT, strlen(INPUT), path);

    printf(">> The distance traveled by the robot was: %d\n", distance);
}

// Output:
// >> Currently on [ r ] and traveled 6 meters
// >> Currently on [ r ] and traveled 12 meters
// >> Currently on [ r ] and traveled 18 meters
// ...
// >> Currently on [ o ] and traveled 5839 meters
// >> Currently on [ o ] and traveled 5845 meters
// >> Currently on [ o ] and traveled 5851 meters
// >> The distance traveled by the robot was: 5851

// Answer:
// 5851