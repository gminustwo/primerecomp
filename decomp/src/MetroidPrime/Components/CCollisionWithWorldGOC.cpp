#include "MetroidPrime/Components/CCollisionWithWorldGOC.hpp"

#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionWithWorld.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skTouched = {0x1a820ef9};
static const NScriptMsg::EScriptEvent skNoLongerTouched = {0x3d49d4cf};

COMPONENT_CASTS_SOURCE(CCollisionWithWorldGOC, 0x27568f71)

COMPONENT_TYPE_SOURCE(CCollisionWithWorldGOC, 0x27568f71)

COMPONENT_INTERFACE_SOURCE(CCollisionWithWorldGOC, 0x27568f71)

void CCollisionWithWorldGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

void CCollisionWithWorldGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterPhysicsSlot.Disconnect();
}

CCollisionWithWorldGOC::CCollisionWithWorldGOC(SGOComponentInfo& info)
: CGameObjectComponent(info), mAfterPhysicsSlot(*this, &CCollisionWithWorldGOC::AfterPhysics), mColliding(false) {}

CCollisionWithWorldGOC::~CCollisionWithWorldGOC() {}

void CCollisionWithWorldGOC::AfterPhysics(CStateManager& mgr, float dt) {
  const bool colliding = NPhysicsCollision::GetCollisionWithWorld_Boolean(
      *mgr.PhysicsWorld(),
      CSphere(EntityGOC()->Placement().mTranslation, Properties< SLdrCollisionWithWorld >().x18_), *mFilter);
  if (mColliding != colliding) {
    mColliding = colliding;
    QueueScriptMsgs(colliding ? skTouched : skNoLongerTouched, mgr);
  }
}

void CCollisionWithWorldGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) { Initialize(); }

void CCollisionWithWorldGOC::Initialize() {
  const rstl::auto_ptr< ICollisionFilterType > type = ICollisionFilterType::BuildFromScriptData(
      InterfaceOf< SLdrICollisionFilterType >(Properties< SLdrCollisionWithWorld >().x8_));
  mFilter = type.get() != nullptr ? type->BuildFilter() : rstl::rc_ptr< ICollisionFilter >();
  EntityGOC()->GetArea()->AfterPhysics().Connect(mAfterPhysicsSlot);
  mAfterPhysicsSlot.SetActive(mFilter.get() != nullptr && IsReallyActive());
}

void CCollisionWithWorldGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterPhysicsSlot.SetActive(mFilter.get() != nullptr && IsReallyActive());
}

COMPONENT_CONSTRUCT(CCollisionWithWorldGOC)
COMPONENT_SIZE(CCollisionWithWorldGOC)
