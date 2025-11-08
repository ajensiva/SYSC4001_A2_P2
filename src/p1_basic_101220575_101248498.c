#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

static void run_parent(void){
    long long value=0; unsigned long long cycles=0;
    for(;;){
        if(value%3==0) printf("[parent] cycle=%llu value=%lld is a multiple of 3\n",cycles,value);
        else           printf("[parent] cycle=%llu value=%lld\n",cycles,value);
        value++; cycles++; usleep(180000);
    }
}

int main(void){
    pid_t pid=fork();
    if(pid<0){perror("fork"); exit(1);}
    if(pid==0){
        execl("./bin/p2_child","p2_child",(char*)NULL);
        perror("execl"); exit(1);
    } else {
        run_parent();
    }
    return 0;
}
