#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num = rand() % 20 + 1, guess;
    printf("Познай числото (1-20)\n");
    for (int tries = 5; tries > 0; tries--) {
        printf("Имаш %d опита: ", tries);
        scanf("%d", &guess);
        if (guess == num) {
            printf("Поздравления! Позна числото!\n");
            return 0;
        } else if (guess < num) {
            printf("По-голямо!\n");
        } else {
            printf("По-малко!\n");
        }
    }
    printf("Край! Числото беше %d\n", num);
}
