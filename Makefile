CC=gcc
CFLAGS=-std=c11 -O2 -Wall -Wextra -pedantic -Iinclude
BIN=bin

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
  LDFLAGS=
else
  LDFLAGS=-lrt
endif

# --- filenames with student numbers ---
H=include/ipc_keys_101220575_101248498.h

S1=src/p1_basic_101220575_101248498.c
S2=src/p2_child_101220575_101248498.c
S3=src/p1_wait_101220575_101248498.c
S4=src/p1_shm_101220575_101248498.c
S5=src/p2_shm_101220575_101248498.c
S6=src/p1_shm_sem_101220575_101248498.c
S7=src/p2_shm_sem_101220575_101248498.c

all: p1_basic p2_child p1_wait p1_shm p2_shm p1_shm_sem p2_shm_sem

p1_basic: $(S1)
	$(CC) $(CFLAGS) $(S1) -o $(BIN)/$@

p2_child: $(S2)
	$(CC) $(CFLAGS) $(S2) -o $(BIN)/$@

p1_wait: $(S3)
	$(CC) $(CFLAGS) $(S3) -o $(BIN)/$@

p1_shm: $(S4) $(H)
	$(CC) $(CFLAGS) $(S4) -o $(BIN)/$@ $(LDFLAGS)

p2_shm: $(S5) $(H)
	$(CC) $(CFLAGS) $(S5) -o $(BIN)/$@ $(LDFLAGS)

p1_shm_sem: $(S6) $(H)
	$(CC) $(CFLAGS) $(S6) -o $(BIN)/$@ $(LDFLAGS)

p2_shm_sem: $(S7) $(H)
	$(CC) $(CFLAGS) $(S7) -o $(BIN)/$@ $(LDFLAGS)

clean:
	rm -f $(BIN)/*
