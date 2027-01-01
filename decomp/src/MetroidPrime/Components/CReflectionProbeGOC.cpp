#include "MetroidPrime/Components/CReflectionProbeGOC.hpp"

#include "Kyoto/Graphics/CReflectionProbeContextSceneNodeProxy.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrReflectionProbe.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CPointShapeData.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/NRenderMethodUtils.hpp"

// The name is a guess.
static const ETypedefInterfaceType skPointShape = ETypedefInterfaceType(0xf80976bd);

COMPONENT_CASTS_SOURCE(CReflectionProbeGOC, 0x27807e39)

CReflectionProbeGOC::CReflectionProbeGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CReflectionProbeGOC, 0x27807e39)

COMPONENT_INTERFACE_SOURCE(CReflectionProbeGOC, 0x27807e39)

void CReflectionProbeGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CReflectionProbeGOC::OnAction_CaptureReflectionProbeScreenShot(CStateManager& mgr, const CScriptMsg& msg) {}

CReflectionProbeGOC::~CReflectionProbeGOC() {}

void CReflectionProbeGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mSceneNode.reset();
}

void CReflectionProbeGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  RebuildContextNode(mgr, IsReallyActive());
}

void CReflectionProbeGOC::RebuildContextNode(CStateManager& mgr, bool active) {
  const SLdrReflectionProbe& from = Properties< SLdrReflectionProbe >();
  if (from.x8_ == CObjectId::Invalid()) {
    mSceneNode.reset();
    return;
  }
  const CEntityGOC& entity = *EntityGOC();
  const CVector3f position = GetCapturePosition();
  const CAABox box = CAABox(CVector3f(-0.5f, -0.5f, -0.5f), CVector3f(0.5f, 0.5f, 0.5f))
                         .GetTransformedAABox(NRenderMethodUtils::get_scaled_transform(entity));
  const CReflectionProbeContextSceneNodeCreateData data("", gpResourceStore->GetStoreId(), entity.GetAreaAssetId(),
                                                        from.x8_, position, box, from.x40_, from.x44_, from.x48_,
                                                        from.x4c_);
  mSceneNode.reset(CReflectionProbeContextSceneNodeProxy::Build(
      NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::kRTS_World), active, 10, data));
}

void CReflectionProbeGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  RebuildContextNode(mgr, IsReallyActive());
}

CVector3f CReflectionProbeGOC::GetCapturePosition() const {
  const CEntityGOC& entity = *EntityGOC();
  const SLdrReflectionProbe& from = Properties< SLdrReflectionProbe >();
  if (!from.x18_.empty() && from.x18_[0].get() != nullptr && from.x18_[0]->GetTypedefInterfaceType() == skPointShape) {
    const rstl::auto_ptr< IPrimitiveShapeData > shape = IPrimitiveShapeData::BuildFromScriptData(from.x18_[0]);
    if (const CPointShapeData* const point = static_cast< const CPointShapeData* >(shape.get())) {
      return NRenderMethodUtils::get_scaled_transform(entity) * point->GetOffset();
    }
  }
  return entity.Placement().mTranslation;
}

rstl::optional_object< SReflectionProbeCaptureDesc >
CReflectionProbeGOC::BuildReflectionProbeCaptureDesc(const CStateManager& mgr) const {
  return rstl::optional_object< SReflectionProbeCaptureDesc >(); // only the tools take pictures
}

COMPONENT_CONSTRUCT(CReflectionProbeGOC)
COMPONENT_SIZE(CReflectionProbeGOC)
