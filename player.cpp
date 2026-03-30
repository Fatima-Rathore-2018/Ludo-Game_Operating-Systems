//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#include "player.h"
#include "grid.h"

Player player1 = nullptr;
Player player2 = nullptr;
Player player3 = nullptr;
Player player4 = nullptr;

Token::Token() : value(-1), x(0), y(0), is_open(false), home(true), safe(false), win(false), token_symbol('-') {}

// Parameterized constructor for Token
Token::Token(int v, int x1, int y1, bool o, bool s, bool w, char sy) 
    : value(v), x(x1), y(y1), is_open(o), safe(s), win(w), token_symbol(sy) {}


Player::Player(Token* tokens) : hitRate(0), is_win(false), inGame(true), 
                               turns_without_six(0), position(0) {
    tok = new Token[numberOfTokens];
    for (int i = 0; i < numberOfTokens; i++) {
        tok[i] = tokens[i]; // Initialize tokens
    }
}

// Default constructor for Player, updated for team mode
Player::Player() 
    : tok(nullptr), hitRate(1), is_win(false), inGame(true), 
      turns_without_six(0), position(0), teamNumber(0), 
      allPiecesHome(false), isTeamMode(false) {}

// Parameterized constructor for Player with team information
Player::Player(Token* tokens, int team, bool teamMode) 
    : hitRate(0), is_win(false), inGame(true), 
      turns_without_six(0), position(0), 
      teamNumber(team), allPiecesHome(false), isTeamMode(teamMode) {
    tok = new Token[numberOfTokens]; // Allocate memory for tokens
    for (int i = 0; i < numberOfTokens; i++) {
        tok[i] = tokens[i]; // Initialize tokens
    }
}


// Function to deallocate memory for tokens
void Player::deallocateMemory() {
    if (tok != nullptr) {
        delete[] tok; // Free allocated memory for tokens
    }
}


// Function to get a player by their number
Player* getPlayer(int playerNumber) {
    switch (playerNumber) {
        case 1: return &player1;
        case 2: return &player2;
        case 3: return &player3;
        case 4: return &player4;
        default: return nullptr;
    }
}


// Function to facilitate team mode.
int getPlayerNumber(Player* player) {
    if (player == &player1) {
        return 1;
    } else if (player == &player2) {
        return 2;
    } else if (player == &player3) {
        return 3;
    } else if (player == &player4) {
        return 4;
    } else {
        return -1; 
    }
}


// Function to check if a player has a team block at given coordinates
bool Player::hasTeamBlock(int x, int y) const 
{
    int blockCount = 0; // Counter for blocks
    for (int i = 0; i < numberOfTokens; i++) {
        if (tok[i].x == x && tok[i].y == y && tok[i].is_open) {
            blockCount++; // Increment block count if token is open at the position
        }
    }
    return blockCount >= 2; // Return true if there are 2 or more blocks
}


// Function to count the number of tokens left for the player
int Player::countNumberofTokensLeft() const 
{
    int count = 0; // Counter for tokens left
    for (int i = 0; i < numberOfTokens; i++) {
        // Increment count if the token is not in the win state
        if (!tok[i].win) {
            count++;
        }
    }
    return count; // Return the count of tokens left
}