#include "MetroidPrime/Player/SPlayerFrozenStateDataShip1.hpp"

SPlayerFrozenStateDataShip1::SPlayerFrozenStateDataShip1()
: x0_(CObjectId::Invalid()), x10_(CObjectId::Invalid()), x20_(CObjectId::Invalid()), x30_(CObjectId::Invalid()) {}

SPlayerFrozenStateDataShip1::SPlayerFrozenStateDataShip1(const CObjectId& a, const CObjectId& b, const CObjectId& c,
                                                         const CObjectId& d)
: x0_(a), x10_(b), x20_(c), x30_(d) {}
