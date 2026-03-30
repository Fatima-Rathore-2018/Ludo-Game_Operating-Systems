//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#ifndef PLAYER_THREAD_H
#define PLAYER_THREAD_H

#include <pthread.h>
#include <semaphore.h>
#include "player.h"
#include "victimThread.h"

// Semaphore for thread synchronization
extern sem_t semaphore;

// Global thread identifier for the second thread
extern pthread_t gtid2;

// 2D array to hold some game-related data
extern int x[4][3];

// Thread function for handling player actions
void* playerThread(void* attr);

// Function to allocate memory for game resources
void allocateMemory();

// Function to check if a player's team has won
bool checkTeamWin(Player* player);

// Function to determine if a player can share dice with another player
bool canShareDice(Player* player);

#endif