#ifndef GAME_H
#define GAME_H

#include <iostream>
#include <vector>

#include "display.h"
#include "Load.h"
#include "astarsolver.h"

class Game {

    private:
        Display display;

    public:
        Game(Map&& m);

        void show(QPainter* p, int width, int height) const;
        void reset(Map&& m);

        Map map;
        AStarSolver aStarSolver;

};

#endif // GAME_H
