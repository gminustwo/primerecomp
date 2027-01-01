#include "MetroidPrime/Typedefs/CreaturePositionLogic/CCreaturePositionLogic_HoldPosition.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/Components/CCreatureNavigateBehaviorGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Typedefs/CreaturePositionLogic/NCreaturePositionLogic.hpp"

CCreaturePositionLogic_HoldPosition::CCreaturePositionLogic_HoldPosition(
    const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: ICreaturePositionLogic(properties), mOwnerId(kInvalidUniqueId) {}

CCreaturePositionLogic_HoldPosition::~CCreaturePositionLogic_HoldPosition() {}

TYPEDEF_CLASS_SOURCE(CreaturePositionLogic_HoldPosition, 0x4053b041)
TYPEDEF_CLASS_BUILDS(CreaturePositionLogic_HoldPosition, CreaturePositionLogic)

bool CCreaturePositionLogic_HoldPosition::EntityLoaded(CStateManager& mgr, TUniqueId owner) {
  mOwnerId = owner;
  return true;
}

bool CCreaturePositionLogic_HoldPosition::AreaEntitiesLoaded(CStateManager& mgr) { return true; }

void CCreaturePositionLogic_HoldPosition::Update(CStateManager& mgr, float dt) {
  if (!mDesiredPosition.valid()) {
    mDesiredPosition = FindOwner(mgr)->EntityGOC()->Placement().mTranslation;
  }
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_HoldPosition::GetDesiredPosition() const {
  return mDesiredPosition;
}

const rstl::optional_object< CVector3f >& CCreaturePositionLogic_HoldPosition::GetWaypointPosition() const {
  return mDesiredPosition;
}

void CCreaturePositionLogic_HoldPosition::SetDesiredPosition(CStateManager& mgr, const CVector3f& position) {
  mDesiredPosition = position;
}

float CCreaturePositionLogic_HoldPosition::GetMinimumDistanceFromTarget(const CStateManager& mgr) const { return 1.f; }

bool CCreaturePositionLogic_HoldPosition::IsDesiredPositionValid(const CStateManager& mgr) const {
  return mDesiredPosition.valid();
}

void CCreaturePositionLogic_HoldPosition::ResetPosition(CStateManager& mgr) { mDesiredPosition.clear(); }

void CCreaturePositionLogic_HoldPosition::Activate(CStateManager& mgr) { mDesiredPosition.clear(); }

void CCreaturePositionLogic_HoldPosition::Deactivate(CStateManager& mgr) { mDesiredPosition.clear(); }

void CCreaturePositionLogic_HoldPosition::SetInitialLocomotionMode(CStateManager& mgr,
                                                                   CCreatureNavigateBehaviorGOC& behavior) {
  NCreaturePositionLogic::SetInitialLocomotionMode(mgr, behavior);
}

void CCreaturePositionLogic_HoldPosition::UpdateLocomotionMode(CStateManager& mgr,
                                                               CCreatureNavigateBehaviorGOC& behavior) {}

const SLdrLocomotionModeControl* CCreaturePositionLogic_HoldPosition::GetLocomotionModeControl() const {
  return nullptr;
}

const SLdrCommonPositioningData& CCreaturePositionLogic_HoldPosition::GetCommonData() const {
  return GetData().mCommonPositioningData;
}

const CCreaturePositioningGOC* CCreaturePositionLogic_HoldPosition::GetOwner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

CCreaturePositioningGOC* CCreaturePositionLogic_HoldPosition::Owner(const CStateManager& mgr) const {
  return FindOwner(mgr);
}

const CEntityGOC* CCreaturePositionLogic_HoldPosition::GetEntityGOC(const CStateManager& mgr) const {
  return FindOwner(mgr)->EntityGOC();
}
