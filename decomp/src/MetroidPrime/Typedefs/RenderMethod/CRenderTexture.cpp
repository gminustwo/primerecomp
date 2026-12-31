#include "MetroidPrime/Typedefs/RenderMethod/CRenderTexture.hpp"

#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/NGameMaterialDataOverride.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrModelLightingData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRenderTexture.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/NRenderMethodUtils.hpp"

CRenderTexture::CRenderTexture(const rstl::rc_ptr< STypedefInterfaceProperties >& properties)
: CRenderMethodBase(properties), mOverrideTexture(CObjectId::Invalid()), mColor(1.f, 1.f, 1.f, 1.f) {}

CRenderTexture::~CRenderTexture() {}

TYPEDEF_CLASS_SOURCE(RenderTexture, 0x6fc13b67)
TYPEDEF_CLASS_BUILDS(RenderTexture, RenderMethod)

void CRenderTexture::EntityLoaded(CStateManager& mgr, CGameObjectComponent& component,
                                  const SLdrModelLightingData& lighting) {
  CRenderMethodBase::EntityLoaded(mgr, component, lighting);
  if (!GetData().x54_) {
    BuildSceneNode(GetData().x8_, mgr, component);
  }
}

void CRenderTexture::UpdateRenderState(const CStateManager& mgr) {
  if (GetData().x54_ && !GetPrimaryNode()) {
    return;
  }
  CRenderMethodBase::UpdateRenderState(mgr);
}

void CRenderTexture::SetColorEffect(EColorEffect effect, const CColor4f& color) {
  CRenderMethodBase::SetColorEffect(effect, color);
  if (effect == kCE_Effect3) {
    mColor = color;
    if (mNode) {
      mNode->SetColorDiffuse(color);
    }
  }
}

bool CRenderTexture::SetAnimUvPhase(float phase) {
  if (!mNode) {
    return false;
  }
  mNode->SetFrame(uint(phase));
  return true;
}

bool CRenderTexture::SetAnimUvRate(float rate) { return false; }

float CRenderTexture::GetCachedAnimUvPhase() const { return 0.f; }

float CRenderTexture::GetCachedAnimUvRate() const { return 0.f; }

const TSLdrVector< SLdrMaterialDataOverride >& CRenderTexture::GetMaterialDataOverride() const {
  return GetData().x18_;
}

CRenderTexture* CRenderTexture::AsRenderTexture() { return this; }

const CRenderTexture* CRenderTexture::GetAsRenderTexture() const { return this; }

inline NSimpleGeom::TOptions CRenderTexture::Options() const {
  const SLdrRenderTextureFlags& flags = GetData().mRenderTextureFlags;
  // Two of the options are the other way around in the data, or always there.
  return NSimpleGeom::TOptions(
      ushort(((flags.x1_ | flags.x2_ << 2 | flags.x4_ << 3 | flags.x5_ << 4 | flags.x6_ << 5) ^ 4) & 0xff));
}

void CRenderTexture::BuildSceneNode(CObjectId texture, CStateManager& mgr, CGameObjectComponent& component) {
  if (texture == CObjectId::Invalid()) {
    mgr.ObjectManager().DeleteComponentRequest(component.GetUniqueId());
    return;
  }
  SRenderDepthBiasOverrideData depthBias;
  NGameDepthBiasOverrideData::make_depth_bias_override_data(component, &depthBias, GetData().mDepthBiasOverride);
  const CEntityGOC* entity = component.EntityGOC();
  const NSimpleGeom::TOptions options = Options();
  const CSimpleGeomSceneNodeCreateData data(CRenderSceneNodeCreateData(""), *gpResourceStore, texture,
                                            entity->GetAreaAssetId(), depthBias, mColor, options);
  SetSceneNode(NSceneNodeProxy::make_scene_node_proxy_ptr(
      CSimpleGeomSceneNodeProxy::Build(mScene, data, NRenderMethodUtils::get_scaled_transform(*entity), false)));
}

void CRenderTexture::SetSceneNode(const rstl::ncrc_ptr< CSimpleGeomSceneNodeProxy >& node) {
  const SLdrRenderTextureFlags& flags = GetData().mRenderTextureFlags;
  if (flags.x0_) {
    node->Set92(flags.x3_ ? 4 : 3);
  } else if (flags.x1_) {
    node->Set92(2);
  }
  mNode = node;
  SetPrimaryNode(node);
}

void CRenderTexture::SetOverrideTexture(const CObjectId& texture, CStateManager& mgr, CGameObjectComponent& component) {
  if (texture == mOverrideTexture) {
    return;
  }
  mOverrideTexture = texture;
  BuildSceneNode(texture == CObjectId::Invalid() ? GetData().x8_ : mOverrideTexture, mgr, component);
}

const rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >&
CRenderTexture::BuildCreateDataForInGameTexture(CStateManager& mgr, CGameObjectComponent& component,
                                                const rstl::optional_object< CVector2i >& size) {
  if (!GetData().x54_) {
    mgr.ObjectManager().DeleteComponentRequest(component.GetUniqueId());
    return mCreateData;
  }
  SRenderDepthBiasOverrideData depthBias;
  NGameDepthBiasOverrideData::make_depth_bias_override_data(component, &depthBias, GetData().mDepthBiasOverride);
  const NSimpleGeom::TOptions options = Options();
  mCreateData = rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >(
      NEW CSimpleGeomSceneNodeCreateData(CRenderSceneNodeCreateData(""), depthBias, mColor, options, size));
  return mCreateData;
}

void CRenderTexture::BuildSceneNodeFromInGameTexture(CGameObjectComponent& component) {
  if (!mCreateData || !mCreateData->TextureToken()) {
    mCreateData = rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >();
    return;
  }
  const rstl::ncrc_ptr< CSimpleGeomSceneNodeProxy > node =
      NSceneNodeProxy::make_scene_node_proxy_ptr(CSimpleGeomSceneNodeProxy::Build(
          mScene, *mCreateData, NRenderMethodUtils::get_scaled_transform(*component.EntityGOC()), false));
  SetSceneNode(node);
  mCreateData = rstl::ncrc_ptr< CSimpleGeomSceneNodeCreateData >();
}

void CRenderTexture::DestroySceneNode() {
  SetPrimaryNode(rstl::ncrc_ptr< CSimpleGeomSceneNodeProxy >());
  mNode = rstl::ncrc_ptr< CSimpleGeomSceneNodeProxy >();
}

bool CRenderTexture::GetBounds(CAABox& bounds) {
  if (!mNode) {
    return false;
  }
  if (mNode->GetBoundsIfChanged(mBounds)) {
    mBounds = mBounds.GetTransformedAABox(mNode->GetTransform());
  }
  bounds = mBounds;
  return true;
}
