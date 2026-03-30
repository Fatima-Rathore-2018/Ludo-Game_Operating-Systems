//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#include "grid.h"
#include "player.h"
#include "masterThread.h"
#include <iostream>
#include <cctype>
#include <cstdlib>
#include <chrono>
#include <thread>

using namespace std;

#define RESET   "\033[0m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BOLD    "\033[1m"

#define BRIGHT_RED     "\033[91m"
#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN    "\033[96m"
#define BRIGHT_WHITE   "\033[97m"


void clearScreen() 
{
   #ifdef _WIN32
       system("cls");
   #else
       system("clear");
   #endif
}


void moveCursorToTop() {
   cout << "\033[H";
}


void drawFrame(int tokens, Player p1, Player p2, Player p3, Player p4) 
{
   clearScreen();
   moveCursorToTop();


   // Declare arrays for the token symbols and players.
   char* symbols = new char[4];
   char* symbols_upperCase = new char[4];
   Player* players = new Player[numberOfPlayers];


   // Initialize the symbols and players based on the number of players.
    if (numberOfPlayers == 2) {
        symbols[0] = p1.tok[0].token_symbol;
        symbols[1] = p2.tok[0].token_symbol;
        symbols[2] = 'r';
        symbols[3] = 'g';


        players[0] = p1;
        players[1] = p2;
    }
    else if (numberOfPlayers == 3) {
        symbols[0] = p1.tok[0].token_symbol;
        symbols[1] = p2.tok[0].token_symbol;
        symbols[2] = p3.tok[0].token_symbol;
        symbols[3] = 'g';


        players[0] = p1;
        players[1] = p2;
        players[2] = p3;
    }
    else if (numberOfPlayers == 4) {
        symbols[0] = p1.tok[0].token_symbol;
        symbols[1] = p2.tok[0].token_symbol;
        symbols[2] = p3.tok[0].token_symbol;
        symbols[3] = p4.tok[0].token_symbol;
        
        players[0] = p1;
        players[1] = p2;
        players[2] = p3;
        players[3] = p4;
    }


        for (int i = 0; i < 4; i++) {
        symbols_upperCase[i] = toupper(symbols[i]);
    }
  
    // Safe zones for each player.
   const int safeZones_Red[7][2] = {{12, 9}, {13, 9}, {14, 9}, {15, 9}, {16, 9}, {16, 8}, {15, 10}};
   const int safeZones_Yellow[7][2] = {{2, 9}, {3, 9}, {4, 9}, {5, 9}, {6, 9}, {3, 8}, {2, 10}};
   const int safeZones_Blue[7][2] = {{9, 2}, {9, 3}, {9, 4}, {9, 5}, {9, 6}, {8, 2}, {10, 3}};
   const int safeZones_Green[7][2] = {{9, 12}, {9, 13}, {9, 14}, {9, 15}, {9, 16}, {8, 15}, {10, 16}};


    // Array of safe zones for each player.
   const int (*safeZones[4])[2] = {safeZones_Blue, safeZones_Yellow, safeZones_Red, safeZones_Green};

   //draw game board.
   for (int i = 0; i < 19; i++) {
       for (int j = 0; j < 19; j++) 
       {
           bool drawn = false;

           for (int p = 0; p < numberOfPlayers; p++) {
               for (int t = 0; t < tokens; t++) {
                   if (players[p].tok[t].y == i && players[p].tok[t].x == j) {
                       cout << " " << (p == 0 ? BRIGHT_CYAN : p == 1 ? BRIGHT_YELLOW : p == 2 ? BRIGHT_RED : BRIGHT_GREEN) << symbols[p] << RESET << " ";
                       drawn = true;
                       break;
                   }
               }
               if (drawn) break;
           }


           if (!drawn) {
               // Safe Zone.
               for (int p = 0; p < 4; p++) {
                   for (int sz = 0; sz < 7; sz++) {
                       if (safeZones[p][sz][0] == i && safeZones[p][sz][1] == j) {
                           cout << " " << (p == 0 ? BRIGHT_CYAN : p == 1 ? BRIGHT_YELLOW : p == 2 ? BRIGHT_RED : BRIGHT_GREEN) << symbols_upperCase[p] << RESET << " ";
                           drawn = true;
                           break;
                       }
                   }
                   if (drawn) break;
               }


               if (!drawn) {
                   if (i == 0 || i == 18 || j == 0 || j == 18) {
                       cout << " " << BOLD << BRIGHT_WHITE << "-" << RESET << " ";
                   }
                   else if ((i == 8 || i == 9 || i == 10) && (j >= 8 && j <= 10)) {
                       cout << " " << BOLD << BRIGHT_MAGENTA << "H" << RESET << " ";
                   }
                   else if ((i < 7 && j < 7) || (i < 7 && j > 11) || (i > 11 && j < 7) || (i > 11 && j > 11)) {
                       cout << "   ";
                   }
                   else if ((i == 7 && j >= 0 && j <= 18) || (i == 11 && j >= 0 && j <= 18)) {
                       cout << " " << BOLD << BRIGHT_WHITE<< "-" << RESET << " ";
                   }
                   else if ((j == 7 && i >= 0 && i <= 18) || (j == 11 && i >= 0 && i <= 18)) {
                       cout << " " << BOLD << BRIGHT_WHITE << "|" << RESET << " ";
                   }
                   else {
                       cout << " . ";
                   }
               }
           }
       }
       cout << endl;
   }
  
   // Add a small delay to prevent rapid refreshing.
   this_thread::sleep_for(chrono::milliseconds(200));
}


