#ifndef AGAINSTAIGAME_H
#define AGAINSTAIGAME_H

#pragma once

#include <atomic>
#include <mutex>
#include <optional>
#include <thread>
#include <vector>
#include "game.h"
#include "AStarSolver.h"

class AgainstAiGame : public Game {
public:
    explicit AgainstAiGame(Map&& m);
    ~AgainstAiGame() override;

    void show(QPainter* p, int width, int height) const override;
    void reset(Map&& m) override;

    std::optional<std::vector<Direction>> tryGetSolverResult();
    void stepAi(Direction dir); // à relier à ta fonction de mouvement sur aiMap

private:
    Map aiMap;
    AStarSolver aStarSolver;

    std::thread solverThread;
    std::mutex resultMutex;
    std::optional<std::vector<Direction>> solverResult;
    std::atomic<bool> stopSolverFlag{false};

    void startSolver();
    void stopSolver();
};

#endif // AGAINSTAIGAME_H
