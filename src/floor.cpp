#include "Floor.h"

Floor::Floor(Coords coords) : StaticEntity(coords) {}

int Floor::getValue() const {
    return 0;
}

std::unique_ptr<StaticEntity> Floor::clone() const {
    return std::make_unique<Floor>(*this);
}
