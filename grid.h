//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#ifndef GRID_H
#define GRID_H

#include "player.h"

extern int numberOfTokens;
extern int numberOfPlayers;

void drawFrame(int tokens, Player p1, Player p2, Player p3, Player p4);

// Handles movement along path 1 of the game board
void path1(int distance, Token *t, Player *currentPlayer, int playerIndex);

#endif