void path1(int distance, Token *t, Player *currentPlayer, int playerIndex) {
   int attr = playerIndex + 1;


   for (int i = 0; i < distance; i++) {
       // Initialize semaphore for thread safety.
       sem_init(&semaphore2, 0, 1);


       // Create and join the thread.
       pthread_create(&threadId3, NULL, &masterThread, &attr);
       pthread_join(threadId3, NULL);


       // Increment token value.
       t->value++;


       // Check if token is not at home and update its position.
       if (!t->home) {
           if (t->y < 18 && t->x == 8 && t->y > 12) {  // Starting from red stop.
               t->y--;
           }
           else if (t->y == 12 && t->x == 8) {  // Red diagonal.
               t->y = 10;
               t->x = 6;
           }
           else if (t->y == 10 && t->x > 1 && t->x < 7) { // Blue row started.
               t->x--;
           }
           else if (t->x == 1 && t->y < 11 && t->y > 8) { // Blue row ended.
               t->y--;
           }
           else if (t->y == 8 && t->x > 0 && t->x < 6) {  // One stop before blue.
               t->x++;
           }
           else if (t->x == 6 && t->y == 8) {   // Blue diagonal.
               t->y = 6;
               t->x = 8;
           }
           else if (t->y < 7 && t->y > 1 && t->x == 8) {  // Yellow row started.
               t->y--;
           }
           else if (t->y == 1 && t->x > 7 && t->x < 10) {
               t->x++;
           }
           else if (t->y > 0 && t->y < 6 && t->x == 10) {  // Before yellow stop.
               t->y++;
           }
           else if (t->x == 10 && t->y == 6) { // Yellow diagonal.
               t->y = 8;
               t->x = 12;
           }
           else if (t->x > 11 && t->x < 17 && t->y == 8) {  // Green row started
               t->x++;
           }
           else if (t->x == 17 && t->y < 10 && t->y > 7) {
               t->y++;
           }
           else if (t->x > 12 && t->x < 18 && t->y == 10) { // One stop before green.
               t->x--;
           }
           else if (t->x == 12 && t->y == 10) { // Green diagonal.
               t->y = 12;
               t->x = 10;
           }
           else if (t->x == 10 && t->y > 11 && t->y < 17) { // Red row started.
               t->y++;
           }
           else if (t->x > 8 && t->x < 11 && t->y == 17) {
               t->x--;
           }
           // Red before home row.
           else if (t->token_symbol == 'r' && t->x == 9 && t->y == 17) {
               t->y--;
           }
           // Blue before home row.
           else if (t->token_symbol == 'b' && t->x == 1 && t->y == 9) {
               t->x++;
           }
           // Yellow before home row.
           else if (t->token_symbol == 'y' && t->x == 9 && t->y == 1) {
               t->y++;
           }
           // Green before home row.
           else if (t->token_symbol == 'g' && t->x == 17 && t->y == 9) {
               t->x--;
           }
           if (t->value > 50) {
               t->value = (t->value % 52);
           }
       }
       else {
           // Handle the case when the token is at home.
           switch (t->token_symbol) {
               case 'b': t->x++; break;
               case 'y': t->y++; break;
               case 'r': t->y--; break;
               case 'g': t->x--; break;
           }
       }


       cout << "Token Updated: Index = " << (t->value % 4)
            << ", x = " << t->x
            << ", y = " << t->y << endl;


       // Draw the updated frame after each move.
       drawFrame(numberOfTokens, player1, player2, player3, player4);
   }
}