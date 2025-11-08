#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void){
    long long value=0; unsigned long long cycles=0;
    for(;;){
        if(value%3==0) printf("[child]  cycle=%llu value=%lld is a multiple of 3\n",cycles,value);
        else           printf("[child]  cycle=%llu value=%lld\n",cycles,value);
        value--; cycles++; usleep(200000);
    }
}
