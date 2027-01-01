#include "MetroidPrime/Components/CCameraTargetGOC.hpp"

#include "Kyoto/Animation/CChar.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/EScriptLink.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCameraTarget.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

static const NScriptMsg::EScriptLink skLocatorObject = {0xc9571666}; // the name is a guess

COMPONENT_CASTS_SOURCE(CCameraTargetGOC, 0xc1f64515)

// The level's file decides whether it is active, not whoever makes it.
static inline SGOComponentInfo& SetActive(SGOComponentInfo& info) {
  info.mActive = static_cast< const SLdrCameraTarget& >(*info.mProperties).mActive;
  return info;
}

CCameraTargetGOC::CCameraTargetGOC(SGOComponentInfo& info)
: CCameraTargetBaseGOC(SetActive(info)), mLocatorNode(-1), mLocatorObjectId(kInvalidUniqueId) {}

CCameraTargetGOC::~CCameraTargetGOC() {}

COMPONENT_TYPE_SOURCE(CCameraTargetGOC, 0xc1f64515)

void CCameraTargetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

inline const CChar* CCameraTargetGOC::GetLocatorCharacter(const CStateManager& mgr) const {
  const CGameObjectComponent* component =
      mgr.GetObjectManager().GetComponentById(mLocatorObjectId);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return nullptr;
  }
  const IRenderMethod* render = component->EntityGOC()->GetFirstRenderMethod(mgr);
  return render != nullptr ? render->GetCharacter() : nullptr;
}

void CCameraTargetGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (!Properties< SLdrCameraTarget >().mLocatorName.empty()) {
    mLocatorObjectId = FindLinkedComponent(mgr.GetObjectManager(), skLocatorObject,
                                           EComponentInterfaceType(0x749749f1));
    if (const CChar* character = GetLocatorCharacter(mgr)) {
      mLocatorNode =
          character->GetNodeId(Properties< SLdrCameraTarget >().mLocatorName, NAnim::kAS_Any);
    }
  }
}

CVector3f CCameraTargetGOC::GetLookAtPosition(const CStateManager& mgr,
                                              const CGameCamera& camera) const {
  if (mLocatorNode != -1) {
    if (const CChar* character = GetLocatorCharacter(mgr)) {
      return NEntityUtils::GetLocatorWorldTranslation(*character, *EntityGOC(), mLocatorNode);
    }
  }
  return CCameraTargetBaseGOC::GetLookAtPosition(mgr, camera);
}

ICameraTargetGOC::ETargetPriority
CCameraTargetGOC::GetTargetPriority(const CStateManager& mgr) const {
  return GetCameraTargetPriority(
      mgr, ETargetPriority(int(Properties< SLdrCameraTarget >().mCameraTargetPriority)));
}

CVector3f CCameraTargetGOC::GetDesiredCameraHeading(const CStateManager& mgr) const {
  if (Properties< SLdrCameraTarget >().mUseMovementHeading) {
    return CCameraTargetBaseGOC::GetTargetMotion().GetMovementHeading();
  }
  return CCameraTargetBaseGOC::GetDesiredCameraHeading(mgr);
}

rstl::optional_object< CAABox >
CCameraTargetGOC::GetLocalSpaceBounds_Internal(const CStateManager& mgr) const {
  const SLdrCameraTarget& data = Properties< SLdrCameraTarget >();
  if (data.mUseBoundsShape) {
    return CAABoxShapeData::ComputeAABox(*data.mBoundsShape, CTransform4f::skIdentity);
  }
  return CCameraTargetBaseGOC::GetLocalSpaceBounds_Internal(mgr);
}

void CCameraTargetGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  CCameraTargetBaseGOC::OnAction_Delete(mgr, msg);
}

COMPONENT_CONSTRUCT(CCameraTargetGOC)
COMPONENT_SIZE(CCameraTargetGOC)
