#include "singlegame.h"

void SingleGame::reset(Map&& m) {
    map = std::move(m);
}