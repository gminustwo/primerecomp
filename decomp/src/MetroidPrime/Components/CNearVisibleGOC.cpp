#include "MetroidPrime/Components/CNearVisibleGOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrNearVisible.hpp"

// The names are guesses.
static const NScriptMsg::EScriptEvent skSE_BecameNearVisible = {0x9a32e1d7};
static const NScriptMsg::EScriptEvent skSE_BecameNotNearVisible = {0x29092d02};
static const NScriptMsg::EScriptEvent skSE_BecameVisible = {0xbd1d9069};
static const NScriptMsg::EScriptEvent skSE_BecameNotVisible = {0x409afbdf};
static const NScriptMsg::EScriptLink skSL_Touchable = {0xe23973af};
static const EComponentInterfaceType skTouchableInterface = EComponentInterfaceType(0x3f069be4);

static inline bool Differs(const rstl::optional_object< bool >& before, bool now) {
  return !before.valid() || *before != now;
}

COMPONENT_CASTS_SOURCE(CNearVisibleGOC, 0x6c5d597d)

CNearVisibleGOC::CNearVisibleGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateSlot(*this, &CNearVisibleGOC::Update)
, mTouchable(kInvalidUniqueId)
, mOcclusionId(-1) {}

CNearVisibleGOC::~CNearVisibleGOC() {}

COMPONENT_TYPE_SOURCE(CNearVisibleGOC, 0x6c5d597d)

COMPONENT_INTERFACE_SOURCE(CNearVisibleGOC, 0x6c5d597d)

void CNearVisibleGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x6a972240:
    OnAction_QueryVisibleState(mgr, msg);
    break;
  case 0x9c33c7b6:
    OnAction_QueryNearVisibleState(mgr, msg);
    break;
  }
}

void CNearVisibleGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mTouchable = FindLinkedComponent(mgr.GetObjectManager(), skSL_Touchable, skTouchableInterface);
  mOcclusionId =
      Properties< SLdrNearVisible >().x21_
          ? int(mgr.OcclusionManager()->GetOcclusionId(*this, EntityGOC()->GetAreaId(), NOcclusion::ENodeType(6)))
          : -1;
}

void CNearVisibleGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = ShouldUpdate();
  EntityGOC()->GetArea()->BeforeThink().Connect(mUpdateSlot);
  mUpdateSlot.SetActive(active);
}

void CNearVisibleGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = ShouldUpdate();
  EntityGOC()->GetArea()->BeforeThink().Connect(mUpdateSlot);
  mUpdateSlot.SetActive(active);
  if (!IsReallyActive() && Properties< SLdrNearVisible >().x24_) {
    RemoveAllVisibility(mgr);
  }
}

void CNearVisibleGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateSlot.Disconnect();
  if (Properties< SLdrNearVisible >().x24_) {
    RemoveAllVisibility(mgr);
  }
}

void CNearVisibleGOC::OnAction_QueryNearVisibleState(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mNearVisible.valid()) {
    QueueScriptMsgs(*mNearVisible ? skSE_BecameNearVisible : skSE_BecameNotNearVisible, mgr, msg.GetOriginator());
  }
}

void CNearVisibleGOC::OnAction_QueryVisibleState(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && mVisible.valid()) {
    QueueScriptMsgs(*mVisible ? skSE_BecameVisible : skSE_BecameNotVisible, mgr, msg.GetOriginator());
  }
}

void CNearVisibleGOC::Update(CStateManager& mgr, float dt) {
  CAABox bounds;
  CAABox nearBounds;
  BuildVisibleBounds(mgr, bounds, nearBounds);
  UpdateVisibility(mgr, bounds, nearBounds);
}

void CNearVisibleGOC::RemoveAllVisibility(CStateManager& mgr) {
  if (mVisible.valid() && *mVisible) {
    QueueScriptMsgs(skSE_BecameNotVisible, mgr);
  }
  if (mNearVisible.valid() && *mNearVisible) {
    QueueScriptMsgs(skSE_BecameNotNearVisible, mgr);
  }
  mVisible.clear();
  mNearVisible.clear();
}

