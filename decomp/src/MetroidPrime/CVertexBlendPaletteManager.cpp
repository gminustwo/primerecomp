#include "MetroidPrime/CVertexBlendPaletteManager.hpp"

#include "Kyoto/CObjectReference.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManager.hpp"

CVertexBlendPaletteManager::CVertexBlendPaletteManager(CStateManager&)
: mPaletteIds(3, CObjectId::Invalid())
, mTokens(3, rstl::optional_object< CToken >())
, mAreaId(gkInvalidAssetId)
, mObjectStoreId(0)
, mActive(false) {}

CVertexBlendPaletteManager::~CVertexBlendPaletteManager() {}

void CVertexBlendPaletteManager::InitializeForArea(IObjectStore* store, IAllocator* allocator, const CObjectId& area,
                                                   const CObjectId& a, const CObjectId& b, const CObjectId& c) {
  if (a == gkInvalidAssetId || b == gkInvalidAssetId || c == gkInvalidAssetId || mActive) {
    return;
  }
  mAreaId = area;
  mPaletteIds[0] = a;
  mPaletteIds[1] = b;
  mPaletteIds[2] = c;
  if (!HasValidPaletteObjects() || allocator == nullptr || store == nullptr) {
    return;
  }
  mObjectStoreId = store->GetStoreId();
  mTokens[0] = store->GetObj(CObjectTag('TXTR', a, area, allocator));
  mTokens[1] = store->GetObj(CObjectTag('TXTR', b, area, allocator));
  mTokens[2] = store->GetObj(CObjectTag('TXTR', c, area, allocator));
}

bool CVertexBlendPaletteManager::HasValidPaletteObjects() const {
  return mAreaId != gkInvalidAssetId && mPaletteIds[0] != gkInvalidAssetId && mPaletteIds[1] != gkInvalidAssetId &&
         mPaletteIds[2] != gkInvalidAssetId;
}

bool CVertexBlendPaletteManager::WaitForLoad(CStateManager& mgr) {
  if (!HasValidPaletteObjects() || !HasValidPaletteTokens()) {
    return false;
  }
  bool loaded = true;
  for (int i = 0; i < 3; ++i) {
    CToken& token = *mTokens[i];
    if (!token.IsLocked()) {
      token.Lock();
    }
    loaded &= token.HasLoaded();
  }
  if (!loaded) {
    return true;
  }
  AddPalette(mgr, mAreaId);
  return false;
}

bool CVertexBlendPaletteManager::HasValidPaletteTokens() const {
  return mObjectStoreId != 0 && mTokens[0].valid() && mTokens[1].valid() && mTokens[2].valid();
}

void CVertexBlendPaletteManager::AddPalette(CStateManager& mgr, const CObjectId& area) {
  if (area != mAreaId) {
    return;
  }
  if (mContext.get() == nullptr) {
    mContext.reset(CVertexBlendContextSceneNodeProxy::Build(mgr.SceneManager()->GetMasterScene(),
                                                            "VertexBlendContextNode", NVertexBlend::kPRT_ObjectStore, 6,
                                                            mObjectStoreId));
  }
  mContext->NodeData().SetActivePalette(mPaletteIds, mAreaId);
  mActive = true;
}

void CVertexBlendPaletteManager::RemovePalette(const CObjectId& area) {
  if (!mActive || area != mAreaId) {
    return;
  }
  for (int i = 0; i < 3; ++i) {
    mTokens[i] = rstl::optional_object< CToken >();
    mPaletteIds[i] = gkInvalidAssetId;
  }
  if (mContext.get() != nullptr) {
    mContext->NodeData().SetActivePalette(mPaletteIds, CObjectId::Invalid());
  }
  mActive = false;
}
