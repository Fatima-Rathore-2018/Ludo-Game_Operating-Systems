//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#ifndef MASTER_THREAD_H
#define MASTER_THREAD_H

#include <pthread.h>
#include <semaphore.h>
#include "player.h"

// External declarations for semaphore and thread ID
extern sem_t semaphore2; // Semaphore for synchronization in master thread
extern pthread_t threadId3; // Thread ID for the master thread

// Function prototype for the master thread function
extern "C" void* masterThread(void* arg); 

// Function prototype to check if two players are teammates
bool areTeammates(Player* player1, Player* player2); 

#endif
