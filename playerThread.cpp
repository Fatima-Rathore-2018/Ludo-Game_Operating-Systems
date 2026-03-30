//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#include "playerThread.h"
#include "victimThread.h"
#include "masterThread.h"
#include "grid.h"
#include <iostream>
#include <unistd.h>
#include <limits>
#include <vector>

using namespace std;

#define BRIGHT_RED     "\033[91m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_WHITE   "\033[97m"

sem_t semaphore; // Semaphore for thread synchronization
pthread_t gtid2, masterThreadId; // Global thread identifiers for threads

int x[4][3] = {0}; // 2D array to hold some game-related data
vector<int> diceRolls; // Vector to store the results of dice rolls

// Function to roll a dice and return a value between 1 and 6
int rolling_dice() {
    return rand() % 6 + 1;
}


// Function to check if a given value is a safe point on the board
bool is_safe_point(int value) {
    return value == 0 || value == 8 || value == 13 || value == 21 || value == 26 ||
           value == 34 || value == 39 || value == 47;
}


// Function to initialize the position of a token based on its symbol
void initialize_token_position(Token& tok) {
    switch (tok.token_symbol) {
        case 'b': tok.x = 2; tok.y = 8; break; // Blue token
        case 'y': tok.x = 10; tok.y = 2; break; // Yellow token
        case 'r': tok.x = 8; tok.y = 16; break; // Red token
        case 'g': tok.x = 16; tok.y = 10; break; // Green token
    }
}


// Function to select a token for movement based on the player's input and dice value
int selectToken(Player* player, int diceValue) {
    bool hasValidMove = false;
    for (int i = 0; i < numberOfTokens; i++) {
        if (player->tok[i].is_open || diceValue == 6) {
            hasValidMove = true;
            break;
        }
    }

    if (!hasValidMove) {
        cout << "No valid moves available for player " << player->tok[0].token_symbol << endl;
        sleep(1.5);
        return -1;
    }

    int tokenIndex;
    cout << "Enter the token number to move for player " << player->tok[0].token_symbol
         << " (1-" << numberOfTokens << "): ";
    cin >> tokenIndex;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    tokenIndex--;

    // Validate the selected token index
    while (tokenIndex < 0 || tokenIndex >= numberOfTokens || 
           (!player->tok[tokenIndex].is_open && diceValue != 6) || 
           player->tok[tokenIndex].win) {
        cout << "Please select a valid and open token (1-" << numberOfTokens << "): ";
        cin >> tokenIndex;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        tokenIndex--;
    }

    return tokenIndex;
}


// Function to check if a token is blocked by a team block
bool isBlockedByTeamBlock(Player* player, Token* token, int steps) {
    int x = token->x;
    int y = token->y;
    int value = token->value;
    char symbol = token->token_symbol;

    for (int i = 0; i < steps; i++) {
        value++;
        if (!token->home) {
            // Movement logic based on token's position
            if (y < 18 && x == 8 && y > 12) {
                y--;
            } else if (y == 12 && x == 8) {
                y = 10;
                x = 6;
            } else if (y == 10 && x > 1 && x < 7) {
                x--;
            } else if (x == 1 && y < 11 && y > 8) {
                y--;
            } else if (y == 8 && x > 0 && x < 6) {
                x++;
            } else if (x == 6 && y == 8) {
                y = 6;
                x = 8;
            } else if (y < 7 && y > 1 && x == 8) {
                y--;
            } else if (y == 1 && x > 7 && x < 10) {
                x++;
            } else if (y > 0 && y < 6 && x == 10) {
                y++;
            } else if (x == 10 && y == 6) {
                y = 8;
                x = 12;
            } else if (x > 11 && x < 17 && y == 8) {
                x++;
            } else if (x == 17 && y < 10 && y > 7) {
                y++;
            } else if (x > 12 && x < 18 && y == 10) {
                x--;
            } else if (x == 12 && y == 10) {
                y = 12;
                x = 10;
            } else if (x == 10 && y > 11 && y < 17) {
                y++;
            } else if (x > 8 && x < 11 && y == 17) {
                x--;
            } else if (symbol == 'r' && x == 9 && y == 17) {
                y--;
            } else if (symbol == 'b' && x == 1 && y == 9) {
                x++;
            } else if (symbol == 'y' && x == 9 && y == 1) {
                y++;
            } else if (symbol == 'g' && x == 17 && y == 9) {
                x--;
            }
            if (value > 50) {
                value = (value % 52);
            }
        } else {
            // Movement logic for tokens that are home
            switch (symbol) {
                case 'b': x++; break; // Blue token moves right
                case 'y': y++; break; // Yellow token moves up
                case 'r': y--; break; // Red token moves down
                case 'g': x--; break; // Green token moves left
            }
        }

        if(!is_safe_point(value))
        {
            // Check if any player has a team block at this position
            for (int j = 1; j <= numberOfPlayers; j++) {
                Player* otherPlayer = getPlayer(j);
                if (otherPlayer != player && !areTeammates(player, otherPlayer) && otherPlayer->hasTeamBlock(x, y)) {
                    return true; // Blocked by a team block
                }
            }
        }
    }
    return false; // Not blocked
}


