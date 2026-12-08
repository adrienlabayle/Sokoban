#include "againstaigame.h"
#include <chrono>
#include <iostream>

AgainstAiGame::AgainstAiGame(Map&& m)
    : Game(std::move(m))
    , aiMap(map)
    , aStarSolver(aiMap)
{
    startSolver();
}

AgainstAiGame::~AgainstAiGame()
{
    stopSolver();
}

void AgainstAiGame::stopSolver()
{
    stopSolverFlag = true;
    if (solverThread.joinable()) {
        auto startJoin = std::chrono::steady_clock::now();
        solverThread.join();
        auto endJoin = std::chrono::steady_clock::now();

        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(endJoin - startJoin).count();
        std::cout << "[Debug] solverThread.join() a pris : " << elapsedMs << " ms" << std::endl;
    }
    stopSolverFlag = false;
}

void AgainstAiGame::startSolver()
{
    stopSolver();

    {
        std::lock_guard<std::mutex> lock(resultMutex);
        solverResult.reset();
    }

    solverThread = std::thread([this]() {
        bool found = aStarSolver.solve(stopSolverFlag);

        if (stopSolverFlag) {
            return;
        }

        std::lock_guard<std::mutex> lock(resultMutex);
        if (found) {
            solverResult = aStarSolver.getPathResult();
        } else {
            solverResult = std::vector<Direction>{};
        }
    });
}

std::optional<std::vector<Direction>> AgainstAiGame::tryGetSolverResult()
{
    std::lock_guard<std::mutex> lock(resultMutex);
    if (solverResult.has_value()) {
        auto res = std::move(solverResult);
        solverResult.reset();
        return res;
    }
    return std::nullopt;
}

void AgainstAiGame::stepAi() {
    if (aiStepIndex >= aiResult.size()) {
        auto res = tryGetSolverResult();
        if (res.has_value() && !res->empty()) {
            aiResult = std::move(*res);
            aiStepIndex = 0;
        }
    }
    else {
        Direction dir = aiResult[aiStepIndex++];
        aiMap.movePlayer(dir);
    }
}

void AgainstAiGame::show(QPainter* p, int width, int height) const
{
    display.DisplayMap(p, width, height, map, aiMap);
}

void AgainstAiGame::reset(Map&& m)
{
    stopSolver();
    map = std::move(m);
    aiMap = map;
    aStarSolver = AStarSolver(aiMap);
    startSolver();
}

bool AgainstAiGame::checkWin() const
{
    return (map.winCheck() || aiMap.winCheck());
}
