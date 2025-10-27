#include <stdio.h>
#include <stdlib.h>   

char board[3][3];


void initializeboard()
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            board[i][j]= ' ';
        }
    }
}

void displayboard()
{
    printf("\n   0   1   2\n");
    for(int i=0;i<3;i++)
    {
        printf("  -------------\n");
        printf("%d |", i);
        for(int j=0;j<3;j++)
        {
            printf(" %c |",board[i][j]);
        }
        printf("\n");
    }
    printf("  -------------\n");
}


int isboardfull()
{
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j]== ' ')
                return 0;
        } 
    }
    return 1;
}

void playmove(char player)
{
    int row, col;
    while(1)
    {
        printf("\n%c, enter your move (row and column: 0 1 2): ", player);
        int inputs = scanf("%d %d", &row, &col);


        if(inputs != 2 || row < 0 || row > 2 || col < 0 || col > 2)
        {
            printf("Invalid input. Please enter row and column numbers between 0 and 2.\n");
            continue;
        }
        if(board[row][col] != ' ')
        {
            printf("That position is already taken. Please choose another move.\n");
            continue;
        }
        board[row][col] = player;
        break;
    }
}


int checkwinner()
{

    for(int i=0;i<3;i++)
    {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ')
        {
            return board[i][0];
        }
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ')
        {
            return board[0][i];
        }
    }
    // Check diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ')
    {
        return board[0][0];
    }
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
    {
        return board[0][2];
    }
    return ' ';
}

// Evaluate board score for minimax
int evaluate()
{
    char winner = checkwinner();
    if(winner == 'X')
        return -10;
    else if(winner == 'O')
        return 10;
    else
        return 0;
}

// Minimax algorithm implementation
int minimax(int depth, int isMaximizing)
{
    int score = evaluate();

    if(score == 10)
        return score - depth; 
    if(score == -10)
        return score + depth; 
    if(isboardfull())
        return 0;

    if(isMaximizing)
    {
        int best = -1000;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(board[i][j] == ' ')
                {
                    board[i][j] = 'O';
                    int val = minimax(depth+1, 0);
                    board[i][j] = ' ';
                    if(val > best)
                        best = val;
                }
            }
        }
        return best;
    }
    else
    {
        int best = 1000;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(board[i][j] == ' ')
                {
                    board[i][j] = 'X';
                    int val = minimax(depth+1, 1);
                    board[i][j] = ' ';
                    if(val < best)
                        best = val;
                }
            }
        }
        return best;
    }
}

// AI move using minimax
void ai_move()
{
    int bestVal = -1000;
    int bestRow = -1;
    int bestCol = -1;

    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
        {
            if(board[i][j] == ' ')
            {
                board[i][j] = 'O';
                int moveVal = minimax(0, 0);
                board[i][j] = ' ';
                if(moveVal > bestVal)
                {
                    bestRow = i;
                    bestCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    board[bestRow][bestCol] = 'O';
}

int main()
{
    char winn= ' ';
    char currentplayer;
    char playagain;
    int gamemode;

    printf("Tic Tac Toe Game\n");
    printf("Select Game Mode:\n1. Human vs Human\n2. Human vs AI\nEnter choice: ");
    scanf("%d", &gamemode);

    do
    {
        initializeboard();
        winn = ' ';
        currentplayer = 'X';

        while(winn == ' ' && !isboardfull())
        {
            displayboard();
            if(gamemode == 2 && currentplayer == 'O')
            {
                printf("\nAI is making a move...\n");
                ai_move();
            }
            else
            {
                playmove(currentplayer);
            }
            winn = checkwinner();
            if(winn == ' ')
            {
                currentplayer = (currentplayer == 'X') ? 'O' : 'X';
            }
        }
        displayboard();

        if(winn != ' ')
        {
            printf("Player %c wins!\n", winn);
        }
        else
        {
            printf("It's a draw!\n");
        }

        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &playagain);

        // Clear input buffer
        while(getchar() != '\n');

        system("cls"); 
    } while(playagain == 'y' || playagain == 'Y');

    printf("Thanks for playing!\n");
    return 0;
}
