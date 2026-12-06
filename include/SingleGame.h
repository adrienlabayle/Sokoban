#ifndef SINGLEGAME_H
#define SINGLEGAME_H

#pragma once
#include "game.h"

class SingleGame : public Game {
public:
    using Game::Game;
    void reset(Map&& m) override;
};

#endif // SINGLEGAME_H
