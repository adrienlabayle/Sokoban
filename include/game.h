#ifndef GAME_H
#define GAME_H
/*
#include <iostream>
#include <vector>
#include <thread>
#include <mutex>
#include <optional>
#include <atomic>
#include <chrono>


#include "display.h"
#include "Load.h"
#include "astarsolver.h"

class Game {

    private:
        Map map;
        AStarSolver aStarSolver;
        Display display;

        // thread management
        std::thread solverThread;
        std::mutex resultMutex;
        std::optional<std::vector<Direction>> solverResult;
        std::atomic<bool> stopSolverFlag{false};

        void stopSolver();

    public:
        Game(Map&& m);
        ~Game(); // we have to join the thread at the end

        void show(QPainter* p, int width, int height) const;
        void reset(Map&& m);

        void startSolver(); // start the solver while the game is running normaly
        std::optional<std::vector<Direction>> tryGetSolverResult();

        Map& getMap();
};
*/
#pragma once

#include <QPainter>

#include "map.h"
#include "display.h"
#include "Load.h"

class Game {
public:
    explicit Game(Map&& m);
    virtual ~Game() = default;

    virtual void show(QPainter* p, int width, int height) const;
    virtual void reset(Map&& m);

    Map& getMap();
    const Map& getMap() const;

protected:
    Map map;
    Display display;
};

#endif // GAME_H
