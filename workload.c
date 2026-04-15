#include <stdio.h>
#include <unistd.h>

int main() {
    while(1) {
        printf("Workload processing...\n");
        sleep(5);
    }
    return 0;
}