//
// Created by 30036965 on 24/01/2023.
//

#ifndef DESIGNPATTERNS_CONSOLEGAME_H
#define DESIGNPATTERNS_CONSOLEGAME_H


class ConsoleGame {

private:
    ConsoleGame();
protected:
    int score;
    int lives;
    string type;

public:
    void start();
    ConsoleGame* getInstance();
    int getScore();
    int getLives();
    ~ConsoleGame();
};


#endif //DESIGNPATTERNS_CONSOLEGAME_H