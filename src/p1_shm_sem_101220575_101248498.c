#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include "ipc_keys_101220575_101248498.h"

static void sem_down(int semid) {
    struct sembuf op = (struct sembuf){ .sem_num=0, .sem_op=-1, .sem_flg=0 };
    if (semop(semid, &op, 1) < 0) { perror("semop down"); exit(1); }
}
static void sem_up(int semid) {
    struct sembuf op = (struct sembuf){ .sem_num=0, .sem_op=+1, .sem_flg=0 };
    if (semop(semid, &op, 1) < 0) { perror("semop up"); exit(1); }
}

int main(void) {
    key_t key = ftok(".", PROJ_ID);
    if (key == -1) { perror("ftok"); exit(1); }

    int shmid = shmget(key, sizeof(struct shm_data), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget"); exit(1); }

    int semid = semget(key, 1, IPC_CREAT | 0666);
    if (semid < 0) { perror("semget"); exit(1); }
    if (semctl(semid, 0, SETVAL, 1) < 0) { perror("semctl SETVAL"); exit(1); }

    struct shm_data *sh = (struct shm_data*) shmat(shmid, NULL, 0);
    if (sh == (void*)-1) { perror("shmat"); exit(1); }

    /* init protected */
    sem_down(semid);
    sh->multiple = 3;
    sh->p1_counter = 0;
    sem_up(semid);

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }
    if (pid == 0) {
        execl("./bin/p2_shm_sem", "p2_shm_sem", (char*)NULL);
        perror("execl");
        exit(1);
    }

    for (;;) {
        sem_down(semid);
        int m = sh->multiple;
        int v = sh->p1_counter;
        if (v % m == 0) printf("[P1] p1_counter=%d (multiple of %d)\n", v, m);
        else            printf("[P1] p1_counter=%d\n", v);
        sh->p1_counter = v + 1;
        int done = (sh->p1_counter > 500);
        sem_up(semid);

        if (done) { puts("[P1] Done (>500)"); break; }
        usleep(100000);
    }

    shmdt(sh);
    return 0;
}
