 #include <iostream>
using namespace std;


class Game
{
public:
    // Constructor
    Game()
    {
        cout << "\n===== GAME STARTED =====\n";
    }

    // Virtual Function (Polymorphism)
    virtual void playGame() = 0;

    // Destructor
    virtual ~Game()
    {
        cout << "\n===== GAME CLOSED =====\n";
    }
};


class TicTacToe : public Game
{
private:
    char board[3][3];
    char currentPlayer;

public:

    // Constructor
    TicTacToe()
    {
        currentPlayer = 'X';

        char start = '1';

        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                board[i][j] = start++;
            }
        }

        cout << "Tic Tac Toe Initialized!\n";
    }

    // Display Board
    void displayBoard()
    {
        cout << "\n";

        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                cout << " " << board[i][j];

                if(j < 2)
                    cout << " |";
            }

            cout << "\n";

            if(i < 2)
                cout << "---|---|---\n";
        }

        cout << "\n";
    }

    // Check Winner
    bool checkWinner()
    {
        // Rows and Columns
        for(int i = 0; i < 3; i++)
        {
            if(board[i][0] == board[i][1] &&
               board[i][1] == board[i][2])
                return true;

            if(board[0][i] == board[1][i] &&
               board[1][i] == board[2][i])
                return true;
        }

        // Diagonals
        if(board[0][0] == board[1][1] &&
           board[1][1] == board[2][2])
            return true;

        if(board[0][2] == board[1][1] &&
           board[1][1] == board[2][0])
            return true;

        return false;
    }

    // Check Draw
    bool checkDraw()
    {
        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 3; j++)
            {
                if(board[i][j] != 'X' && board[i][j] != 'O')
                    return false;
            }
        }

        return true;
    }

    // Player Move
    void makeMove()
    {
        int choice;

        cout << "Player " << currentPlayer
             << ", Enter Position (1-9): ";
        cin >> choice;

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if(board[row][col] != 'X' && board[row][col] != 'O')
        {
            board[row][col] = currentPlayer;

            // Switch Player
            if(currentPlayer == 'X')
                currentPlayer = 'O';
            else
                currentPlayer = 'X';
        }
        else
        {
            cout << "Position Already Taken!\n";
            makeMove();
        }
    }

    // Polymorphism Function
    void playGame() override
    {
        while(true)
        {
            displayBoard();

            makeMove();

            if(checkWinner())
            {
                displayBoard();

                if(currentPlayer == 'X')
                    cout << "Player O Wins!\n";
                else
                    cout << "Player X Wins!\n";

                break;
            }

            if(checkDraw())
            {
                displayBoard();
                cout << "Game Draw!\n";
                break;
            }
        }
    }

    // Destructor
    ~TicTacToe()
    {
        cout << "Tic Tac Toe Destructor Called!\n";
    }
};


int main()
{
    // Polymorphism
    Game *game = new TicTacToe();

    game->playGame();

    delete game;

    return 0;
}
