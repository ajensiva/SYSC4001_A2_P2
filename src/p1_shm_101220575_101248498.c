#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include "ipc_keys_101220575_101248498.h"

int main(void){
    key_t key=ftok(".",PROJ_ID); if(key==-1){perror("ftok"); exit(1);}
    int shmid=shmget(key,sizeof(struct shm_data),IPC_CREAT|0666);
    if(shmid<0){perror("shmget"); exit(1);}
    struct shm_data* sh=(struct shm_data*)shmat(shmid,NULL,0);
    if(sh==(void*)-1){perror("shmat"); exit(1);}

    sh->multiple=3; sh->p1_counter=0;

    pid_t pid=fork(); if(pid<0){perror("fork"); exit(1);}
    if(pid==0){ execl("./bin/p2_shm","p2_shm",(char*)NULL); perror("execl"); exit(1); }

    for(;;){
        int m=sh->multiple, v=sh->p1_counter;
        if(v%m==0) printf("[P1] pid=%d p1_counter=%d (multiple of %d)\n",getpid(),v,m);
        else       printf("[P1] pid=%d p1_counter=%d\n",getpid(),v);
        sh->p1_counter=v+1;
        if(sh->p1_counter>500){ puts("[P1] >500; finishing"); break; }
        usleep(100000);
    }
    shmdt(sh);
    return 0;
}
