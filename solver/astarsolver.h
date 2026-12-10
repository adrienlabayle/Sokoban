#ifndef ASTARSOLVER_H
#define ASTARSOLVER_H

#pragma once

#include <queue>
#include <unordered_set>
#include <algorithm>
#include <unordered_map>
#include <atomic>

#include "AStarState.h"

// structure of a node for the A* search tree
struct AStarNode {
    AStarState state;
    int gCost; // reel cost from the start (move count)
    int hCost; // heuristique estimation to the goal
    inline int fCost() const { return gCost + hCost; }

    // to sort the priority_queue (we want the lowest fCost in first)
    bool operator>(const AStarNode& other) const {
        return fCost() > other.fCost();
    }
};

class AStarSolver {
    public:
        AStarSolver(const Map& initialOriginalMap);

        bool solve(const std::atomic<bool>& stopSolverFlag);
        inline std::vector<Direction> getPathResult() const { return pathResult; }

    private:
        InitialMap initialMap;
        std::vector<Direction> pathResult;

        int calculateHeuristic(const AStarState& state) const;
        std::vector<std::pair<AStarState, Direction>> getNeighbors(const AStarState& state, const std::atomic<bool>& stopSolverFlag) const;
        std::vector<std::vector<bool>> reachableFromPlayer(const AStarState& state) const;
        bool isCornerDeadlock(Coords coords) const;

    bool simulateMove(AStarState& state, Direction dir) const;
};

#endif // ASTARSOLVER_H