// Function to move a token based on the player's action
void moveToken(Player* player, int tokenIndex, int diceValue, int playerNum) {
    Token* token = &player->tok[tokenIndex];

    // Check if the token can be moved
    if (token->is_open && token->value + diceValue <= 56) {
        if (!isBlockedByTeamBlock(player, token, diceValue)) {
            path1(diceValue, token, player, playerNum - 1); // Move the token
        } else {
            cout << BRIGHT_RED << "Move blocked by a team block. Skipping this move." << endl;
            sleep(1.5);
            cout.flush();
            return;
        }
    } else if (diceValue == 6 && !token->is_open) {
        token->value = 0; // Set token's value to 0 when opening
        token->is_open = true; // Mark token as open
        initialize_token_position(*token); // Initialize token's position
    }

    token->safe = is_safe_point(token->value); // Check if the token is in a safe position

    // Display the positions of all tokens for the player
    for (int i = 0; i < numberOfTokens; i++) {
        cout << "Position of token " << i + 1 << " for player " << playerNum << ": "
             << player->tok[i].value << endl;
    }
    cout << endl;

    sem_init(&semaphore1, 0, 1); // Initialize semaphore for thread synchronization

    int* threadArg = new int(playerNum); // Allocate memory for thread argument

    pthread_create(&gtid2, NULL, &hitVictimThread, threadArg); // Create thread for hitting victim
    pthread_join(gtid2, NULL); // Wait for the thread to finish

    delete threadArg; // Free allocated memory

    drawFrame(numberOfTokens, player1, player2, player3, player4); // Draw the game frame
}


// Function to check if a player has met the win condition
bool checkWinCondition(Player* player) 
{
    int count = 0;

    // Check each token's position to see if it is in the winning position
    for (int i = 0; i < numberOfTokens; i++) 
    {
        switch (player->tok[i].token_symbol) 
        {
            case 'b': // Blue token's final position
                if (player->tok[i].x == 7 && player->tok[i].y == 9) {
                    count++;
                }
                break;
            case 'y': // Yellow token's final position
                if (player->tok[i].x == 9 && player->tok[i].y == 7) {
                    count++;
                }
                break;
            case 'g': // Green token's final position
                if (player->tok[i].x == 11 && player->tok[i].y == 9) {
                    count++;
                }
                break;
            case 'r': // Red token's final position
                if (player->tok[i].x == 9 && player->tok[i].y == 11) {
                    count++;
                }
                break;
            default:
                break;
        }
    }
    return count == numberOfTokens; // Return true if all tokens are in winning positions
}


// Function to check if a player has any tokens in play
bool hasTokensInPlay(Player* player) 
{
    for (int i = 0; i < numberOfTokens; i++) {
        if (player->tok[i].is_open && !player->tok[i].win) {
            return true; // At least one token is in play
        }
    }
    return false; // No tokens in play
}


// Function to check if a player has any closed tokens
bool hasClosedTokens(Player* player) 
{
    for (int i = 0; i < numberOfTokens; i++) {
        if (!player->tok[i].is_open && !player->tok[i].win) {
            return true; // At least one closed token exists
        }
    }
    return false; // No closed tokens
}


