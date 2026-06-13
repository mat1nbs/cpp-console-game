#include <iostream>
#include <stdlib.h>
#include <conio.h>
#include <ctype.h>
#include <windows.h>
#include <ctime>
#include <fstream>
#include <cstring>
using namespace std;

// ==========  2048  ==========
int score2048 = 0;

bool mup(int board[4][4]);
bool mdown(int board[4][4]);
bool mleft(int board[4][4]);
bool mright(int board[4][4]);
void addRandomTile(int board[4][4]);
void printBoard2048(int board[4][4]);
bool canMove2048(int board[4][4]);
void savegame2048(int board[4][4]);
bool loadgame2048(int board[4][4]);

// ========== Tic Tac Toe ==========
#define SIZE 3

char boardTTT[SIZE][SIZE];
int movesX[3][2], movesO[3][2];
int countX = 0, countO = 0;
int scoreX = 0, scoreO = 0;

int scoredRowX[SIZE] = {0}, scoredColX[SIZE] = {0}, scoredDiagX[2] = {0, 0};
int scoredRowO[SIZE] = {0}, scoredColO[SIZE] = {0}, scoredDiagO[2] = {0, 0};

void initBoardTTT();
void getCellDisplay(int i, int j, char *cell, char symbolForMarker, int moves[3][2], int count);
void printBoardWithMarker(char symbol, int moves[3][2], int count);
void printBoardSimpleTTT();
void removeOldest(int moves[3][2], int *count);
void playerMoveTTT(char symbol, int moves[3][2], int *count);
void updateScoreTTT(char symbol);
void playTicTacToe();

// ========== menu func ==========
void displayMainMenu();
void displayGameTitle(const char *gameName);
void centerText(const string &text, int width = 80);

// ==========  main  =========
int main()
{
    srand(time(0));

    while (true)
    {
        system("cls");
        displayMainMenu();

        char choice = getch();

        switch (choice)
        {
        case '1':
            playTicTacToe();
            break;
        case '2':
        {
            int board[4][4] = {0};
            system("cls");
            displayGameTitle("2048");

            cout << "\n\t\tLoad previous game? (y/n): ";
            char c;
            cin >> c;
            if (c == 'y' || c == 'Y')
            {
                if (!loadgame2048(board))
                {
                    cout << "\n\t\tNo saved game found. Starting new game...";
                    Sleep(1500);
                    addRandomTile(board);
                    addRandomTile(board);
                }
            }
            else
            {
                addRandomTile(board);
                addRandomTile(board);
            }

            system("cls");
            bool running = true;
            printBoard2048(board);

            while (running)
            {
                bool moved = false;
                char key = getch();
                key = tolower(key);

                if (key == 'p')
                {
                    savegame2048(board);
                    system("cls");
                    printBoard2048(board);
                    cout << "\n\t\tGame saved successfully! Press any key to continue...";
                    getch();
                    system("cls");
                    printBoard2048(board);
                    continue;
                }

                if (key == 27)
                { // ESC key
                    system("cls");
                    cout << "\n\t\tGame paused. Press any key to return to main menu...";
                    getch();
                    break;
                }

                system("cls");
                switch (key)
                {
                case 'w':
                case 72: // Up arrow
                    moved = mup(board);
                    break;
                case 's':
                case 80: // Down arrow
                    moved = mdown(board);
                    break;
                case 'a':
                case 75: // Left arrow
                    moved = mleft(board);
                    break;
                case 'd':
                case 77: // Right arrow
                    moved = mright(board);
                    break;
                case 'm': // Return to menu
                    running = false;
                    continue;
                }

                if (moved)
                {
                    addRandomTile(board);
                }

                printBoard2048(board);

                if (!canMove2048(board))
                {
                    cout << "\n\n\t\t\tGAME OVER!!\n";
                    cout << "\t\tFinal Score: " << score2048 << "\n\n";
                    cout << "\t\tPress any key to return to main menu...";
                    getch();
                    running = false;
                }
            }
        }
        break;
        case '3':
            system("cls");
            centerText("======================================", 80);
            centerText("        Thanks for playing!           ", 80);
            centerText("         Goodbye!                     ", 80);
            centerText("======================================", 80);
            Sleep(2000);
            return 0;
        default:
            cout << "\n\t\tInvalid choice! Press any key to try again...";
            getch();
        }
    }

    return 0;
}

// ========== Menu ==========
void centerText(const string &text, int width)
{
    int pad = (width - text.length()) / 2;
    if (pad > 0)
        cout << string(pad, ' ');
    cout << text << endl;
}

