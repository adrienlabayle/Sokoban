#ifndef ASTARSTATE_H
#define ASTARSTATE_H

#pragma once

#include <vector>

#include "coords.h"
#include "Map.h"

struct InitialMap {
    int height;
    int width;
    std::vector<int> cells;
    std::vector<Coords> depots;
    std::vector<Coords> boxes;
    Coords playerCoords;

    InitialMap(const Map& map) : height(map.getHeight()), width(map.getWidth()), cells(height * width){
        for (int r = 0; r < height; ++r) {
            for (int c = 0; c < width; ++c) {
                int cellValue = map.getDisplayCells({r, c});
                if (cellValue == 2) {
                    depots.push_back({r, c});
                    cells[r * width + c] = 2;
                }
                else if (cellValue == 3) {
                    boxes.push_back({r, c});
                    cells[r * width + c] = 0;
                }
                else if (cellValue == 5) {
                    boxes.push_back({r, c});
                    depots.push_back({r, c});
                    cells[r * width + c] = 2;
                }
                else if (cellValue == 4) {
                    playerCoords = {r, c};
                    cells[r * width + c] = 0;
                }
                else {
                    cells[r * width + c] = cellValue;
                }
            }
        }
    }

    int getCells(Coords coords) const {
        return cells[coords.r * width + coords.c];
    }
};

struct AStarState {
    Coords playerPos;
    std::vector<Coords> boxes;

    AStarState(const InitialMap& initialMap) {
        playerPos = initialMap.playerCoords;
        boxes = initialMap.boxes;
        std::sort(boxes.begin(), boxes.end()); // always sort the boxes !
    }

    // operateur de comparaison indispensable pour stocker les états
    // dans un std::set (la "Closed List" de A*)
    bool operator<(const AStarState& other) const {
        if (!(playerPos == other.playerPos)) {
            return playerPos < other.playerPos;
        }
        return boxes < other.boxes;
    }

    bool operator==(const AStarState& other) const {
        return playerPos == other.playerPos && boxes == other.boxes;
    }
};

#endif // ASTARSTATE_H
