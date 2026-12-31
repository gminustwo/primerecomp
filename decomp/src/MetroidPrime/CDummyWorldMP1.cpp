#include "MetroidPrime/CDummyWorldMP1.hpp"

#include "GuiSys/CGuiMap.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CMapWorldMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CUniverseInfo.hpp"
#include "MetroidPrime/Player/CGameState.hpp"

CDummyWorldMP1::CDummyWorldMP1(IObjectStore& store, const CObjectId& world, bool loadMap)
: mLoadMap(loadMap), mPhase(kP_Loading), mWorldAssetId(world), x30_(CObjectId::Invalid()), mStore(&store) {}

CDummyWorldMP1::~CDummyWorldMP1() {}

const CMapWorldMP1* CDummyWorldMP1::IGetMapWorld() const { return mMapWorld.get(); }

CMapWorldMP1* CDummyWorldMP1::IMapWorld() { return mMapWorld.get(); }

bool CDummyWorldMP1::ICheckWorldComplete(const CStateManager& mgr) {
  switch (mPhase) {
  case kP_Loading: {
    const CAreaInfo* const info = mgr.GetGameState().GetUniverseInfo()->GetAreaInfo(mWorldAssetId);
    if (info != nullptr && mLoadMap) {
      const CObjectId map(info->GetX30());
      if (map != CObjectId::Invalid()) {
        mGuiMap.reset(NEW TCachedToken< CGuiMap >(mStore->GetObj(CObjectTag('CMAP', map, mWorldAssetId, nullptr))));
        mGuiMap->Lock();
      }
    }
    mPhase = mLoadMap ? kP_LoadingMap : kP_Done;
    if (!mLoadMap) {
      return false;
    }
  }
  case kP_LoadingMap:
    if (!mGuiMap->TryToCache()) {
      return false;
    }
    mMapWorld.reset(NEW CMapWorldMP1(mGuiMap->GetLast()));
    mPhase = kP_Done;
  case kP_Done:
    return true;
  }
  return false;
}

CGuiMap* CDummyWorldMP1::IGetGuiMapPtr() { return mGuiMap->GetLast(); }

const CObjectId& CDummyWorldMP1::IGetWorldAssetId() const { return mWorldAssetId; }

const rstl::string& CDummyWorldMP1::IGetStringTableEntry() const { return IGetMapWorld()->GetName(); }

bool CDummyWorldMP1::IHasMapWorld() const { return mMapWorld.get() != nullptr; }
