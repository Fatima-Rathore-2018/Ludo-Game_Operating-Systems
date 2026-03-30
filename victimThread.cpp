//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#include "victimThread.h"
#include "grid.h"
#include <iostream>
#include <unistd.h>

using namespace std;

// Semaphore for thread synchronization
sem_t semaphore1;

// Initial positions for player tokens
const int p1_initial_positions[4][2] = {{5, 5}, {5, 2}, {2, 2}, {2, 5}};
const int p2_initial_positions[4][2] = {{13, 5}, {13, 2}, {16, 5}, {16, 2}};
const int p3_initial_positions[4][2] = {{5, 13}, {5, 16}, {2, 13}, {2, 16}};
const int p4_initial_positions[4][2] = {{13, 13}, {13, 16}, {16, 13}, {16, 16}};

// Function to reset a token's position for a victim player
void resetToken(Player* victimPlayer, int tokenIndex, int startX, int startY) 
{
    char symbol = victimPlayer->tok[0].token_symbol;
    int numberofPlayer = 0;

    // Determine the player number based on the token symbol
    if(symbol == 'b') {
        numberofPlayer = 1;
    } 
    else if(symbol == 'y') {
        numberofPlayer = 2;
    } 
    else if(symbol == 'r') {
        numberofPlayer = 3;
    } 
    else if(symbol == 'g') {
        numberofPlayer = 4;
    }

    // Set the starting position based on the player number
    switch (numberofPlayer) {
        case 1:
            startX = p1_initial_positions[tokenIndex][0];
            startY = p1_initial_positions[tokenIndex][1];
            break;
        case 2:
            startX = p2_initial_positions[tokenIndex][0];
            startY = p2_initial_positions[tokenIndex][1];
            break;
        case 3:
            startX = p3_initial_positions[tokenIndex][0];
            startY = p3_initial_positions[tokenIndex][1];
            break;
        case 4:
            startX = p4_initial_positions[tokenIndex][0];
            startY = p4_initial_positions[tokenIndex][1];
            break;
    }

    // Reset the token's properties
    victimPlayer->tok[tokenIndex].value = -1;
    victimPlayer->tok[tokenIndex].is_open = false;
    victimPlayer->tok[tokenIndex].home = false;
    victimPlayer->tok[tokenIndex].x = startX;
    victimPlayer->tok[tokenIndex].y = startY;
}

// Function to check if two players are teammates
bool areTeammates(Player* player1, Player* player2) {
    return (player1->teamNumber == player2->teamNumber) && (player1->teamNumber != 0);
}

// Function to handle the hit action between an attacker and a victim
void handleHit(Player* attacker, Player* victim, int attackerTokenIndex, int victimTokenIndex) {
    Token& attackerToken = attacker->tok[attackerTokenIndex];
    Token& victimToken = victim->tok[victimTokenIndex];

    // Check if the attacker and victim are not teammates
    if (!areTeammates(attacker, victim)) 
    {
        // Check if the tokens are in the same position and the victim's token is open
        if (attackerToken.x == victimToken.x && attackerToken.y == victimToken.y &&
            victimToken.is_open && !victimToken.safe) 
        {
            // Check if the victim's token is part of a team block
            if (!victim->hasTeamBlock(victimToken.x, victimToken.y)) 
            {
                resetToken(victim, victimTokenIndex, victim->tok[0].x, victim->tok[0].y);
                attacker->hitRate++;
                cout << "Player " << attackerToken.token_symbol << " hit Player " << victimToken.token_symbol << "'s Token!" << endl;
                cout << "Player " << attackerToken.token_symbol << " hit rate is: " << attacker->hitRate << "!" << endl;
                sleep(1.5);
            } 
            else 
            {
                cout << "Player " << attackerToken.token_symbol << " cannot hit Player " << victimToken.token_symbol << "'s Token due to a team block!" << endl;
                //sleep(1.5);
            }
        }
    } 
    else 
    {
        // Teammates can occupy the same space without hitting each other
        cout << "Players " << attackerToken.token_symbol << " and " << victimToken.token_symbol << " are teammates and can share the same space." << endl;
        //sleep(1.5);
    }
}

// Thread function for handling victim hit events
void* hitVictimThread(void* attr) 
{
    int temp = *(int*)attr;
    //cout << "Entering hitVictimThread for player " << temp << endl;
    Player* tempPlayer = getPlayer(temp);

    // Check if the player is valid and in the game
    if (!tempPlayer || !tempPlayer->inGame || tempPlayer->is_win) 
    {
        //cout << "hitVictimThread exiting early for player " << temp << endl;
        pthread_exit((void*) "No action required.");
    }

    sem_wait(&semaphore1); // Wait for semaphore
    for (int i = 0; i < numberOfTokens; ++i) 
    {
        Token& tempToken = tempPlayer->tok[i];
        if (tempToken.is_open) {
            for (int j = 1; j <= numberOfPlayers; ++j) 
            {
                if (j != temp) {
                    Player* otherPlayer = getPlayer(j);
                    for (int k = 0; k < numberOfTokens; ++k) {
                        handleHit(tempPlayer, otherPlayer, i, k);
                    }
                }
            }
        }
    }
    sem_post(&semaphore1); // Release semaphore
    //cout << "Exiting hitVictimThread for player " << temp << endl;
    pthread_exit((void*) "Hit processing completed.");
}