#include "MetroidPrime/Components/CLavaRenderVolumeGOC.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox2i.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrLavaRenderVolume.hpp"
#include "rstl/algorithm.hpp"

COMPONENT_CASTS_SOURCE(CLavaRenderVolumeGOC, 0xa7ee9c33)

CLavaRenderVolumeGOC::CLavaRenderVolumeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CLavaRenderVolumeGOC::UpdateRenderState)
, mSurfaceOffset(0.f)
, mHasSurfaceRotation(false) {}

CLavaRenderVolumeGOC::~CLavaRenderVolumeGOC() {}

COMPONENT_TYPE_SOURCE(CLavaRenderVolumeGOC, 0xa7ee9c33)

COMPONENT_INTERFACE_SOURCE(CLavaRenderVolumeGOC, 0xa7ee9c33)

void CLavaRenderVolumeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildRenderNode(mgr, IsReallyActive());
}

void CLavaRenderVolumeGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
}

void CLavaRenderVolumeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CLavaRenderVolumeGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

void CLavaRenderVolumeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetActive(active);
  }
  mUpdateRenderStateSlot.SetActive(active);
}

void CLavaRenderVolumeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mSceneNode.reset();
  mUpdateRenderStateSlot.Disconnect();
}

void CLavaRenderVolumeGOC::RebuildRenderNode(const CStateManager& mgr, bool active) {
  const SLdrLavaRenderVolume& properties = Properties< SLdrLavaRenderVolume >();
  if (properties.x8_ == CObjectId::Invalid()) {
    return;
  }
  const SLdrFluidSurfaceSimParams& simulation = properties.mFluidSurfaceSimParams;
  rstl::reserved_vector< CAABox2i, 8 > rects;
  const int count = rstl::min_val(int(simulation.x0_.size()), 8);
  for (int i = 0; i < count; ++i) {
    const SLdrFluidSurfaceSimRect& rect = simulation.x0_[i];
    const int x0 = rect.x0_;
    const int y0 = rect.x4_;
    const int x1 = rect.x8_;
    const int y1 = rect.xc_;
    rects.push_back(CAABox2i(rstl::min_val(x0, x1), rstl::min_val(y0, y1), rstl::max_val(x0, x1),
                             rstl::max_val(y0, y1)));
  }
  const CLavaSurfaceSceneNodeCreateData data(
      CRenderSceneNodeCreateData(""), gpResourceStore, EntityGOC()->GetAreaAssetId(), properties.x8_, simulation.x28_,
      simulation.x2c_, simulation.x30_, properties.x50_, properties.x54_, properties.x58_, properties.x5c_,
      properties.x60_, properties.x64_, properties.x68_, properties.x6c_, rects);
  const CLavaSurfaceSceneNodeProxy::FBuilder build = CLavaSurfaceSceneNodeProxy::spBuilder;
  mSceneNode.reset(static_cast< CLavaSurfaceSceneNodeProxyMP1* >(
      build(NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::kRTS_World), data, GetSurfaceTransform(), active)));
}

void CLavaRenderVolumeGOC::UpdateRenderState(const CStateManager& mgr) {
  if (mSceneNode.get() != nullptr) {
    const float time = mgr.GameData()->GetSurfaceTime();
    mSceneNode->SetTransform(GetSurfaceTransform());
    mSceneNode->SetTime(time);
  }
}

void CLavaRenderVolumeGOC::SetSurfaceOffset(float offset) {
  if (mSurfaceOffset != offset) {
    mSurfaceOffset = offset;
    if (mSceneNode.get() != nullptr) {
      mSceneNode->SetTransform(GetSurfaceTransform());
    }
  }
}

CTransform4f CLavaRenderVolumeGOC::GetSurfaceTransform() const {
  const CTransform4f& xf = EntityGOC()->Placement().mTransform;
  if (mSurfaceOffset == 0.f && !mHasSurfaceRotation) {
    return xf;
  }
  CTransform4f surface = xf;
  surface.Set(1, 3, mSurfaceOffset + surface.Get(1, 3));
  if (mHasSurfaceRotation) {
    surface.SetRotation(mSurfaceRotation);
  }
  return surface;
}

void CLavaRenderVolumeGOC::AddCollider(const CVector3f& pos, float scale) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->AddCollider(pos, scale);
  }
}

void CLavaRenderVolumeGOC::SetSurfaceHighlightInfo(const CVector3f& pos, float radius, float falloff, float amount) {
  if (mSceneNode.get() != nullptr) {
    mSceneNode->SetSurfaceHighlightInfo(pos, radius, falloff, amount);
  }
}

const CVector3f& CLavaRenderVolumeGOC::GetSurfaceHighlightPosition() const {
  return mSceneNode.get() != nullptr ? mSceneNode->GetSurfaceHighlightPosition() : CVector3f::skZeroVector;
}

COMPONENT_CONSTRUCT(CLavaRenderVolumeGOC)
COMPONENT_SIZE(CLavaRenderVolumeGOC)
