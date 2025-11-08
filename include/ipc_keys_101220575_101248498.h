#pragma once
#define _XOPEN_SOURCE 700
#define PROJ_ID  0x42

struct shm_data {
    int multiple;    // which multiple to announce (default 3)
    int p1_counter;  // parent counter (Process 1)
};
