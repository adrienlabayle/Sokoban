#include "game.h"

Game::Game(Map&& m)
    : map(std::move(m))
{
}

void Game::show(QPainter* p, int width, int height) const
{
    display.DisplayMap(p, width, height, map);
}

void Game::reset(Map&& m)
{
    map = std::move(m);
}

Map& Game::getMap()
{
    return map;
}

const Map& Game::getMap() const
{
    return map;
}

bool Game::checkWin() const
{
    return map.winCheck();
}

void Game::stepAi()
{

}
