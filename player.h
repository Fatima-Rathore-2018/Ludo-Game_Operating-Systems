//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>

// Structure representing a game token
struct Token 
{
    int value;          // Current value/position of the token
    int x, y;          // Coordinates of the token on the game board
    bool is_open;      // Indicates if the token is open for movement
    bool home;         // Indicates if the token is at home position
    bool safe;         // Indicates if the token is in a safe position
    bool win;          // Indicates if the token has reached the winning position
    char token_symbol; // Symbol representing the token (e.g., 'r' for red)

    Token(); // Default constructor
    Token(int v, int x1, int y1, bool o, bool s, bool w, char sy); // Parameterized constructor
};

// Structure representing a player in the game
struct Player {
    Token* tok;                // Pointer to an array of tokens for the player
    int hitRate;               // Hit rate for the player (used in game mechanics)
    int turns_without_six;     // Count of turns without rolling a six
    bool is_win;               // Indicates if the player has won
    bool inGame;               // Indicates if the player is currently in the game
    int position;              // Current position of the player on the board

    // For team mode.
    int teamNumber;            // 0 for individual mode, 1 or 2 for team mode
    bool allPiecesHome;        // Indicates if all pieces of the player are home
    bool isTeamMode;           // New flag for game mode

    bool hasRolledThisRound;   // New member to track if the player has rolled this round
    int totaldicerolls;        // Total number of dice rolls made by the player

    Player();                   // Default constructor
    Player(Token* tokens);      // Constructor with token array
    Player(Token* tokens, int team, bool teamMode); // Constructor with team info
    bool hasTeamBlock(int x, int y) const; // Check if the player has a team block at given coordinates
    int countNumberofTokensLeft() const; // Count the number of tokens left for the player
    void deallocateMemory();    // Deallocate memory for tokens
};

// External declarations for players
extern Player player1, player2, player3, player4;

// Function declarations for player management
Player* getPlayer(int playerNumber); // Get a player by their number
int getPlayerNumber(Player* player);  // Get the number of a player

#endif
