#include "MetroidPrime/Components/CHealthDisplaySourceGOC.hpp"

#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CHealthGOC.hpp"
#include "MetroidPrime/Components/CObjectFollowGOC.hpp"
#include "rstl/vector.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_HealthChanged = {0x067c518e};
static const NScriptMsg::EScriptLink skSL_HealthObject = {0x58e44d1c};
static const EGOComponentType skHealthType = EGOComponentType(0x06e89be7);
static const EComponentInterfaceType skHealthInterface = EComponentInterfaceType(0x06e89be7);
static const EGOComponentType skCreatureHealthType = EGOComponentType(0x81519976);
static const EComponentInterfaceType skCreatureHealthInterface = EComponentInterfaceType(0x47dd70d9);
static const EGOComponentType skObjectFollowType = EGOComponentType(0x10ea9ec8);

COMPONENT_CASTS_SOURCE(CHealthDisplaySourceGOC, 0xad67f77f)

CHealthDisplaySourceGOC::CHealthDisplaySourceGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CHealthDisplaySourceGOC::Think)
, mMaxHealth(0)
, mHealth(0)
, mHealthId(uint(-1))
, mSource(kS_None) {}

CHealthDisplaySourceGOC::~CHealthDisplaySourceGOC() {}

COMPONENT_TYPE_SOURCE(CHealthDisplaySourceGOC, 0xad67f77f)

COMPONENT_INTERFACE_SOURCE(CHealthDisplaySourceGOC, 0xad67f77f)

void CHealthDisplaySourceGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CHealthDisplaySourceGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CHealthDisplaySourceGOC::Think(CStateManager& mgr, float dt) {
  if (mHealthId.GetRaw() == uint(-1)) {
    InitializeHealthSource(mgr);
  }
  UpdateHealthState(mgr);
}

void CHealthDisplaySourceGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool wasActive = mThinkSlot.IsActive();
  mThinkSlot.SetActive(IsReallyActive());
  if (!wasActive) {
    UpdateHealthState(mgr);
  }
}

void CHealthDisplaySourceGOC::UpdateHealthState(const CStateManager& mgr) {
  if (mSource == kS_None) {
    return;
  }
  const int maxHealth = mMaxHealth;
  const int health = mHealth;
  int left = 0;
  if (mSource == kS_CreatureHealth) {
    if (const CCreatureHealthGOC* const source =
            CCreatureHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHealthId))) {
      mMaxHealth = source->GetMaxHealth();
      left = source->GetHealthAsInt();
    }
  } else if (mSource == kS_Health) {
    if (const CHealthGOC* const source =
            CHealthGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mHealthId))) {
      mMaxHealth = source->GetMaxHP(mgr);
      left = source->GetRemainingHP(mgr);
    }
  }
  mHealth = left;
  if (maxHealth != mMaxHealth || health != mHealth) {
    QueueScriptMsgs(skSE_HealthChanged, mgr);
  }
}

void CHealthDisplaySourceGOC::AreaLoadedCallback(CStateManager& mgr) {
  InitializeHealthSource(mgr);
}

void CHealthDisplaySourceGOC::InitializeHealthSource(CStateManager& mgr) {
  rstl::vector< TUniqueId > objects;
  FindLinkedObjects(mgr.GetObjectManager(), skSL_HealthObject, objects);
  if (objects.empty()) {
    return;
  }
  const CGameObjectComponent* const object = mgr.ObjectManager().ComponentById(objects[0]);
  if (object == nullptr || object->EntityGOC() == nullptr) {
    return;
  }
  const CEntityGOC* const entity = object->EntityGOC();
  if (entity->GetFirstComponentByComponentType(skHealthType) != kInvalidUniqueId) {
    mSource = kS_Health;
    mHealthId = entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skHealthInterface);
  } else if (entity->GetFirstComponentByComponentType(skCreatureHealthType) != kInvalidUniqueId) {
    mSource = kS_CreatureHealth;
    mHealthId = entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), skCreatureHealthInterface);
  }
  const TUniqueId follow = EntityGOC()->GetFirstComponentByComponentType(skObjectFollowType);
  if (follow != kInvalidUniqueId) {
    if (CObjectFollowGOC* const component =
            static_cast< CObjectFollowGOC* >(mgr.ObjectManager().ComponentById(follow))) {
      component->SetDynamicDriverById(mgr, entity->GetUniqueId());
    }
  }
}

float CHealthDisplaySourceGOC::GetHealthPercentage() const {
  const float maxHealth = float(mMaxHealth);
  return __builtin_fabsf(maxHealth) < 0.00001f ? 0.f : float(mHealth) / maxHealth;
}

void CHealthDisplaySourceGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  EntityGOC()->GetArea()->ConnectAreaLoadedCallback(
      CGameArea::TManagerCallback(this, &CHealthDisplaySourceGOC::AreaLoadedCallback));
}

COMPONENT_CONSTRUCT(CHealthDisplaySourceGOC)
COMPONENT_SIZE(CHealthDisplaySourceGOC)
