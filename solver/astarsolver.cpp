#include "AStarSolver.h"
#include <iostream>

AStarSolver::AStarSolver(const Map& initialOriginalMap) : initialMap(initialOriginalMap){

}

// simple heuristique : sum of the manhattan distance between each box and his closest depot
int AStarSolver::calculateHeuristic(const AStarState& state) const {
    int h = 0;

    // for each box, find the minimal distance towards an available depot
    for (const auto& box : state.boxes) {
        int minDst = 999999;
        for (const auto& depot : initialMap.depots) {
            int dst = std::abs(box.r - depot.r) + std::abs(box.c - depot.c);
            if (dst < minDst) {
                minDst = dst;
            }
        }
        h += minDst;
    }

    return h;
}

// simulation of a move on a given state; WATCHOUT : we check the cells, box and player positions on the current stat and not the initial map, which can be both different
bool AStarSolver::simulateMove(AStarState& state, Direction dir) const {
    int dr = 0;
    int dc = 0;

    switch (dir) {
    case Direction::Left:  dc--; break;
    case Direction::Right: dc++; break;
    case Direction::Up:    dr--; break;
    case Direction::Down:  dr++; break;
    default: break;
    }

    Coords wantedCoords = state.playerPos + Coords{dr, dc};

    // check if the wanted position is in the map and not a wall
    if (wantedCoords.c >= 0 && wantedCoords.c < initialMap.width && wantedCoords.r >= 0 && wantedCoords.r < initialMap.height) {
        if (initialMap.getCells(wantedCoords) == 1) {
            return false; // Wall
        }

        // chek if there is a box on the wanted pos
        auto it = std::find(state.boxes.begin(), state.boxes.end(), wantedCoords);
        if (it != state.boxes.end()) {
            // there is a box at the wanted coords, so we check behind her if we can move her
            Coords boxWantedCoords = {wantedCoords.r + dr, wantedCoords.c + dc};

            // check if the next cell is valid (in the map and not a wall or an other box)
            if (boxWantedCoords.c >= 0 && boxWantedCoords.c < initialMap.width && boxWantedCoords.r >= 0 && boxWantedCoords.r < initialMap.height) {
                if (initialMap.getCells(boxWantedCoords) != 1 && !isCornerDeadlock(boxWantedCoords)) { // we also check if the boxWantedCoords is not a corner
                    auto itOtherBox = std::find(state.boxes.begin(), state.boxes.end(), boxWantedCoords);
                    if (itOtherBox == state.boxes.end()) {
                        // the cell at the wanted box coords is in the map, not a wall and not a box, so we can move both of the player and the box
                        *it = boxWantedCoords;
                        // important: keep the box sorted, so that the operator< of the std::set can work well
                        std::sort(state.boxes.begin(), state.boxes.end());
                        state.playerPos = wantedCoords;
                        return true;
                    }
                }
            }
            return false; // the box cant be push
        } else {
            // empty case or depot, the player simply move in the wanted direction
            state.playerPos = wantedCoords;
            return true;
        }
    }
    return false;
}

// generate the valid neighbors (simulate the move for each reachable boxes and each directions and stock the given stats)
std::vector<std::pair<AStarState, Direction>> AStarSolver::getNeighbors(const AStarState& state, const std::atomic<bool>& stopSolverFlag) const {
    std::vector<std::pair<AStarState, Direction>> neighbors;

    int h = initialMap.height;
    int w = initialMap.width;

    Coords directionsC[4] = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    Direction directionsD[4] = {Direction::Up, Direction::Right, Direction::Down, Direction::Left};

    std::vector<std::vector<bool>> reachable = reachableFromPlayer(state);

    for (auto& box : state.boxes) {
        for (int k = 0; k < 4; k++) {
            if (stopSolverFlag.load()) {
                return neighbors;
            }

            Coords pushFrom = box + directionsC[k];
            if (pushFrom.r >= 0 && pushFrom.r < h && pushFrom.c >= 0 && pushFrom.c < w) {
                if (reachable[pushFrom.r][pushFrom.c]) {
                    AStarState newState = state; // copy of the actual state
                    newState.playerPos = pushFrom;

                    Direction pushDir = directionsD[(k + 2) % 4]; // clockwise direction, so if k = 2, which is down direction, we got 2+2%4 = 0 = up direction
                    if (simulateMove(newState, pushDir)) {
                        neighbors.push_back({newState, pushDir});
                    }
                }
            }
        }
    }

    return neighbors;
}

std::vector<std::vector<bool>> AStarSolver::reachableFromPlayer(const AStarState& state) const{
    int h = initialMap.height;
    int w = initialMap.width;
    std::vector<std::vector<bool>> visited(h, std::vector<bool>(w, false));
    std::queue<Coords> q;

    auto start = state.playerPos;
    visited[start.r][start.c] = true;
    q.push(start);

    const int di[4] = {-1, 1, 0, 0};
    const int dj[4] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto [ci, cj] = q.front();
        q.pop();

        for (int k = 0; k < 4; k++) {
            int ni = ci + di[k];
            int nj = cj + dj[k];
            if (ni < 0 || ni >= h || nj < 0 || nj >= w) continue;
            if (visited[ni][nj]) continue;
            if ((initialMap.getCells({ni, nj}) == 1) || state.isBox({ni, nj})) continue;

            visited[ni][nj] = true;
            q.push({ni, nj});
        }
    }
    return visited;
}

