#include <stdio.h>

#define SIZE 5

int buffer[SIZE];
int in = 0, out = 0, count = 0;

void produce(int item) {
    if(count == SIZE) {
        printf("Buffer is Full\n");
        return;
    }
    buffer[in] = item;
    in = (in + 1) % SIZE;
    count++;
    printf("Produced: %d\n", item);
}

void consume() {
    if(count == 0) {
        printf("Buffer is Empty\n");
        return;
    }
    int item = buffer[out];
    out = (out + 1) % SIZE;
    count--;
    printf("Consumed: %d\n", item);
}

int main() {
    produce(10);
    produce(20);
    produce(30);

    consume();
    consume();

    produce(40);
    produce(50);

    consume();
    consume();
    consume();

    return 0;
}