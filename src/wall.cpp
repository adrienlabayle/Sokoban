#include "Wall.h"

Wall::Wall(Coords coords) : StaticEntity(coords) {}

int Wall::getValue() const {
    return 1;
}

std::unique_ptr<StaticEntity> Wall::clone() const {
    return std::make_unique<Wall>(*this);
}
