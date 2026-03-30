//22i-2692 Musfirah Zunnoon
//22i-2610 Noor Fatima
//22i-2631 Fatima Rathore


#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <algorithm>
#include <random>
#include <limits>
#include <iomanip>
#include "grid.h"
#include "player.h"
#include "victimThread.h"
#include "playerThread.h"
#include "masterThread.h"

using namespace std;


int numberOfTokens;
int numberOfPlayers;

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


void displayWelcomeScreen() 
{
    cout << BOLD << CYAN;
    cout << R"(
    ██╗     ██╗   ██╗██████╗  ██████╗
    ██║     ██║   ██║██╔══██╗██╔═══██╗
    ██║     ██║   ██║██║  ██║██║   ██║
    ██║     ██║   ██║██║  ██║██║   ██║
    ███████╗╚██████╔╝██████╔╝╚██████╔╝
    ╚═════╝ ╚═════╝ ╚═════╝  ╚═════╝
    )" << RESET << endl;




    cout << BOLD << WHITE << "\n\t=== Multiplayer Board Game ===" << RESET << endl;
    cout << "\n" << BRIGHT_CYAN << setw(48) << "Player 1: Blue (b)" << RESET;
    cout << "\t" << BRIGHT_YELLOW << setw(10) << "Player 2: Yellow (y)" << RESET;
    cout << "\n" << BRIGHT_RED << setw(47) << "Player 3: Red (r)" << RESET;
    cout << "\t" << BRIGHT_GREEN << setw(27) << "Player 4: Green (g)" << RESET << "\n\n";




    cout <<  MAGENTA << BOLD << "\tGame Rules:" << RESET << endl;
    cout << "\t• Roll a 6 to release a token from home" << endl;
    cout << "\t• Land on an opponent's token to send it back home" << endl;
    cout << "\t• Reach the center to win the game" << endl;
    cout << "\t• Three consecutive 6's will forfeit your turn" << endl;




    cout << BOLD << CYAN << "\nPress Enter to start the game..." << RESET;
    cin.get();  // Wait for Enter key
}


// For teams.
bool isTeamMode;


void displayGameModeSelection() 
{
    cout << BOLD << CYAN << "\nSelect Game Mode:" << RESET << endl;
    cout << "1. Individual Mode (Every player for themselves)" << endl;
    cout << "2. Team Mode (2 teams of 2 players each)" << endl;
    int choice;
    while (true) {
        cout << "Enter your choice (1 or 2): ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
        if (choice == 1 || choice == 2) {
            isTeamMode = (choice == 2);
            break;
        }
        cout << "Invalid choice. Please enter 1 or 2." << endl;
    }
}




