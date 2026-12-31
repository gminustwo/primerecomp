#include "MetroidPrime/Components/CHeatDistortionHintGOC.hpp"

#include "Kyoto/Math/FastSqrt.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/IPrimitiveShapeProviderGOC.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHeatDistortionHint.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Shape = {0x3becb558};
static const EComponentInterfaceType skShapeProviderInterface = EComponentInterfaceType(0x146d1410);

COMPONENT_CASTS_SOURCE(CHeatDistortionHintGOC, 0xd008829f)

CHeatDistortionHintGOC::~CHeatDistortionHintGOC() {}

COMPONENT_TYPE_SOURCE(CHeatDistortionHintGOC, 0xd008829f)

COMPONENT_INTERFACE_SOURCE(CHeatDistortionHintGOC, 0xd008829f)

void CHeatDistortionHintGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x1204713:
    OnAction_OffRequest(mgr, msg);
    break;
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
  case 0xe114962c:
    OnAction_OnRequest(mgr, msg);
    break;
  }
}

CHeatDistortionHintGOC::CHeatDistortionHintGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CHeatDistortionHintGOC::Think)
, mHint(Properties< SLdrHeatDistortionHint >().xc_, Properties< SLdrHeatDistortionHint >().x8_)
, mShapeProvider(kInvalidUniqueId) {}

void CHeatDistortionHintGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  rstl::vector< TUniqueId > shapes;
  FindLinkedComponents(mgr.GetObjectManager(), skSL_Shape, skShapeProviderInterface, shapes);
  if (shapes.size() == 1) {
    mShapeProvider = shapes[0];
    EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
    mHint.mStrength = 0.f;
  }
  mHint.mArea = EntityGOC()->GetAreaAssetId();
  if (IsReallyActive() && Properties< SLdrHeatDistortionHint >().x18_) {
    AddToHintManager(mgr);
  }
}

void CHeatDistortionHintGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && mShapeProvider != kInvalidUniqueId);
  if (IsReallyActive()) {
    AddToHintManager(mgr);
  } else {
    RemoveFromHintManager(mgr);
  }
}

void CHeatDistortionHintGOC::AddToHintManager(CStateManager& mgr) {
  CHeatDistortionHintManager& manager = mgr.SceneManager()->PostFXManager()->HeatDistortionHintManager();
  if (!manager.ContainsHint(mHint)) {
    manager.AddHeatDistortionHint(mHint);
  }
}

void CHeatDistortionHintGOC::RemoveFromHintManager(CStateManager& mgr) {
  mgr.SceneManager()->PostFXManager()->HeatDistortionHintManager().RemoveHeatDistortionHint(mHint);
}

void CHeatDistortionHintGOC::OnAction_OnRequest(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    AddToHintManager(mgr);
  }
}

void CHeatDistortionHintGOC::OnAction_OffRequest(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    RemoveFromHintManager(mgr);
  }
}

void CHeatDistortionHintGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveFromHintManager(mgr);
  mThinkSlot.Disconnect();
}

void CHeatDistortionHintGOC::Think(CStateManager& mgr, float dt) {
  if (!IsReallyActive()) {
    mThinkSlot.SetActive(false);
    return;
  }
  const CObjectId current = mgr.AreaManager()->GetCurrentAreaAssetId();
  if (!mgr.AreaManager()->IsOrParentOfComparisonAreaAssetId(mHint.mArea, current)) {
    return;
  }
  float strength = 1.f;
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(mShapeProvider);
  if (component != nullptr && component->GetInterfaceType() == skShapeProviderInterface) {
    const IPrimitiveShapeProviderGOC& provider = static_cast< const IPrimitiveShapeProviderGOC& >(*component);
    const CVector3f camera = mgr.DisplayManager()->GetCurrentCameraTransform(mgr).GetTranslation();
    const TPrimitiveShapeList* const shapes = provider.GetPrimitiveShapeList(mgr);
    const NTouchableUtils::SShapeTransformData xf = provider.GetPrimitiveShapeTransformData(mgr);
    if (shapes != nullptr) {
      float distanceSquared = 0.f;
      if (!NTouchableUtils::PointInsideShapeList(camera, *shapes, xf)) {
        CVector3f closest = CVector3f::skZeroVector;
        distanceSquared = 999999.9f;
        for (int i = 0; i < shapes->size(); ++i) {
          if (NTouchableUtils::GetClosestPositionOnShape(*provider.EntityGOC(), *(*shapes)[i], camera, &closest)) {
            const float squared = (camera - closest).MagSquared();
            if (squared < distanceSquared) {
              distanceSquared = squared;
            }
          }
        }
      }
      const SLdrHeatDistortionHint& properties = Properties< SLdrHeatDistortionHint >();
      const float inner = properties.x10_;
      const float outer = properties.x14_;
      const float distance = distanceSquared > 0.f ? FastSqrtF(distanceSquared) : 0.f;
      if (!(distance <= inner)) {
        strength = distance < outer ? 1.f - (distance - inner) / (outer - inner) : 0.f;
      }
    }
  }
  mHint.mStrength = strength * Properties< SLdrHeatDistortionHint >().x8_;
}

COMPONENT_CONSTRUCT(CHeatDistortionHintGOC)
COMPONENT_SIZE(CHeatDistortionHintGOC)
