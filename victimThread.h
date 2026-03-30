//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#ifndef VICTIM_THREAD_H
#define VICTIM_THREAD_H

#include <pthread.h>
#include <semaphore.h>
#include "player.h"

// Semaphore for thread synchronization
extern sem_t semaphore1;

// Add extern keyword to make these functions available to other files
// Function to check if two players are teammates
extern bool areTeammates(Player* player1, Player* player2);

// Thread function for handling victim hit events
void* hitVictimThread(void* attr);

// Function to handle the hit action between an attacker and a victim
void handleHit(Player* attacker, Player* victim, int attackerTokenIndex, int victimTokenIndex);

// Function to reset a token's position for a victim player
void resetToken(Player* victimPlayer, int tokenIndex, int startX, int startY);

#endif