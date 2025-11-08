#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static int child_run(void){
    long long v=0; unsigned long long c=0;
    for(;;){
        if(v%3==0) printf("[child] cycle=%llu value=%lld (multiple of 3)\n",c,v);
        else       printf("[child] cycle=%llu value=%lld\n",c,v);
        if(v<-500){ puts("[child] below -500, exiting"); return 0; }
        v--; c++; usleep(180000);
    }
}

static void parent_run(void){
    long long v=0; unsigned long long c=0;
    for(;;){
        if(v%3==0) printf("[parent] cycle=%llu value=%lld (multiple of 3)\n",c,v);
        else       printf("[parent] cycle=%llu value=%lld\n",c,v);
        v++; c++; usleep(150000);
    }
}

int main(void){
    pid_t pid=fork();
    if(pid<0){perror("fork"); exit(1);}
    if(pid==0){ exit(child_run()); }
    else{
        parent_run(); // will be preempted only when wait returns after we stop it; keep for output
        int status=0; waitpid(pid,&status,0);
        printf("[parent] child %d finished; exiting\n",pid);
    }
    return 0;
}
