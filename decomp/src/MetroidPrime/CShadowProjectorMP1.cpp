#include "MetroidPrime/CShadowProjectorMP1.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/CShadowDecalSceneNodeCreateData.hpp"
#include "Kyoto/Graphics/SShadowDecalInfo.hpp"
#include "Kyoto/IFactory.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "rstl/optional_object.hpp"

CShadowProjectorMP1::CShadowProjectorMP1(EShadowProjectorStyle style, uint size,
                                         const NCustomRender::SShadowMapLodParams& lodParams)
: mStyle(style), mSize(size), mLodParams(lodParams), mValid(false) {}

CShadowProjectorMP1::~CShadowProjectorMP1() {}

void CShadowProjectorMP1::CalculateProjectionInfo(const CStateManager& mgr, const CGameObjectComponent& owner,
                                                  const CModelDataMP1& modelData, const CTransform4f& xf,
                                                  EShadowProjectorMeshes meshes, float height, float scale) {
  mValid = false;
  const CSceneNodeProxy* const caster = modelData.GetSceneNodeProxy(NModelDataMP1::kWM_Normal);
  if (caster == nullptr) {
    return;
  }
  switch (mStyle) {
  case kSPS_Simple:
    if (mSimpleShadow.get() == nullptr) {
      mSimpleShadow.reset(NEW CSimpleShadowMP1(NSimpleShadow::kDM_Unknown1, mSize, 1.f, 1.f, 10000.f));
      mSimpleShadow->SetIgnoreHeightOpacity(true);
      mSimpleShadow->SetLodParams(mLodParams);
    }
    mSimpleShadow->SetUserAlpha(scale);
    mSimpleShadow->Calculate(owner, modelData, xf, mgr, true, meshes == kSPM_Zero);
    break;
  case kSPS_Decal: {
    if (mDecalProxy.get() == nullptr) {
      mDecalProxy.reset(CShadowDecalSceneNodeProxy::Build(
          owner.EntityGOC()->GetArea()->GetSceneProxy(), true, 0,
          CShadowDecalSceneNodeCreateData(CContextSceneNodeCreateData(""), rstl::optional_object< CObjectTag >(),
                                          gpResourceStore->GetStoreId(), mSize)));
    }
    const CAABox bounds = modelData.GetBounds();
    const CVector3f center = xf * bounds.GetCenterPoint();
    const CTransform4f shadowXf =
        CTransform4f::LookAt(center, center + CVector3f(0.f, -1.f, 0.f), xf.GetColumn(2), 1.9073486e-06f);
    const COBBox box(shadowXf, CVector3f((bounds.GetMaxPoint().GetX() - bounds.GetMinPoint().GetX()) * 0.5f,
                                         (bounds.GetMaxPoint().GetZ() - bounds.GetMinPoint().GetZ()) * 0.5f,
                                         (bounds.GetMaxPoint().GetY() - bounds.GetMinPoint().GetY()) * 0.5f));
    SShadowDecalInfo::TCasters casters;
    casters.push_back(caster->GetNode());
    mDecalProxy->SetShadowInfo(SShadowDecalInfo(
        kSDM_ScreenSpace, COBBox(CTransform4f::skIdentity, CVector3f::skOneVector), scale, 0.f,
        NSimpleShadow::default_shadow_depth_bias_push_meters(), mLodParams, rstl::move(casters), box.CalculateAABox(),
        box, height, true, meshes == kSPM_Zero, false));
    break;
  }
  default:
    return;
  }
  mValid = true;
}

void CShadowProjectorMP1::MakeInvalid() { mValid = false; }

void CShadowProjectorMP1::AddToRenderer(const CStateManager& mgr) {
  if (mValid) {
    CGameRenderCommandState& state = *GameLogicMP1(mgr).RenderCommandState();
    if (mSimpleShadow.get() != nullptr) {
      mSimpleShadow->AddToRenderer(state);
    }
    if (mDecalProxy.get() != nullptr) {
      state.AddShadowCommand(*mDecalProxy);
    }
  }
}
