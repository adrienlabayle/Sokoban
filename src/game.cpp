#include "game.h"

Game::Game(Map&& m) :
    map(std::move(m)), aStarSolver(map)
{
    //aStarSolver.solve(); //before using two threads
    startSolver();
}

Game::~Game() {
    stopSolver();
}

void Game::stopSolver()
{
    stopSolverFlag = true; // warn the solver that it must stop
    if (solverThread.joinable()) {
        solverThread.join();
    }
    stopSolverFlag = false;
}

void Game::startSolver()
{
    stopSolver(); // if a we were already computing, we stop

    // we eventualy empty a old result
    {
        std::lock_guard<std::mutex> lock(resultMutex);
        solverResult.reset();
    }

    // we make the secondary thread spawn
    solverThread = std::thread([this]() {
        // Note : idéalement passer &stopSolverFlag à solve() pour pouvoir l'interrompre en plein milieu
        bool found = aStarSolver.solve(stopSolverFlag);

        std::lock_guard<std::mutex> lock(resultMutex);
        if (found) {
            solverResult = aStarSolver.getPathResult();
        } else {
            solverResult = std::vector<Direction>{};
        }
    });
}

std::optional<std::vector<Direction>> Game::tryGetSolverResult()
{
    std::lock_guard<std::mutex> lock(resultMutex);
    if (solverResult.has_value()) {
        auto res = std::move(solverResult);
        solverResult.reset();
        return res;
    }
    return std::nullopt;
}

void Game::show(QPainter* p, int width, int height) const
{
    display.DisplayMap(p, width, height, map);
}

void Game::reset(Map&& m){
    stopSolver();
    map = std::move(m);
    aStarSolver = AStarSolver(map);
    startSolver();
}

Map& Game::getMap() {
    return map;
}
