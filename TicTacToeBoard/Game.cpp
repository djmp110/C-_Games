#include "Board.h"
#include "statistics.h"
#include "utils.h"
#include <iostream>
#include <string>
using namespace std;
Statistics stats;

string enter_player_one()
{
    string player;
    cout << "Enter the player 1 Name\n";
    cin >> player;
    return player;
}

string enter_player_two()
{
    string player;
    cout << "Enter the pLayer 2 Name\n";
    cin >> player;
    return player;
}

string choose_first_player(string x, string y)
{
    int user_choice = 0;

    // keep asking until the user typeS 1 or 2
    while (user_choice != 1 && user_choice != 2)
    {
        cout << "Choose whose to play first\n";
        cout << "1. " << x << endl;
        cout << "2. " << y << endl;

        cin >> user_choice;

        // if the user typed a letter or something that is not a number
        if (cin.fail())
        {
            cin.clear();                 
            cin.ignore(1000, '\n');     
            cout << "That is not a number! Try again.\n";
            user_choice = 0;       
        }
        // if the number is not 1 or 2
        else if (user_choice != 1 && user_choice != 2)
        {
            cout << "Invalid choice! Enter 1 or 2\n";
        }
    }

    if (user_choice == 1)
    {
        return x;
    }
    else
    {
        return y;
    }
}

int Board::game()
{
    clearScreen();
    Board board;
    string player_one = enter_player_one();
    string player_two = enter_player_two();
    string first_player = choose_first_player(player_one, player_two);
    string second_player = first_player == player_one ? player_two : player_one;
    char player_1_token = 'X';
    bool again = true;

    while (again)
    {
        clearScreen();
        board.reset();
        player_1_token = 'X';
        while (board.winner() == ' ' && !board.isDraw())
        {
            board.display();
            std::cout << "Player " << first_player << ": choose 1-9 (u = undo, q = quit): ";
            std::string input;
            std::cin >> input;
            clearScreen();
            if (input == "q" || input == "Q")
                return 0;
            if (input == "u" || input == "U")
            {
                if (board.undoMove())
                    player_1_token = player_1_token == 'X' ? 'O' : 'X';
                else
                    std::cout << "No move to undo.\n";
                continue;
            }
            if (input.size() != 1 || (input[0] < '1' || input[0] > '9') ||
                !board.makeMove(input[0] - '0', player_1_token))
            {
                std::cout << "Invalid move. Choose an empty square 1-9.\n";
                continue;
            }
            first_player = first_player == player_one ? player_two : player_one;
            player_1_token = player_1_token == 'X' ? 'O' : 'X';
        }

        if (board.isDraw())
        {
            std::cout << "It's a draw!\n";
            stats.add_statistics(player_one, player_two, "None");
        }
        else
        {
            char winner_char = board.winner();
            string winner;
            if (winner_char == 'X')
            {
                winner = first_player;
            }
            else
            {
                winner = second_player;
            }
            std::cout << "Player " << winner << " wins!\n";
            stats.add_statistics(player_one, player_two, winner);
        }
        std::cout << "Want to Play again?\n(Choose Y/y to keep playing or Enter character To return to Main Menu): ";
        std::string answer;
        std::cin >> answer;
        if (answer == "y" || answer == "Y")
        {
            choose_first_player(player_one, player_two);
            again = true;
        }
        else
        {
            return 0;
        }
    }
    return 1;
}
