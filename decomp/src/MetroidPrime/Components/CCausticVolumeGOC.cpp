#include "MetroidPrime/Components/CCausticVolumeGOC.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCausticVolume.hpp"
#include "MetroidPrime/Typedefs/LdrToTransform4f.hpp"

COMPONENT_CASTS_SOURCE(CCausticVolumeGOC, 0xa7d1c922)

CCausticVolumeGOC::CCausticVolumeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CCausticVolumeGOC, 0xa7d1c922)

COMPONENT_INTERFACE_SOURCE(CCausticVolumeGOC, 0xa7d1c922)

void CCausticVolumeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
}

void CCausticVolumeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CCausticVolumeGOC::~CCausticVolumeGOC() {}

void CCausticVolumeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { mContextNode.reset(); }

void CCausticVolumeGOC::Create(CStateManager& mgr, const SCreateInfo& info) {
  CGameObjectComponent::Create(mgr, info);
  RebuildContextNode(mgr, Properties< SLdrCausticVolume >());
}

void CCausticVolumeGOC::RebuildContextNode(CStateManager& mgr, const SLdrCausticVolume& from) {
  mContextNode.reset();
  if (from.x18_ == CObjectId::Invalid()) {
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  const CVector3f& scale = entity.Placement().mScale;
  const CVector3f halfSize(__builtin_fabsf(scale.GetX()) * 0.5f, __builtin_fabsf(scale.GetY()) * 0.5f,
                           __builtin_fabsf(scale.GetZ()) * 0.5f);
  const CVector3f center = entity.Placement().mTransform.GetTranslation();
  const CAABox box(center - halfSize, center + halfSize);
  const SLdrCausticVolumeAttenuation& attenuation = from.mCausticVolumeAttenuation;
  const CVector3f fadeStart(attenuation.x0_, attenuation.x8_, attenuation.x10_);
  const CVector3f fadeEnd(attenuation.x4_, attenuation.xc_, attenuation.x14_);
  const CTransform4f xf = NScriptLoader::ConvertEditorEulerToTransform4f(from.x48_, CVector3f::skZeroVector);
  const float size = AsReal(from.x54_);
  const float* const row0 = xf.GetRowPtr(0);
  const CVector3f axisX(size * row0[0], size * row0[1], size * row0[2]);
  const float* const row1 = xf.GetRowPtr(1);
  const CVector3f axisY(size * row1[0], size * row1[1], size * row1[2]);
  const CVector2f scroll =
      CVector2f(AsReal(from.mWaterDirection.x0_), AsReal(from.mWaterDirection.x4_)).AsNormalizedOrZero() *
      reinterpret_cast< const float& >(from.x58_);
  const CContextSceneNodeCreateData base("");
  const CCausticContextSceneNodeCreateData data(base, gpResourceStore, from.x18_, entity.GetAreaAssetId(), box,
                                                fadeStart, fadeEnd, from.x8_, axisX, axisY, scroll);
  mContextNode.reset(CCausticContextSceneNodeProxy::Build(
      NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::kRTS_World), data, IsReallyActive(), 0));
}

void CCausticVolumeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mContextNode.get() != nullptr) {
    mContextNode->SetActive(IsReallyActive());
  }
}

COMPONENT_CONSTRUCT(CCausticVolumeGOC)
COMPONENT_SIZE(CCausticVolumeGOC)