void displayMainMenu()
{
    centerText("======================================", 80);
    centerText("             GAME CENTER              ", 80);
    centerText("======================================", 80);
    cout << "\n\n";
    centerText("1. Play Tic-Tac-Toe (3-Piece Rotation)", 80);
    centerText("2. Play 2048", 80);
    centerText("3. Exit", 80);
    cout << "\n\n";
    centerText("Use number keys or arrows to select", 80);
    centerText("Press ESC anytime to pause/exit game", 80);
    cout << "\n\n\t\tYour choice: ";
}

void displayGameTitle(const char *gameName)
{
    system("cls");
    centerText("======================================", 80);
    centerText(string("   ") + gameName + "   ", 80);
    centerText("======================================", 80);
    cout << "\n\n";
}

// ==========Tic Tac Toe ==========
void initBoardTTT()
{
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            boardTTT[i][j] = ' ';
}

void getCellDisplay(int i, int j, char *cell, char symbolForMarker, int moves[3][2], int count)
{
    if (count == 3 && i == moves[0][0] && j == moves[0][1] && boardTTT[i][j] == symbolForMarker)
    {
        snprintf(cell, 3, "%c*", boardTTT[i][j]);
    }
    else
    {
        snprintf(cell, 3, " %c", boardTTT[i][j]);
    }
}

void printBoardWithMarker(char symbol, int moves[3][2], int count)
{
    char cell[SIZE][SIZE][3];

    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            getCellDisplay(i, j, cell[i][j], symbol, moves, count);

    cout << "\n      1   2   3\n";
    for (int i = 0; i < SIZE; i++)
    {
        cout << " " << i + 1 << " ";
        for (int j = 0; j < SIZE; j++)
        {
            cout << cell[i][j];
            if (j < SIZE - 1)
                cout << "  |";
        }
        cout << "\n";
        if (i < SIZE - 1)
            cout << "    ---+----+---\n";
    }
    cout << "\n";
}

void printBoardSimpleTTT()
{
    cout << "\n      1   2   3\n";
    for (int i = 0; i < SIZE; i++)
    {
        cout << " " << i + 1 << " ";
        for (int j = 0; j < SIZE; j++)
        {
            cout << " " << boardTTT[i][j];
            if (j < SIZE - 1)
                cout << "  |";
        }
        cout << "\n";
        if (i < SIZE - 1)
            cout << "    ---+----+---\n";
    }
    cout << "\n";
}

void removeOldest(int moves[3][2], int *count)
{
    int r = moves[0][0];
    int c = moves[0][1];

    system("cls");
    printBoardSimpleTTT();
    cout << ">>> Removing oldest " << boardTTT[r][c] << " at position (" << r + 1 << "," << c + 1 << ") <<<\n";
    Sleep(1000);

    boardTTT[r][c] = ' ';
    for (int i = 0; i < 2; i++)
    {
        moves[i][0] = moves[i + 1][0];
        moves[i][1] = moves[i + 1][1];
    }
    (*count)--;
}

void playerMoveTTT(char symbol, int moves[3][2], int *count)
{
    int row, col, input;

    do
    {
        cout << "Player " << symbol << " - enter row and column (e.g., 12 for row1 col2): ";
        cin >> input;
        row = input / 10;
        col = input % 10;
        row--;
        col--;

        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
        {
            cout << "Invalid position! Try again.\n";
            while (cin.get() != '\n')
                ;
        }
        else if (boardTTT[row][col] != ' ')
        {
            cout << "This cell is already taken! Try again.\n";
            while (cin.get() != '\n')
                ;
        }
        else
        {
            break;
        }
    } while (true);

    if (*count == 3)
        removeOldest(moves, count);

    moves[*count][0] = row;
    moves[*count][1] = col;
    (*count)++;

    boardTTT[row][col] = symbol;
}