int main() 
{
    srand(time(NULL)); // Seed the random number generator
    displayWelcomeScreen(); // Show the welcome screen

    // Initialize token symbols for players
    char tokenSymbol_p1 = 'b';
    char tokenSymbol_p2 = 'y';
    char tokenSymbol_p3 = 'r';
    char tokenSymbol_p4 = 'g';

    // Number of Tokens Input.
    while (true) {
        cout << "Enter the number of tokens per player (minimum 1, maximum 4): ";
        cin >> numberOfTokens;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits < streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a numeric value between 1 and 4.\n";
            continue;
        }

        if (numberOfTokens >= 1 && numberOfTokens <= 4) {
            break;
        } else {
            cout << "Invalid input. Please enter a number between 1 and 4.\n";
        }
    }

    // Number of Players Input.
    while (true) {
        cout << "Enter the number of players (minimum 2, maximum 4): ";
        cin >> numberOfPlayers;

        if (cin.fail()) {
            cin.clear();
            cin.ignore( numeric_limits < streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a numeric value between 2 and 4.\n";
            continue;
        }

        if (numberOfPlayers >= 2 && numberOfPlayers <= 4) {
            break;
        } else {
            cout << "Invalid input. Please enter a number between 2 and 4.\n";
        }
    }

    // Ask for team mode if there are 4 players.
    if (numberOfPlayers == 4) {
        displayGameModeSelection();
    }

    // 2 PLAYERS - Player 1 & 4.
    if (numberOfPlayers == 2) 
    {
        if (numberOfTokens == 4) 
        {
            Token p1_tokens[4] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1},
                {-1, 5, 2, false, false, false, tokenSymbol_p1},
                {-1, 2, 2, false, false, false, tokenSymbol_p1},
                {-1, 2, 5, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[4] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2},
                {-1, 13, 2, false, false, false, tokenSymbol_p2},
                {-1, 16, 5, false, false, false, tokenSymbol_p2},
                {-1, 16, 2, false, false, false, tokenSymbol_p2}
            };

            player1 = Player(p1_tokens);
            player2 = Player(p2_tokens);
        }
        else if (numberOfTokens == 3) 
        {
            Token p1_tokens[3] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1},
                {-1, 5, 2, false, false, false, tokenSymbol_p1},
                {-1, 2, 2, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[3] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2},
                {-1, 13, 2, false, false, false, tokenSymbol_p2},
                {-1, 16, 5, false, false, false, tokenSymbol_p2}
            };

            player1 = Player(p1_tokens);
            player2 = Player(p2_tokens);
        }
        else if (numberOfTokens == 2) {
            Token p1_tokens[2] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1},
                {-1, 5, 2, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[2] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2},
                {-1, 13, 2, false, false, false, tokenSymbol_p2}
            };

            player1 = Player(p1_tokens);
            player2 = Player(p2_tokens);
        }
      else if (numberOfTokens == 1) {
          Token p1_tokens[1] = {
              {-1, 5, 5, false, false, false, tokenSymbol_p1}
          };

          Token p2_tokens[1] = {
              {-1, 13, 5, false, false, false, tokenSymbol_p2}
          };

          player1 = Player(p1_tokens);
          player2 = Player(p2_tokens);
      }
    }

    // 3 PLAYERS - Player 1, 2 & 3.
    else if (numberOfPlayers == 3) 
    {
        if (numberOfTokens == 4) 
        {
            Token p1_tokens[4] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1},
                {-1, 5, 2, false, false, false, tokenSymbol_p1},
                {-1, 2, 2, false, false, false, tokenSymbol_p1},
                {-1, 2, 5, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[4] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2},
                {-1, 13, 2, false, false, false, tokenSymbol_p2},
                {-1, 16, 5, false, false, false, tokenSymbol_p2},
                {-1, 16, 2, false, false, false, tokenSymbol_p2}
            };
            Token p3_tokens[4] = {
                {-1, 5, 13, false, false, false, tokenSymbol_p3},
                {-1, 5, 16, false, false, false, tokenSymbol_p3},
                {-1, 2, 13, false, false, false, tokenSymbol_p3},
                {-1, 2, 16, false, false, false, tokenSymbol_p3}
            };

            player1 = Player(p1_tokens);
            player2 = Player(p2_tokens);
            player3 = Player(p3_tokens);
        }
        else if (numberOfTokens == 3) 
        {
            Token p1_tokens[3] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1},
                {-1, 5, 2, false, false, false, tokenSymbol_p1},
                {-1, 2, 2, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[3] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2},
                {-1, 13, 2, false, false, false, tokenSymbol_p2},
                {-1, 16, 5, false, false, false, tokenSymbol_p2}
            };
            Token p3_tokens[3] = {
                {-1, 5, 13, false, false, false, tokenSymbol_p3},
                {-1, 5, 16, false, false, false, tokenSymbol_p3},
                {-1, 2, 13, false, false, false, tokenSymbol_p3}
            };

            player1 = Player(p1_tokens);
            player2 = Player(p2_tokens);
            player3 = Player(p3_tokens);
        }
        else if (numberOfTokens == 2) {
            Token p1_tokens[2] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1},
                {-1, 5, 2, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[2] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2},
                {-1, 13, 2, false, false, false, tokenSymbol_p2}
            };
            Token p3_tokens[2] = {
                {-1, 5, 13, false, false, false, tokenSymbol_p3},
                {-1, 5, 16, false, false, false, tokenSymbol_p3}
            };

            player1 = Player(p1_tokens);
            player2 = Player(p2_tokens);
            player3 = Player(p3_tokens);
            
        }
        else if (numberOfTokens == 1) 
        {
            Token p1_tokens[1] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[1] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2}
            };
            Token p3_tokens[1] = {
                {-1, 5, 13, false, false, false, tokenSymbol_p3}
            };
            player1 = Player(p1_tokens);
            player2 = Player(p2_tokens);
            player3 = Player(p3_tokens);
        }
    }

    // 4 PLAYERS - Player 1, 2, 3 & 4.
    else if (numberOfPlayers == 4) 
    {
        if (numberOfTokens == 4) 
        {
            Token p1_tokens[4] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1},
                {-1, 5, 2, false, false, false, tokenSymbol_p1},
                {-1, 2, 2, false, false, false, tokenSymbol_p1},
                {-1, 2, 5, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[4] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2},
                {-1, 13, 2, false, false, false, tokenSymbol_p2},
                {-1, 16, 5, false, false, false, tokenSymbol_p2},
                {-1, 16, 2, false, false, false, tokenSymbol_p2}
            };
            Token p3_tokens[4] = {
                {-1, 5, 13, false, false, false, tokenSymbol_p3},
                {-1, 5, 16, false, false, false, tokenSymbol_p3},
                {-1, 2, 13, false, false, false, tokenSymbol_p3},
                {-1, 2, 16, false, false, false, tokenSymbol_p3}
            };
            Token p4_tokens[4] = {
                {-1, 13, 13, false, false, false, tokenSymbol_p4},
                {-1, 13, 16, false, false, false, tokenSymbol_p4},
                {-1, 16, 13, false, false, false, tokenSymbol_p4},
                {-1, 16, 16, false, false, false, tokenSymbol_p4}
            };


            if(isTeamMode) 
            {
                player1 = Player(p1_tokens, 1, true); // Team 1
                player2 = Player(p2_tokens, 2, true); // Team 2
                player3 = Player(p3_tokens, 2, true); // Team 2
                player4 = Player(p4_tokens, 1, true); // Team 1
            }
            else {
                player1 = Player(p1_tokens);
                player2 = Player(p2_tokens);
                player3 = Player(p3_tokens);
                player4 = Player(p4_tokens);
            }
        }
        else if (numberOfTokens == 3) {
            Token p1_tokens[3] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1},
                {-1, 5, 2, false, false, false, tokenSymbol_p1},
                {-1, 2, 2, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[3] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2},
                {-1, 13, 2, false, false, false, tokenSymbol_p2},
                {-1, 16, 5, false, false, false, tokenSymbol_p2}
            };
            Token p3_tokens[3] = {
                {-1, 5, 13, false, false, false, tokenSymbol_p3},
                {-1, 5, 16, false, false, false, tokenSymbol_p3},
                {-1, 2, 13, false, false, false, tokenSymbol_p3}
            };
            Token p4_tokens[3] = {
                {-1, 13, 13, false, false, false, tokenSymbol_p4},
                {-1, 13, 16, false, false, false, tokenSymbol_p4},
                {-1, 16, 13, false, false, false, tokenSymbol_p4}
            };


            if(isTeamMode) {
                player1 = Player(p1_tokens, 1, true); // Team 1
                player2 = Player(p2_tokens, 2, true); // Team 2
                player3 = Player(p3_tokens, 2, true); // Team 2
                player4 = Player(p4_tokens, 1, true); // Team 1
            }
            else {
                player1 = Player(p1_tokens);
                player2 = Player(p2_tokens);
                player3 = Player(p3_tokens);
                player4 = Player(p4_tokens);
            }
        }
        else if (numberOfTokens == 2) {
            Token p1_tokens[2] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1},
                {-1, 5, 2, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[2] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2},
                {-1, 13, 2, false, false, false, tokenSymbol_p2}
            };
            Token p3_tokens[2] = {
                {-1, 5, 13, false, false, false, tokenSymbol_p3},
                {-1, 5, 16, false, false, false, tokenSymbol_p3}
            };
            Token p4_tokens[2] = {
                {-1, 13, 13, false, false, false, tokenSymbol_p4},
                {-1, 13, 16, false, false, false, tokenSymbol_p4}
            };




            if(isTeamMode) {
                player1 = Player(p1_tokens, 1, true); // Team 1
                player2 = Player(p2_tokens, 2, true); // Team 2
                player3 = Player(p3_tokens, 2, true); // Team 2
                player4 = Player(p4_tokens, 1, true); // Team 1
            }
            else {
                player1 = Player(p1_tokens);
                player2 = Player(p2_tokens);
                player3 = Player(p3_tokens);
                player4 = Player(p4_tokens);
            }
        }
        else if (numberOfTokens == 1) 
        {
            Token p1_tokens[1] = {
                {-1, 5, 5, false, false, false, tokenSymbol_p1}
            };
            Token p2_tokens[1] = {
                {-1, 13, 5, false, false, false, tokenSymbol_p2}
            };
            Token p3_tokens[1] = {
                {-1, 5, 13, false, false, false, tokenSymbol_p3}
            };
            Token p4_tokens[1] = {
                {-1, 13, 13, false, false, false, tokenSymbol_p4}
            };




            if(isTeamMode) {
                player1 = Player(p1_tokens, 1, true); // Team 1
                player2 = Player(p2_tokens, 2, true); // Team 2
                player3 = Player(p3_tokens, 2, true); // Team 2
                player4 = Player(p4_tokens, 1, true); // Team 1
            }
            else {
                player1 = Player(p1_tokens);
                player2 = Player(p2_tokens);
                player3 = Player(p3_tokens);
                player4 = Player(p4_tokens);
            }
        }
    }

    // Draw the initial game frame
    drawFrame(numberOfTokens, player1, player2, player3, player4);

    // Initialize game loop variables
    int arr[4] = {1, 2, 3, 4};
    int activePlayers = numberOfPlayers;
    int playersWon = 0;

    // Main game loop
    while (activePlayers > 1) 
    {
        // Initialize semaphores for thread synchronization
        sem_init(&semaphore, 0, 1);
        sem_init(&semaphore2, 0, 1);  // Initialize master thread semaphore.
        vector<int> playerOrder(numberOfPlayers);
        for (int i = 0; i < numberOfPlayers; i++) 
        {
            playerOrder[i] = i + 1;
        }

        // Shuffle player order for turns
        random_shuffle(playerOrder.begin(), playerOrder.end());
        string button;
        cout << "Press Enter to Continue: ";
        getline(cin, button);

        // Reset hasRolledThisRound flag for each player
        for (int i = 1; i <= numberOfPlayers; i++) {
            Player* player = getPlayer(i);
            player->hasRolledThisRound = false;
        }

        // Iterate through players in random order
        for (int playerNum : playerOrder) 
        {
            Player* currentPlayer = getPlayer(playerNum);
            if (currentPlayer->inGame && !currentPlayer->is_win) {
                pthread_t threadId;
                int* playerNumPtr = new int(playerNum);
                pthread_create(&threadId, NULL, &playerThread, playerNumPtr);
                
                void* result;
                pthread_join(threadId, &result);
                delete playerNumPtr;

                if (result != NULL) {
                    // Player has won
                    playersWon++;
                    activePlayers--;
                    currentPlayer->position = playersWon;
                    cout << BRIGHT_GREEN << "Player " << currentPlayer->tok[0].token_symbol
                        << " has won and secured position " << currentPlayer->position
                        << " in the game!" << endl;
                }
                // Update game state after each player's turn
                drawFrame(numberOfTokens, player1, player2, player3, player4);
            }
            cout.flush();
        }

        // Recalculate active players
        activePlayers = 0;
        for (int i = 1; i <= numberOfPlayers; i++) {
            if (getPlayer(i)->inGame && !getPlayer(i)->is_win) {
                activePlayers++;
            }
        }

        // Handle last player standing
        if (activePlayers == 1) 
        {
            for (int i = 1; i <= numberOfPlayers; i++) {
                Player* player = getPlayer(i);
                if (player->inGame && !player->is_win) {
                    cout << "\nPlayer " << player->tok[0].token_symbol
                    << " is the last player remaining and finishes in "
                    << numberOfPlayers << "th place.\n" << endl;
                    player->is_win = true;
                    player->inGame = false;
                    player->position = numberOfPlayers;
                    activePlayers--;
                    break;
                }
            }
        }
    }

    // Game over message and final standings
    cout << BRIGHT_MAGENTA << "\nGame Over!\n" << endl;
    cout << BRIGHT_MAGENTA << "Final Standings:" << endl;

    if (isTeamMode) {
        // Track team statistics
        struct TeamStats {
            int position;
            double hitRate;
            int tokensLeft;
            bool hasWon;
            TeamStats() : position(0), hitRate(0), tokensLeft(0), hasWon(false) {}
        };
        TeamStats team1, team2;

        // Calculate team statistics
        for (int i = 1; i <= numberOfPlayers; i++) 
        {
            Player* player = getPlayer(i);
            if (player->teamNumber == 1) 
            {
                team1.hitRate += (player->hitRate != 0) ? 
                    (player->hitRate / static_cast<double>(player->totaldicerolls)) * 100 : 0;
                team1.tokensLeft += player->countNumberofTokensLeft();
                team1.position = player->position;
                team1.hasWon |= player->is_win;
            } 
            else if (player->teamNumber == 2) 
            {
                team2.hitRate += (player->hitRate != 0) ? 
                    (player->hitRate / static_cast<double>(player->totaldicerolls)) * 100 : 0;
                team2.tokensLeft += player->countNumberofTokensLeft();
                team2.position = player->position;
                team2.hasWon |= player->is_win;
            }
        }

        // Average out hit rates
        team1.hitRate /= 2;
        team2.hitRate /= 2;

        // Display team standings
        cout << CYAN << "Team 1 (Players b & g):" << endl
             << "Position: " << (team1.hasWon ? "Winners!" : "Losers")
             << " | Average Hit Rate: " << fixed << setprecision(2) << team1.hitRate << "%"
             << " | Total Tokens Left: " << team1.tokensLeft << endl;

        cout << CYAN << "Team 2 (Players y & r):" << endl
             << "Position: " << (team2.hasWon ? "Winners!" : "Losers")
             << " | Average Hit Rate: " << team2.hitRate << "%"
             << " | Total Tokens Left: " << team2.tokensLeft << endl;
    } 
    else 
    {
        // Original individual standings code
        for (int i = 1; i <= numberOfPlayers; i++) 
        {
            Player* player = getPlayer(i);
            double hitRatePercentage = (player->hitRate != 0) ? 
                (player->hitRate / static_cast<double>(player->totaldicerolls)) * 100 : 0;

        cout << CYAN << "Player " << player->tok[0].token_symbol
             << " finished in position "  << player->position
             << " | Hit rate: " << hitRatePercentage << "%"
             << " | Number of tokens left: "  << player->countNumberofTokensLeft() << endl;
        }
    }

    // Cleanup memory for players
    player1.deallocateMemory();
    player2.deallocateMemory();
    player3.deallocateMemory();
    player4.deallocateMemory();

    return 0; 
}