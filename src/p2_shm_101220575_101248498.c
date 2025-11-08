#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include "ipc_keys_101220575_101248498.h"

int main(void){
    key_t key=ftok(".",PROJ_ID); if(key==-1){perror("ftok"); exit(1);}
    int shmid=shmget(key,sizeof(struct shm_data),0666);
    if(shmid<0){perror("shmget"); exit(1);}
    struct shm_data* sh=(struct shm_data*)shmat(shmid,NULL,0);
    if(sh==(void*)-1){perror("shmat"); exit(1);}

    while(sh->p1_counter<=100){
        printf("[P2] waiting… p1_counter=%d\n", sh->p1_counter);
        usleep(120000);
    }
    long long local=0;
    for(;;){
        int m=sh->multiple, p=sh->p1_counter;
        if(local%m==0) printf("[P2] local=%lld (multiple of %d), p1_counter=%d\n",local,m,p);
        else           printf("[P2] local=%lld, p1_counter=%d\n",local,p);
        if(p>500){ puts("[P2] observed >500; finishing"); break; }
        local--; usleep(150000);
    }
    shmdt(sh);
    return 0;
}
