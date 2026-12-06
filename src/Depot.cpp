#include "Depot.h"

Depot::Depot(Coords coords) : StaticEntity(coords) {}

int Depot::getValue() const {
    return 2;
}

std::unique_ptr<StaticEntity> Depot::clone() const {
    return std::make_unique<Depot>(*this);
}