void updateScoreTTT(char symbol)
{
    int i, j, count;
    if (symbol == 'X')
    {
        for (i = 0; i < SIZE; i++)
        {
            count = 0;
            for (j = 0; j < SIZE; j++)
                if (boardTTT[i][j] == 'X')
                    count++;
            if (count == SIZE && !scoredRowX[i])
            {
                scoreX++;
                scoredRowX[i] = 1;
            }
        }
        for (j = 0; j < SIZE; j++)
        {
            count = 0;
            for (i = 0; i < SIZE; i++)
                if (boardTTT[i][j] == 'X')
                    count++;
            if (count == SIZE && !scoredColX[j])
            {
                scoreX++;
                scoredColX[j] = 1;
            }
        }
        count = 0;
        for (i = 0; i < SIZE; i++)
            if (boardTTT[i][i] == 'X')
                count++;
        if (count == SIZE && !scoredDiagX[0])
        {
            scoreX++;
            scoredDiagX[0] = 1;
        }
        count = 0;
        for (i = 0; i < SIZE; i++)
            if (boardTTT[i][SIZE - 1 - i] == 'X')
                count++;
        if (count == SIZE && !scoredDiagX[1])
        {
            scoreX++;
            scoredDiagX[1] = 1;
        }
    }
    else
    { // O
        for (i = 0; i < SIZE; i++)
        {
            count = 0;
            for (j = 0; j < SIZE; j++)
                if (boardTTT[i][j] == 'O')
                    count++;
            if (count == SIZE && !scoredRowO[i])
            {
                scoreO++;
                scoredRowO[i] = 1;
            }
        }
        for (j = 0; j < SIZE; j++)
        {
            count = 0;
            for (i = 0; i < SIZE; i++)
                if (boardTTT[i][j] == 'O')
                    count++;
            if (count == SIZE && !scoredColO[j])
            {
                scoreO++;
                scoredColO[j] = 1;
            }
        }
        count = 0;
        for (i = 0; i < SIZE; i++)
            if (boardTTT[i][i] == 'O')
                count++;
        if (count == SIZE && !scoredDiagO[0])
        {
            scoreO++;
            scoredDiagO[0] = 1;
        }
        count = 0;
        for (i = 0; i < SIZE; i++)
            if (boardTTT[i][SIZE - 1 - i] == 'O')
                count++;
        if (count == SIZE && !scoredDiagO[1])
        {
            scoreO++;
            scoredDiagO[1] = 1;
        }
    }
}

void playTicTacToe()
{
    int maxScore;
    char firstPlayer;

    system("cls");
    displayGameTitle("Tic-Tac-Toe (3-Piece Rotation)");

    cout << "\tEnter the score needed to win the game: ";
    cin >> maxScore;

    do
    {
        cout << "\tWho starts first? (X/O): ";
        cin >> firstPlayer;
        firstPlayer = toupper(firstPlayer);
        if (firstPlayer != 'X' && firstPlayer != 'O')
            cout << "\tInvalid choice! Enter X or O.\n";
    } while (firstPlayer != 'X' && firstPlayer != 'O');

    // Reset game state
    initBoardTTT();
    countX = countO = scoreX = scoreO = 0;
    memset(scoredRowX, 0, sizeof(scoredRowX));
    memset(scoredColX, 0, sizeof(scoredColX));
    memset(scoredDiagX, 0, sizeof(scoredDiagX));
    memset(scoredRowO, 0, sizeof(scoredRowO));
    memset(scoredColO, 0, sizeof(scoredColO));
    memset(scoredDiagO, 0, sizeof(scoredDiagO));

    system("cls");
    printBoardSimpleTTT();

    while (scoreX < maxScore && scoreO < maxScore)
    {
        if (firstPlayer == 'X')
        {
            // ===== X =====
            system("cls");
            if (countX == 3)
            {
                cout << "Next move will remove the marked piece (*):\n\n";
                printBoardWithMarker('X', movesX, countX);
            }
            else
            {
                printBoardSimpleTTT();
            }
            playerMoveTTT('X', movesX, &countX);
            updateScoreTTT('X');

            system("cls");
            printBoardSimpleTTT();
            cout << "Score: Player X = " << scoreX << " | Player O = " << scoreO << "\n\n";
            if (scoreX >= maxScore)
                break;

            // ===== O =====
            system("cls");
            if (countO == 3)
            {
                cout << "Next move will remove the marked piece (*):\n\n";
                printBoardWithMarker('O', movesO, countO);
            }
            else
            {
                printBoardSimpleTTT();
            }
            playerMoveTTT('O', movesO, &countO);
            updateScoreTTT('O');

            system("cls");
            printBoardSimpleTTT();
            cout << "Score: Player X = " << scoreX << " | Player O = " << scoreO << "\n\n";
        }
        else
        {
            // ==== O =====
            system("cls");
            if (countO == 3)
            {
                cout << "Next move will remove the marked piece (*):\n\n";
                printBoardWithMarker('O', movesO, countO);
            }
            else
            {
                printBoardSimpleTTT();
            }
            playerMoveTTT('O', movesO, &countO);
            updateScoreTTT('O');

            system("cls");
            printBoardSimpleTTT();
            cout << "Score: Player X = " << scoreX << " | Player O = " << scoreO << "\n\n";
            if (scoreO >= maxScore)
                break;

            // ===== X =====
            system("cls");
            if (countX == 3)
            {
                cout << "Next move will remove the marked piece (*):\n\n";
                printBoardWithMarker('X', movesX, countX);
            }
            else
            {
                printBoardSimpleTTT();
            }
            playerMoveTTT('X', movesX, &countX);
            updateScoreTTT('X');

            system("cls");
            printBoardSimpleTTT();
            cout << "Score: Player X = " << scoreX << " | Player O = " << scoreO << "\n\n";
        }
    }

    system("cls");
    printBoardSimpleTTT();
    cout << "Final Score: Player X = " << scoreX << " | Player O = " << scoreO << "\n\n";

    if (scoreX >= maxScore)
        cout << " Player X wins the game! \n";
    else
        cout << " Player O wins the game! \n";

    cout << "\nPress any key to return to main menu...";
    getch();
}

