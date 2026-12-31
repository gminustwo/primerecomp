#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class IObjectStore;

// A world of which only the map is loaded.
class CDummyWorldMP1 : public IWorldMP1 {
public:
  enum EPhase { kP_Loading, kP_LoadingMap, kP_Done };

  CDummyWorldMP1(IObjectStore& store, const CObjectId& world, bool loadMap);
  ~CDummyWorldMP1() override;

  const CObjectId& IGetWorldAssetId() const override;
  const rstl::string& IGetStringTableEntry() const override;
  const CMapWorldMP1* IGetMapWorld() const override;
  CMapWorldMP1* IMapWorld() override;
  bool IHasMapWorld() const override;
  bool ICheckWorldComplete(const CStateManager& mgr) override;
  CGuiMap* IGetGuiMapPtr() override;

private:
  bool mLoadMap;
  EPhase mPhase;
  CObjectId mWorldAssetId;
  rstl::single_ptr< TCachedToken< CGuiMap > > mGuiMap;
  rstl::single_ptr< CMapWorldMP1 > mMapWorld;
  CObjectId x30_;
  IObjectStore* mStore;
};
CHECK_SIZEOF(CDummyWorldMP1, 0x48);