bool AStarSolver::isCornerDeadlock(Coords coords) const {
    if (initialMap.getCells(coords) == 2) return false; // if this is a depot, no matter what, corner or not, its a legit case

    Coords directions[] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}}; // in the clockwise direction

    for (int dir = 0; dir < 4; dir++) {
        Coords wantedCoords = coords + directions[dir];
        if (wantedCoords.c >= 0 && wantedCoords.c < initialMap.width && wantedCoords.r >= 0 && wantedCoords.r < initialMap.height)
            if(initialMap.getCells(wantedCoords) == 1)
            {
                // we check the two neighbors edge (not the one in oposition direction), this way if one of the two edges is a wall, there is a corner
                Coords neighborEdge1 = coords + directions[(((dir - 1) % 4) + 4) % 4];
                Coords neighborEdge2 = coords + directions[(((dir + 1) % 4) + 4) % 4];

                bool edge1IsWall = (neighborEdge1.c >= 0 && neighborEdge1.c < initialMap.width &&
                                    neighborEdge1.r >= 0 && neighborEdge1.r < initialMap.height && initialMap.getCells(neighborEdge1) == 1);
                bool edge2IsWall = (neighborEdge2.c >= 0 && neighborEdge2.c < initialMap.width &&
                                    neighborEdge2.r >= 0 && neighborEdge2.r < initialMap.height && initialMap.getCells(neighborEdge2) == 1);

                if(edge1IsWall || edge2IsWall)
                    return true;

                return false; // else it can be either a single wall next to the coords case, or a corridor, but not a corner
            }
    }

    return false;
}

// ///////////////////////////////////////////////////////////////////////////////////////////////////////

// main algorithme A*
bool AStarSolver::solve(const std::atomic<bool>& stopSolverFlag) {
    // 1. build the initial state from the map
    AStarState startState(initialMap);

    // 2. data structure of the A*; the openList is a heap that pop the best AStarNode, the one with the lowest fCost
    std::priority_queue<AStarNode, std::vector<AStarNode>, std::greater<AStarNode>> openList;
    std::unordered_set<AStarState, AStarStateHash> closedList; // the closedList is a bst(binary search tree) self-balanced by the black-red rotations logics
    // the goal of the closedList is to archive all the state already seen,
    // this way we dont have to modify the AStarNodes in the openList whene needed which is not really possible,
    // instead we just add a new node in the openList and check in the closedList each time if the current state has been already seen

    // a map to memorize where we come from : current state -> {last state, done move}
    std::unordered_map<AStarState, std::pair<AStarState, Direction>, AStarStateHash> cameFrom; // the map is based on a red-black tree, exactly like the std::set

    // 3. put the initial AStarNode in the openList
    int startH = calculateHeuristic(startState);
    openList.push({startState, 0, startH});

    while (!openList.empty() && !stopSolverFlag) {
        // get the node with the lowest fCost
        AStarNode currentNode = openList.top();
        openList.pop();

        // win condition : are all the boxes on a depot ?
        if (currentNode.hCost == 0) {
            std::cout << "Solution trouvee en " << currentNode.gCost << " mouvements !" << std::endl;

            // reconstruction of the path
            AStarState currentState = currentNode.state;

            // As long as we haven't reached back to the beginning (the initial state has no parent in cameFrom)
            auto it = cameFrom.find(currentState);
            while (it != cameFrom.end()) {
                const AStarState& previousState = it->second.first;
                Direction move = it->second.second;

                pathResult.push_back(move);
                currentState = previousState;

                it = cameFrom.find(currentState);
            }

            // we reached back from the end, so the path is upside down
            std::reverse(pathResult.begin(), pathResult.end());

            // ////////////////////////////////////////////////////////// ici prendre la sequence et lutiliser pour deplacer l'ia en direct dans le jeu !!!!
            std::cout << "Sequence de mouvements (" << pathResult.size() << ") : \n";
            for (Direction d : pathResult) {
                // Affiche ta direction (par exemple selon ton enum : Up, Down, Left, Right)
                switch (d) {
                case Direction::Up :
                    std::cout << "up, ";
                    break;
                case Direction::Down :
                    std::cout << "down, ";
                    break;
                case Direction::Left :
                    std::cout << "left, ";
                    break;
                case Direction::Right :
                    std::cout << "right, ";
                    break;
                default:
                    break;
                }

            }

            return true;
        }

        // if the state has already been checked, we pass
        if (closedList.count(currentNode.state)) {
            continue;
        }
        closedList.insert(currentNode.state);

        // explore the neighbors (4 directions)
        for (auto& [neighborState, moveDir] : getNeighbors(currentNode.state, stopSolverFlag)) {
            if (closedList.count(neighborState)) {
                continue;
            }

            if (stopSolverFlag) {
                break;
            }

            // We save the parent and the move that led to it, this way we can know what was the actions that led to the win
            cameFrom.insert({neighborState, {currentNode.state, moveDir}});

            int tentativeGCost = currentNode.gCost + 1;
            int hCost = calculateHeuristic(neighborState);

            openList.push({neighborState, tentativeGCost, hCost});
        }
    }

    std::cout << "Aucune solution trouvee (map insoluble)." << std::endl;
    return false;
}