// Function to check if a player has any tokens that have reached home
bool hasTokensHome(Player* player) 
{
    for (int i = 0; i < numberOfTokens; i++) {
        if (player->tok[i].win) {
            return true; // At least one token is home
        }
    }
    return false; // No tokens home
}


// Function to roll the dice and move the player's tokens
bool rollDiceAndMove(Player* player, int playerNum, int& consecutiveSixes) 
{
    // Check if the player has already rolled this round
    if (player->hasRolledThisRound) {
        cout << BRIGHT_RED << "Player " << playerNum << " has already rolled this round. Skipping turn." << endl;
        sleep(1.5);
        cout.flush();
        return false;
    }

    diceRolls.clear(); // Clear previous dice rolls

    // Find winning teammate if exists
    Player* winningTeammate = nullptr;
    if (player->isTeamMode && !player->is_win) {
        for (int i = 1; i <= numberOfPlayers; i++) {
            Player* p = getPlayer(i);
            if (areTeammates(player, p) && p->is_win) {
                winningTeammate = p;
                break;
            }
        }
    }

    // Roll dice (either for self or use winning teammate's roll)
    int diceValue;
    if (winningTeammate) 
    {
        diceValue = rolling_dice(); // Roll for the winning teammate
        winningTeammate->totaldicerolls++;
        cout << "Winning teammate " << winningTeammate->tok[0].token_symbol
             << " rolling for Player " << playerNum << ": " << diceValue << endl;
        sleep(1.5);
    } 

    diceValue = rolling_dice(); // Roll for the current player
    player->totaldicerolls++;
    cout << "Dice value of player " << playerNum << ": " << diceValue << endl;
    cout.flush();
    diceRolls.push_back(diceValue); // Store the rolled value

    player->hasRolledThisRound = true; // Mark that the player has rolled this round

    // Keep rolling if we get 6s
    while (diceValue == 6 && diceRolls.size() < 3) 
    {
        diceValue = rolling_dice(); // Roll again
        player->totaldicerolls++;
        cout << "Additional dice roll: " << diceValue << endl;
        diceRolls.push_back(diceValue); // Store the additional roll
    }

    // Check for three consecutive sixes
    if (diceRolls.size() == 3 && diceRolls[0] == 6 && diceRolls[1] == 6 && diceRolls[2] == 6) {
        cout << BRIGHT_YELLOW << "Three consecutive sixes. Turn ends without moving." << endl;
        sleep(1.5);
        cout.flush();
        return false; // End turn without moving
    }

    // Process moves
    if (!player->is_win) {
        bool tokensInPlay = hasTokensInPlay(player);
        bool tokensHome = hasTokensHome(player);
        bool ClosedTokens = hasClosedTokens(player);

        // Skip turn conditions remain the same
        if (tokensHome && ClosedTokens && !tokensInPlay) {
            if (diceRolls[0] != 6) {
                cout << BRIGHT_RED << "Player " << playerNum << " has one token home and one closed. Skipping turn." << endl;
                sleep(1.5);
                cout.flush();
                return false; // Skip turn
            }
        }

        if ((!tokensInPlay && ClosedTokens)) {
            if (diceRolls[0] != 6) {
                cout << BRIGHT_RED << "Player " << playerNum << " needs to roll a 6 to make a move. Skipping turn." << endl;
                sleep(1.5);
                cout.flush();
                return false; // Skip turn
            }
        }

        // Process each dice roll sequentially
        for (int roll : diceRolls) {
            if (roll == 6 || hasTokensInPlay(player)) {
                int tokenIndex = selectToken(player, roll); // Select a token to move
                if (tokenIndex != -1) {
                    moveToken(player, tokenIndex, roll, playerNum); // Move the selected token
                }
            }
        }
    }

    return diceRolls[0] == 6; // Return true if the first roll was a 6
}


