#ifndef GAME_H
#define GAME_H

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

    virtual bool checkWin() const;

    virtual void stepAi();

    Map& getMap();
    const Map& getMap() const;

protected:
    Map map;
    Display display;
};

#endif // GAME_H
