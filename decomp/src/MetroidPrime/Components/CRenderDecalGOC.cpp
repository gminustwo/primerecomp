#include "MetroidPrime/Components/CRenderDecalGOC.hpp"

#include "Kyoto/Graphics/CDecalContextSceneNodeProxy.hpp"
#include "Kyoto/Graphics/SDecalDesc.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CColorModifierGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderDecal.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_ColorModifier = {0x3f323c0e};
static const EComponentInterfaceType skColorModifierInterface = EComponentInterfaceType(0xb85d6790);

COMPONENT_CASTS_SOURCE(CRenderDecalGOC, 0xd7b10efd)

CRenderDecalGOC::~CRenderDecalGOC() {}

COMPONENT_TYPE_SOURCE(CRenderDecalGOC, 0xd7b10efd)

COMPONENT_INTERFACE_SOURCE(CRenderDecalGOC, 0xd7b10efd)

void CRenderDecalGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CRenderDecalGOC::CRenderDecalGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateBeforeRenderStateSlot(*this, &CRenderDecalGOC::UpdateBeforeRenderState)
, mTransformChangedCallbackSlot(*this, &CRenderDecalGOC::TransformChangedCallback)
, mSceneVisibilityChangedSlot(*this, &CRenderDecalGOC::SceneVisibilityChanged)
, mDecal(kNoDecal)
, mAlbedo(1.f, 1.f, 1.f, 1.f)
, mMoved(false)
, mSceneVisible(false) {}

void CRenderDecalGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrRenderDecal >().x26_) {
    if (const CColorModifierGOC* const modifier =
            CColorModifierGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(
                FindLinkedComponent(mgr.GetObjectManager(), skSL_ColorModifier, skColorModifierInterface)))) {
      mAlbedo = modifier->GetColorAtCurrentTime();
    }
  }
}

void CRenderDecalGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool follows = Properties< SLdrRenderDecal >().x27_ && IsReallyActive();
  EntityGOC()->GetArea()->BeforeRenderState().Connect(mUpdateBeforeRenderStateSlot);
  mUpdateBeforeRenderStateSlot.SetActive(follows);
  EntityGOC()->TransformSignal().Connect(mTransformChangedCallbackSlot);
  mTransformChangedCallbackSlot.SetActive(follows);
  EntityGOC()->GetArea()->SceneVisibility().Connect(mSceneVisibilityChangedSlot);
  mSceneVisibilityChangedSlot.SetActive(true);
}

void CRenderDecalGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  TryInitializeDecal(mgr);
  UpdateActiveState(mgr);
}

void CRenderDecalGOC::SceneVisibilityChanged(CStateManager& mgr, bool visible) {
  mSceneVisible = visible;
  TryInitializeDecal(mgr);
  UpdateActiveState(mgr);
}

void CRenderDecalGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  RemoveDecal(mgr);
  mUpdateBeforeRenderStateSlot.Disconnect();
  mTransformChangedCallbackSlot.Disconnect();
  mSceneVisibilityChangedSlot.Disconnect();
}

void CRenderDecalGOC::TransformChangedCallback(const CEntityGOC& entity) {
  mMoved = true;
}

void CRenderDecalGOC::UpdateBeforeRenderState(CStateManager& mgr) {
  if (IsReallyActive() && mDecal != kNoDecal && Properties< SLdrRenderDecal >().x27_ && mMoved) {
    if (CDecalContextSceneNodeProxy* const decals = mgr.SceneManager()->DecalManager()) {
      const CEntityGOC::SPlacement& placement = EntityGOC()->Placement();
      decals->SetDecalTransform(mDecal, placement.mTransform, placement.mScale * 0.5f);
      mMoved = false;
    }
  }
}

void CRenderDecalGOC::TryInitializeDecal(CStateManager& mgr) {
  if (mDecal == kNoDecal && IsReallyActive() && mSceneVisible) {
    RebuildDecal(mgr);
    if (mAlbedo.GetRed() != 1.f || mAlbedo.GetGreen() != 1.f || mAlbedo.GetBlue() != 1.f || mAlbedo.GetAlpha() != 1.f) {
      SetDecalAlbedo(mgr, mAlbedo);
    }
  }
}

void CRenderDecalGOC::UpdateActiveState(CStateManager& mgr) {
  const bool follows = Properties< SLdrRenderDecal >().x27_;
  const bool active = IsReallyActive() && mSceneVisible;
  if (mDecal != kNoDecal) {
    if (CDecalContextSceneNodeProxy* const decals = mgr.SceneManager()->DecalManager()) {
      decals->SetDecalActivation(mDecal, active);
    }
  }
  mUpdateBeforeRenderStateSlot.SetActive(follows && active);
  mTransformChangedCallbackSlot.SetActive(follows && active);
  mSceneVisibilityChangedSlot.SetActive(true);
}

void CRenderDecalGOC::SetDecalAlbedo(CStateManager& mgr, const CColor4f& color) {
  mAlbedo = color;
  if (mDecal != kNoDecal) {
    if (CDecalContextSceneNodeProxy* const decals = mgr.SceneManager()->DecalManager()) {
      decals->SetDecalAlbedo(mDecal, color);
    }
  }
}

void CRenderDecalGOC::RemoveDecal(CStateManager& mgr) {
  if (mDecal != kNoDecal) {
    if (CDecalContextSceneNodeProxy* const decals = mgr.SceneManager()->DecalManager()) {
      decals->RemoveDecal(mDecal);
    }
    mDecal = kNoDecal;
  }
}

void CRenderDecalGOC::RebuildDecal(CStateManager& mgr) {
  RemoveDecal(mgr);
  const SLdrRenderDecal& properties = Properties< SLdrRenderDecal >();
  if (properties.x8_ == CObjectId::Invalid()) {
    return;
  }
  if (CDecalContextSceneNodeProxy* const decals = mgr.SceneManager()->DecalManager()) {
    const CEntityGOC* const entity = EntityGOC();
    const CObjectId& area = entity->GetAreaAssetId();
    const CEntityGOC::SPlacement& placement = entity->Placement();
    mDecal = int(decals->AddDecal(
        SDecalDesc(placement.mTransform, placement.mScale * 0.5f, gpResourceStore->GetStoreId(), area, properties.x8_,
                   CRelAngle::FromDegrees(properties.x1c_), short(properties.x20_), IsReallyActive())));
  }
}

COMPONENT_CONSTRUCT(CRenderDecalGOC)
COMPONENT_SIZE(CRenderDecalGOC)
