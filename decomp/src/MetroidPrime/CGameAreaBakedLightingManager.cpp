#include "MetroidPrime/CGameAreaBakedLightingManager.hpp"

#include "Kyoto/Graphics/CBakedLightingDataStorage.hpp"
#include "Kyoto/Graphics/NBakedLighting.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaResource.hpp"
#include "MetroidPrime/NGameArea.hpp"

static const ushort skContextPriority = 8;

CGameAreaBakedLightingManager::CGameAreaBakedLightingManager()
: mTextures{CObjectId::Invalid(), CObjectId::Invalid()}
, mProbes{CObjectId::Invalid(), CObjectId::Invalid()}
, mPrimaryColor(1.f, 1.f, 1.f, 1.f)
, mSecondaryColor(1.f, 1.f, 1.f, 1.f) {}

CGameAreaBakedLightingManager::~CGameAreaBakedLightingManager() {}

void CGameAreaBakedLightingManager::SetBakedLightingTextureTokenId(const CObjectId& a, const CObjectId& b) {
  if (a != CObjectId::Invalid()) {
    mTextures[0] = a;
    mTextures[1] = b;
  }
}

void CGameAreaBakedLightingManager::SetBakedLightingProbeTokenId(const CObjectId& a, const CObjectId& b) {
  if (a != CObjectId::Invalid()) {
    mProbes[0] = a;
    mProbes[1] = b;
  }
}

void CGameAreaBakedLightingManager::SetPrimaryBakedLightingModulationColor(const CColor4f& color) {
  mPrimaryColor = color;
  if (mContext.get() != nullptr) {
    mContext->SetModulationColor(CColor4f::Modulate(mPrimaryColor, mSecondaryColor));
  }
}

void CGameAreaBakedLightingManager::SetSecondaryBakedLightingModulationColor(const CColor4f& color) {
  mSecondaryColor = color;
  if (mContext.get() != nullptr) {
    mContext->SetModulationColor(CColor4f::Modulate(mPrimaryColor, mSecondaryColor));
  }
}

void CGameAreaBakedLightingManager::InitializeRenderNodes(const CStateManager& mgr, IObjectStore& store,
                                                          const CGameArea& area) {
  const NGameArea::ERoomType type = area.GetRoomType();
  if (type != NGameArea::kRT_Zone && !NGameArea::is_playable_room_type(type) && !NGameArea::is_ui_room_type(type) &&
      type != NGameArea::kRT_Unknown8) {
    return;
  }

  rstl::optional_object< CToken > texture;
  if (mTextures[0] != CObjectId::Invalid()) {
    texture = store.GetObj(NTextureFormat::build_texture_tag(mTextures[0], mTextures[1]));
    texture->Lock();
  }
  rstl::optional_object< CToken > probes;
  if (mProbes[0] != CObjectId::Invalid()) {
    probes = store.GetObj(NBakedLighting::build_light_probe_tag(mProbes[0], mProbes[1]));
    probes->Lock();
  }

  const rstl::ncrc_ptr< CSceneProxy >& scene = area.GetSceneProxy();
  rstl::single_ptr< IBakedLightingProbeStorage > storage;
  if (probes.valid()) {
    storage = NBakedLighting::build_light_probe_storage(*probes);
  }
  rstl::ncrc_ptr< CBakedLightingDataStorage > data;
  if (texture.valid() || storage.get() != nullptr) {
    data = rstl::make_ncrc_ptr< CBakedLightingDataStorage >(texture, rstl::move(storage));
  }
  if (data.get() != nullptr) {
    mContext.reset(CBakedLightingContextSceneNodeProxy::Build(
        scene, nullptr, true, skContextPriority, rstl::move(data), type == NGameArea::kRT_Zone,
        area.GetZoneLightProbeBounds(mgr), CColor4f::Modulate(mPrimaryColor, mSecondaryColor), 0));
  }
}

void CGameAreaBakedLightingManager::Shutdown() {
  mResource.clear();
  mTextures[0] = CObjectId::Invalid();
  mTextures[1] = CObjectId::Invalid();
  mProbes[0] = CObjectId::Invalid();
  mProbes[1] = CObjectId::Invalid();
  mContext.reset();
}

const NBakedLighting::SAtlasLookup* CGameAreaBakedLightingManager::GetAtlasLookupForId(const CGuid& id) const {
  if (!mResource.valid()) {
    return nullptr;
  }
  const TLockedToken< CGameAreaResource > resource(*mResource);
  const CGameAreaResource::TAtlasLookups& lookups = resource->mAtlasLookups;
  const rstl::vector< CGuid >::const_iterator at =
      rstl::binary_find(lookups.keys().begin(), lookups.keys().end(), id, rstl::less< CGuid >());
  return at == lookups.keys().end() ? nullptr : lookups.values().data() + (at - lookups.keys().begin());
}

void CGameAreaBakedLightingManager::SetBakedLightingContextPriority(int priority) {
  if (mContext.get() != nullptr) {
    mContext->SetPriority(priority);
  }
}