void CNearVisibleGOC::BuildVisibleBounds(const CStateManager& mgr, CAABox& bounds, CAABox& nearBounds) const {
  const CEntityGOC* const entity = EntityGOC();
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mTouchable);
  if (component != nullptr && component->GetInterfaceType() == skTouchableInterface) {
    bounds = static_cast< const ITouchableGOC* >(component)->GetTouchBounds(mgr);
  } else {
    const CVector3f& scale = entity->Placement().mScale;
    bounds = CAABox(scale * -0.5f, scale * 0.5f).GetTransformedAABox(entity->Placement().mTransform);
  }
  nearBounds = bounds;
  const SLdrNearVisible& properties = Properties< SLdrNearVisible >();
  const float padding = mNearVisible.valid() && *mNearVisible ? AsReal(properties.x18_) : AsReal(properties.x14_);
  nearBounds = nearBounds.MakePaddedAABox(CVector3f(padding, padding, padding));
}

void CNearVisibleGOC::UpdateVisibility(CStateManager& mgr, const CAABox& bounds, const CAABox& nearBounds) {
  const SLdrNearVisible& properties = Properties< SLdrNearVisible >();
  bool visible = false;
  bool nearVisible = false;
  if (properties.x23_) {
    const CVector3f center = mgr.DisplayManager()->ConvertToNormalizedSpace(mgr, bounds.GetCenterPoint());
    if (center.GetZ() < 1.f) {
      const float x = center.GetX() - properties.x8_.GetX();
      const float y = center.GetY() - properties.x8_.GetY();
      visible = x * x + y * y < properties.x1c_ * properties.x1c_;
    }
  } else if (mgr.OcclusionManager()->ResultsValid(mgr, mOcclusionId)) {
    NOcclusion::TPrevisBoundsMask mask;
    mgr.OcclusionManager()->GetNearVisibleMask(mOcclusionId, mask);
    visible = mask.Has(NOcclusion::kPB_Visible);
    if (visible) {
      nearVisible = true;
    } else if (mNearVisible.valid() && *mNearVisible) {
      nearVisible = mask.Has(NOcclusion::kPB_StillNearVisible);
    } else {
      nearVisible = mask.Has(NOcclusion::kPB_NearVisible);
    }
  } else {
    visible = properties.x22_ ? NEntityUtils::IsBoxFullyOnScreenAndVisible(mgr, bounds)
                              : NEntityUtils::IsBoxOnScreenAndVisible(mgr, bounds);
    nearVisible = visible || NEntityUtils::IsBoxOnScreenAndVisible(mgr, nearBounds);
  }
  const rstl::optional_object< bool > wasVisible = mVisible;
  const rstl::optional_object< bool > wasNearVisible = mNearVisible;
  mVisible = visible || CheckForPlayerInBounds(mgr, bounds);
  mNearVisible = nearVisible || CheckForPlayerInBounds(mgr, bounds);
  if (Differs(wasVisible, *mVisible)) {
    QueueScriptMsgs(*mVisible ? skSE_BecameVisible : skSE_BecameNotVisible, mgr);
  }
  if (Differs(wasNearVisible, *mNearVisible)) {
    QueueScriptMsgs(*mNearVisible ? skSE_BecameNearVisible : skSE_BecameNotNearVisible, mgr);
  }
}

bool CNearVisibleGOC::CheckForPlayerInBounds(const CStateManager& mgr, const CAABox& bounds) {
  if (!Properties< SLdrNearVisible >().x20_) {
    return false;
  }
  const CAABox padded = bounds.MakePaddedAABox(CVector3f(2.f, 2.f, 2.f));
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  if (player != nullptr && padded.PointInside(player->Placement().mTranslation)) {
    const rstl::optional_object< CAABox > touch = NEntityUtils::GetTouchBounds(*player, mgr);
    if (touch.valid() && bounds.DoBoundsOverlap(*touch)) {
      return true;
    }
  }
  return false;
}

COMPONENT_CONSTRUCT(CNearVisibleGOC)
COMPONENT_SIZE(CNearVisibleGOC)