// Function to check if a player's team has won
bool checkTeamWin(Player* player) 
{
    if (!player->isTeamMode || player->teamNumber == 0) {
        return false; // Not in team mode or no team number
    }

    // Find teammate
    Player* teammate = nullptr;
    for (int i = 1; i <= numberOfPlayers; i++) {
        Player* p = getPlayer(i);
        if (areTeammates(player, p) && p != player) {
            teammate = p;
            break;
        }
    }

    if (!teammate) {
        return false; // No teammate found
    }

    // Check if both players have all tokens in winning position
    bool playerWon = true;
    bool teammateWon = true;

    for (int i = 0; i < numberOfTokens; i++) {
        if (!player->tok[i].win) {
            playerWon = false; // Player has not won
        }
        if (!teammate->tok[i].win) {
            teammateWon = false; // Teammate has not won
        }
    }

    return playerWon && teammateWon; // Return true if both have won
}


// Function to check if a player can share dice with a teammate
bool canShareDice(Player* player) 
{
    // Can only share dice in team mode
    if (!player->isTeamMode || player->teamNumber == 0) {
        return false; // Not in team mode or no team number
    }

    // Find teammate
    Player* teammate = nullptr;
    for (int i = 1; i <= numberOfPlayers; i++) {
        Player* p = getPlayer(i);
        if (areTeammates(player, p) && p != player) {
            teammate = p;
            break;
        }
    }

    if (!teammate) {
        return false; // No teammate found
    }

    // Check if teammate has any tokens that can move and if the current player has won already
    bool teammateCanMove = false;
    for (int i = 0; i < numberOfTokens; i++) 
    {
        if (!teammate->tok[i].win && !teammate->tok[i].is_open && player->is_win) {
            teammateCanMove = true; // Teammate can move
            break;
        }
    }

    return teammateCanMove; // Return if teammate can move
}


// Function to handle the player thread
void* playerThread(void* attr) 
{
    int playerNum = *(int*)attr; // Get player number from argument

    //cout << endl << "Player Thread for Player " << playerNum << endl << endl;

    Player* currentPlayer = getPlayer(playerNum); // Get the current player
    if (currentPlayer == nullptr) {
        return NULL; // Exit if player is not found
    }

    sem_wait(&semaphore); // Wait for semaphore

    // Modified condition to allow team members to continue playing
    if (!currentPlayer || !currentPlayer->inGame ||
        (currentPlayer->is_win && !currentPlayer->isTeamMode)) {
        sem_post(&semaphore); // Release semaphore
        cout << "Thread ID of Player " << currentPlayer->tok[0].token_symbol << ": " << pthread_self() << endl;
        pthread_exit(NULL); // Exit thread
    }

    bool continueTurn = true; // Flag to continue the player's turn
    int consecutiveSixes = 0; // Counter for consecutive sixes

    while (continueTurn) 
    {
        bool rolledSix = false; // Flag to check if a six was rolled

        // Check if this player has won but can share dice with teammate
        if (currentPlayer->is_win && currentPlayer->isTeamMode) {
            // Find teammate
            Player* teammate = nullptr;
            for (int i = 1; i <= numberOfPlayers; i++) {
                Player* p = getPlayer(i);
                if (areTeammates(currentPlayer, p) && p != currentPlayer) {
                    teammate = p;
                    break;
                }
            }

            if (teammate && !teammate->is_win) {
                // Roll dice for teammate
                rolledSix = rollDiceAndMove(teammate, getPlayerNumber(teammate), consecutiveSixes);
            } else {
                continueTurn = false; // End turn if no teammate
            }
        } 
        else 
        {
            // Normal dice roll for non-winning players
            rolledSix = rollDiceAndMove(currentPlayer, playerNum, consecutiveSixes);
        }

        if (!rolledSix || consecutiveSixes == 3) {
            continueTurn = false; // End turn if not rolled six or three consecutive sixes
        }

        // Call masterThread after each move
        pthread_create(&masterThreadId, NULL, &masterThread, &playerNum); // Create master thread
        pthread_join(masterThreadId, NULL); // Wait for master thread to finish
    }

    sem_post(&semaphore); // Release semaphore
    cout << "Thread ID of Player " << currentPlayer->tok[0].token_symbol << ": " << pthread_self() << endl;
    return NULL; // Exit thread
}