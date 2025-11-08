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

    int shmid = shmget(key, sizeof(struct shm_data), 0666);
    if (shmid < 0) { perror("shmget"); exit(1); }

    int semid = semget(key, 1, 0666);
    if (semid < 0) { perror("semget"); exit(1); }

    struct shm_data *sh = (struct shm_data*) shmat(shmid, NULL, 0);
    if (sh == (void*)-1) { perror("shmat"); exit(1); }

    /* wait until parent counter > 100 (protected check) */
    for (;;) {
        sem_down(semid);
        int ready = (sh->p1_counter > 100);
        sem_up(semid);
        if (ready) break;
        printf("[P2] waiting... p1_counter=%d\n", sh->p1_counter);
        usleep(120000);
    }

    long long value = 0;
    for (;;) {
        sem_down(semid);
        int m = sh->multiple;
        int p = sh->p1_counter;
        int done = (p > 500);
        if (value % m == 0)
            printf("[P2] local=%lld (multiple of %d), p1_counter=%d\n", value, m, p);
        else
            printf("[P2] local=%lld, p1_counter=%d\n", value, p);
        sem_up(semid);

        if (done) { puts("[P2] Done (>500)"); break; }
        value--;
        usleep(150000);
    }

    shmdt(sh);
    return 0;
}
