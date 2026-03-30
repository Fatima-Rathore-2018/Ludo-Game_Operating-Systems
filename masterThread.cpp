//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#include "masterThread.h"
#include "playerThread.h"
#include "grid.h"
#include <iostream>
#include <atomic>
using namespace std;


sem_t semaphore2;
pthread_t threadId3;
atomic<int> position(0);


void* masterThread(void* arg) 
{
   //cout << "Entering Master Thread..." << endl;
   cout.flush();


   int playerIndex = *(int*)arg;
   Player* currentPlayer = getPlayer(playerIndex);
   if (!currentPlayer) {
       cout << "Invalid player index" << endl;
       pthread_exit(NULL);
   }


   // In team mode, find teammate
   Player* teammate = nullptr;
   if (currentPlayer->isTeamMode) {
       for (int i = 1; i <= numberOfPlayers; i++) {
           Player* p = getPlayer(i);
           if (p && areTeammates(currentPlayer, p) && p != currentPlayer) {
               teammate = p;
               break;
           }
       }
   }


   // Modified check for game continuation
   if (!currentPlayer->isTeamMode && (!currentPlayer->inGame || currentPlayer->is_win)) {
       cout << "Player not in game or already won. " << endl;
       cout.flush();
       pthread_exit(NULL);
   }


//    // For team mode, only exit if both team members have won
//    if (currentPlayer->isTeamMode && teammate) {
//        if (currentPlayer->is_win && teammate->is_win) {
//            cout << "Both team members have won. Exiting masterThread." << endl;
//            cout << "Player " << currentPlayer->tok[0].token_symbol << " and Player " << teammate->tok[0].token_symbol << " have won!" << endl;
//            cout.flush();
//            pthread_exit(NULL);
//        }
//    }


   sem_wait(&semaphore2);


   // Update home status
   for (int i = 0; i < numberOfTokens; i++) {
        if (currentPlayer->tok[i].value >= 50 && currentPlayer->hitRate > 0) {
            currentPlayer->tok[i].home = true;
            cout << "Player " << currentPlayer->tok[0].token_symbol << " token " << i << " can enter home now!" << endl;
            cout << "Player " << currentPlayer->tok[0].token_symbol << " hit rate " << currentPlayer->hitRate << endl;
        } else {
            currentPlayer->tok[i].home = false;
        }
   }


   // Check win conditions
   bool allTokensWon = true;
   for (int i = 0; i < numberOfTokens; i++) 
   {
       cout.flush();


       bool tokenWon = false;
       if (currentPlayer->tok[i].token_symbol == 'b' && currentPlayer->tok[i].x == 7 && currentPlayer->tok[i].y == 9) {
           tokenWon = true;
       } else if (currentPlayer->tok[i].token_symbol == 'y' && currentPlayer->tok[i].x == 9 && currentPlayer->tok[i].y == 7) {
           tokenWon = true;
       } else if (currentPlayer->tok[i].token_symbol == 'r' && currentPlayer->tok[i].x == 9 && currentPlayer->tok[i].y == 11) {
           tokenWon = true;
       } else if (currentPlayer->tok[i].token_symbol == 'g' && currentPlayer->tok[i].x == 11 && currentPlayer->tok[i].y == 9) {
           tokenWon = true;
       }


       if (tokenWon) {
           currentPlayer->tok[i].win = true;
       }
      
       if (!currentPlayer->tok[i].win) {
           allTokensWon = false;
       }


       cout.flush();
   }


   // Handle player elimination due to no sixes
   if (currentPlayer->turns_without_six >= 20) {
       currentPlayer->inGame = false;
       cout << "Player " << currentPlayer->tok[0].token_symbol << " eliminated due to no sixes" << endl;
       cout.flush();
       sem_post(&semaphore2);
       pthread_exit(NULL);
   }


   // Handle win condition with team mode consideration
   if (allTokensWon && !currentPlayer->is_win) 
   {
       currentPlayer->is_win = true;
       currentPlayer->position = ++position;
      
       if (currentPlayer->isTeamMode) {
           // In team mode, only set inGame to false if both team members have won
           if (teammate && teammate->is_win) {
               currentPlayer->inGame = false;
               cout << "Both team members have won! Team " << currentPlayer->teamNumber
                    << " has completed the game!" << endl;
           } else {
               cout << "Player " << currentPlayer->tok[0].token_symbol
                    << " has won and secured position " << currentPlayer->position
                    << " but will continue rolling for teammate "
                    << teammate->tok[0].token_symbol << "!" << endl;
           }
       } else {
           currentPlayer->inGame = false;
           cout << "Player " << currentPlayer->tok[0].token_symbol
                << " has won and secured position " << currentPlayer->position
                << " in the game!" << endl;
       }
      
       cout.flush();
       sem_post(&semaphore2);
      
       // Return success only if both team members have won or it's individual mode
       if (!currentPlayer->isTeamMode || (teammate && teammate->is_win)) {
           pthread_exit((void*)1);
       }
   }


   // Modified check for game continuation in team mode
   if (currentPlayer->isTeamMode) {
       // Check if any team has won (both members must win)
       bool team1Won = true;  // Start as true, set to false if any member hasn't won
       bool team2Won = true;
       
       for (int i = 1; i <= numberOfPlayers; i++) {
           Player* p = getPlayer(i);
           if (p->teamNumber == 1 && !p->is_win) {
               team1Won = false;
           }
           if (p->teamNumber == 2 && !p->is_win) {
               team2Won = false;
           }
       }

       // If any team has won (both members), end the game for all players
       if (team1Won || team2Won) {
           for (int i = 1; i <= numberOfPlayers; i++) {
               Player* p = getPlayer(i);
               p->inGame = false;
               if ((team1Won && p->teamNumber == 1) || (team2Won && p->teamNumber == 2)) {
                   p->is_win = true;
               }
           }
           sem_post(&semaphore2);
           pthread_exit((void*)1);
       }
   }


   //cout << "Releasing semaphore 2" << endl;
   cout.flush();
   sem_post(&semaphore2);
   pthread_exit(NULL);
}