// ==========  2048  ==========
bool mup(int board[4][4])
{
    bool moved = false;
    for (int j = 0; j < 4; j++)
    {
        for (int i = 1; i < 4; i++)
        {
            if (board[i][j] != 0)
            {
                int k = i;
                while (k > 0 && board[k - 1][j] == 0)
                {
                    board[k - 1][j] = board[k][j];
                    board[k][j] = 0;
                    k--;
                    moved = true;
                }
                if (k > 0 && board[k - 1][j] == board[k][j])
                {
                    board[k - 1][j] *= 2;
                    score2048 += board[k - 1][j];
                    board[k][j] = 0;
                    moved = true;
                }
            }
        }
    }
    return moved;
}

bool mdown(int board[4][4])
{
    bool moved = false;
    for (int j = 0; j < 4; j++)
    {
        for (int i = 2; i >= 0; i--)
        {
            if (board[i][j] != 0)
            {
                int k = i;
                while (k < 3 && board[k + 1][j] == 0)
                {
                    board[k + 1][j] = board[k][j];
                    board[k][j] = 0;
                    k++;
                    moved = true;
                }
                if (k < 3 && board[k + 1][j] == board[k][j])
                {
                    board[k + 1][j] *= 2;
                    score2048 += board[k + 1][j];
                    board[k][j] = 0;
                    moved = true;
                }
            }
        }
    }
    return moved;
}

bool mleft(int board[4][4])
{
    bool moved = false;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 1; j < 4; j++)
        {
            if (board[i][j] != 0)
            {
                int k = j;
                while (k > 0 && board[i][k - 1] == 0)
                {
                    board[i][k - 1] = board[i][k];
                    board[i][k] = 0;
                    k--;
                    moved = true;
                }
                if (k > 0 && board[i][k - 1] == board[i][k])
                {
                    board[i][k - 1] *= 2;
                    score2048 += board[i][k - 1];
                    board[i][k] = 0;
                    moved = true;
                }
            }
        }
    }
    return moved;
}

bool mright(int board[4][4])
{
    bool moved = false;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 2; j >= 0; j--)
        {
            if (board[i][j] != 0)
            {
                int k = j;
                while (k < 3 && board[i][k + 1] == 0)
                {
                    board[i][k + 1] = board[i][k];
                    board[i][k] = 0;
                    k++;
                    moved = true;
                }
                if (k < 3 && board[i][k + 1] == board[i][k])
                {
                    board[i][k + 1] *= 2;
                    score2048 += board[i][k + 1];
                    board[i][k] = 0;
                    moved = true;
                }
            }
        }
    }
    return moved;
}

void addRandomTile(int board[4][4])
{
    int empty[16][2];
    int emptyC = 0;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == 0)
            {
                empty[emptyC][0] = i;
                empty[emptyC][1] = j;
                emptyC++;
            }
        }
    }
    if (emptyC > 0)
    {
        int r = rand() % emptyC;
        int i = empty[r][0];
        int j = empty[r][1];
        board[i][j] = (rand() % 10 < 9) ? 2 : 4;
    }
}

void printBoard2048(int board[4][4])
{
    cout << "\n\n\t\tScore: " << score2048 << "\n\n";
    for (int i = 0; i < 4; i++)
    {
        cout << "\t\t\t-----------------\n\t\t\t";
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == 0)
                cout << "|   ";
            else
                cout << "| " << board[i][j] << " ";
        }
        cout << "|" << endl;
    }
    cout << "\t\t\t-----------------\n\n";
    cout << "\t\tControls: W/A/S/D or Arrows | P: Save | ESC: Pause | M: Menu\n";
}

bool canMove2048(int board[4][4])
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == 0)
                return true;
            if (i < 3 && board[i][j] == board[i + 1][j])
                return true;
            if (j < 3 && board[i][j] == board[i][j + 1])
                return true;
        }
    }
    return false;
}

void savegame2048(int board[4][4])
{
    ofstream fout("saved2048.txt");
    if (!fout.is_open())
        return;
    fout << score2048 << endl;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            fout << board[i][j] << "\t";
        }
        fout << endl;
    }
    fout.close();
}

bool loadgame2048(int board[4][4])
{
    ifstream fin("saved2048.txt");
    if (!fin.is_open())
        return false;

    fin >> score2048;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            fin >> board[i][j];
        }
    }
    fin.close();
    return true;
}
