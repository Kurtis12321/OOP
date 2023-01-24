//
// Created by 30036965 on 24/01/2023.
//

#include "ConsoleGame.h"

ConsoleGame::ConsoleGame() {
    score = 0;
    lives = 3;
    type = "Console Game";
}

void ConsoleGame::start()
{
    cout << "Welcome" << endl;
    int guessNumber;
    while (lives > 0)
    {
        cout << "Guess an integer: ";
        cin >> guessNumber;
        if (guessNumber < 1 || guessNumber > 20)
        {
            cout << "Invalid Input" << endl;
            continue;
        }
        int random = rand() % 20 + 1;
        if (guessNumber == random)
        {
            cout << "You score a point, awesome! " << endl;
            score++;
        }
        else
        {
            cout << "You lost a life :-( " << endl;
            lives--;
        }
    }
    cout << "Thank you playing, your score now is: " << score << endl;
}

ConsoleGame* ConsoleGame::getInstance()
{
    static ConsoleGame* instance = new ConsoleGame();
    return instance;
}

int ConsoleGame::getScore()
{
    return score;
}
int ConsoleGame::getLives()
{
    return lives;
}

ConsoleGame::~ConsoleGame()
{
    cout << "****Thank you*****" << endl;
}

int main()
{
    //implement console game using singleton design patterns
    ConsoleGame* game = ConsoleGame::getInstance();
    game->start();
    cout << "Your score is: " << game->getScore() << endl;
    cout << "Your lives is: " << game->getLives() << endl;
    delete game;
    return 0;
}