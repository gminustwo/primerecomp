#include "MetroidPrime/Components/CHeightfieldSurfaceDescriptionGOC.hpp"

#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/NHeightfieldUtils.hpp"
#include "MetroidPrime/CGameTerrainManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHeightfieldSurfaceDescription.hpp"

COMPONENT_CASTS_SOURCE(CHeightfieldSurfaceDescriptionGOC, 0x3a080954)

COMPONENT_TYPE_SOURCE(CHeightfieldSurfaceDescriptionGOC, 0x3a080954)

COMPONENT_INTERFACE_SOURCE(CHeightfieldSurfaceDescriptionGOC, 0x3a080954)

void CHeightfieldSurfaceDescriptionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CHeightfieldSurfaceDescriptionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

CHeightfieldSurfaceDescriptionGOC::CHeightfieldSurfaceDescriptionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mUpdateRenderStateSlot(*this, &CHeightfieldSurfaceDescriptionGOC::UpdateRenderState)
, mHeightMap(gpResourceStore->GetObj(
      NTextureFormat::build_texture_tag(Properties< SLdrHeightfieldSurfaceDescription >().x8_, info.mId))) {
  mHeightMap.Lock();
}

CHeightfieldSurfaceDescriptionGOC::~CHeightfieldSurfaceDescriptionGOC() {}

void CHeightfieldSurfaceDescriptionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.Disconnect();
  if (mSceneNode.get() != nullptr) {
    mgr.TerrainManager()->UnregisterAreaHeightfield(mSceneNode->GetGroupId());
    mSceneNode = rstl::ncrc_ptr< CHeightfieldSceneNodeProxy >();
  }
}

void CHeightfieldSurfaceDescriptionGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  OnLoad(mgr);
}

void CHeightfieldSurfaceDescriptionGOC::OnLoad(CStateManager& mgr) { RebuildRenderNode(mgr, IsReallyActive()); }

void CHeightfieldSurfaceDescriptionGOC::RebuildRenderNode(CStateManager& mgr, bool active) {
  if (!active) {
    if (mSceneNode.get() != nullptr) {
      mgr.TerrainManager()->UnregisterAreaHeightfield(mSceneNode->GetGroupId());
      mSceneNode = rstl::ncrc_ptr< CHeightfieldSceneNodeProxy >();
      mUpdateRenderStateSlot.Disconnect();
    }
    return;
  }
  const CEntityGOC* const entity = EntityGOC();
  const CObjectId& areaId = entity->GetAreaAssetId();
  NHeightfieldUtils::SSimpleHeightfieldData data;
  if (!mHeightMap.IsLocked()) {
    return;
  }
  TCachedToken< CGraphicsTextureToken > heightMap(mHeightMap);
  heightMap.Lock();
  if (const CGraphicsTextureToken* const texture = heightMap.TryCache()) {
    const SLdrHeightfieldSurfaceDescription& properties = Properties< SLdrHeightfieldSurfaceDescription >();
    data.mTexture = properties.x8_;
    data.mSamples = texture->GetWidth();
    data.x50_ = texture->GetHeight();
    data.mX = properties.mSampleDistance;
    data.mZ = properties.mElevationMinimum;
    data.mW = properties.mElevationMaximum - properties.mElevationMinimum;
    // Its middle is where the object is.
    const float offset = data.mX * float(uint(data.mSamples - 1)) * -0.5f;
    data.mTransform = entity->Placement().mTransform * CTransform4f::Translate(CVector3f(offset, 0.f, offset));
    const SHeightfieldMaterialCreateData material(Properties< SLdrHeightfieldSurfaceDescription >().x8_, areaId,
                                                  *gpResourceStore, data.mTransform, data.mX, data.mZ, data.mW);
    const CHeightfieldSceneNodeCreateData createData(CRenderSceneNodeCreateData("HeightfieldSurfaceDescription"),
                                                     material);
    mSceneNode = NSceneNodeProxy::make_scene_node_proxy_ptr(CHeightfieldSceneNodeProxy::Build(
        NGOCUtils::get_render_scene(mgr, *this, NRenderGOC::ERenderTargetScene(0)), createData, true));
    mgr.TerrainManager()->RegisterAreaHeightfield(mSceneNode->GetGroupId(), data);
  }
  heightMap.UnlockAndForget();
}

void CHeightfieldSurfaceDescriptionGOC::UpdateRenderState(const CStateManager& mgr) {}

void CHeightfieldSurfaceDescriptionGOC::SetFunctorsActive(CStateManager& mgr, bool active) {
  mUpdateRenderStateSlot.SetActive(active);
}

const CObjectId& CHeightfieldSurfaceDescriptionGOC::GetHeightMapObjectId() const {
  return Properties< SLdrHeightfieldSurfaceDescription >().x8_;
}

float CHeightfieldSurfaceDescriptionGOC::GetSampleDistance() const {
  return Properties< SLdrHeightfieldSurfaceDescription >().mSampleDistance;
}

float CHeightfieldSurfaceDescriptionGOC::GetElevationMinimum() const {
  return Properties< SLdrHeightfieldSurfaceDescription >().mElevationMinimum;
}

float CHeightfieldSurfaceDescriptionGOC::GetElevationRange() const {
  const SLdrHeightfieldSurfaceDescription& properties = Properties< SLdrHeightfieldSurfaceDescription >();
  return properties.mElevationMaximum - properties.mElevationMinimum;
}

void CHeightfieldSurfaceDescriptionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mUpdateRenderStateSlot.SetActive(IsReallyActive());
}

COMPONENT_CONSTRUCT(CHeightfieldSurfaceDescriptionGOC)
COMPONENT_SIZE(CHeightfieldSurfaceDescriptionGOC)
