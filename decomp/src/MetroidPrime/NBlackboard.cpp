#include "MetroidPrime/NBlackboard.hpp"

#include "Kyoto/Math/CMath.hpp"

namespace NBlackboard {

SBlackboardContainer::SBlackboardContainer() {}

SBlackboardContainer::~SBlackboardContainer() {}

CPhase::CPhase() : mPhase(0.f) {}

CPhase::CPhase(float phase) : mPhase(CMath::Clamp(0.f, phase, 1.f)) {}

CPhase::~CPhase() {}

CPhase::operator float() const { return mPhase; }

} // namespace NBlackboard
