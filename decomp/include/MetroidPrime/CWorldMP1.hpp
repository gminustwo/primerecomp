#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CGuiMap;
class CMapWorldMP1;
class CStateManager;
class IObjectStore;

// What the map screens ask of a world.
class IWorldMP1 {
public:
  virtual ~IWorldMP1();
  virtual const CObjectId& IGetWorldAssetId() const = 0;
  virtual const rstl::string& IGetStringTableEntry() const = 0; // the name of its map
  virtual const CMapWorldMP1* IGetMapWorld() const = 0;
  virtual CMapWorldMP1* IMapWorld() = 0;
  virtual bool IHasMapWorld() const = 0;
  virtual bool ICheckWorldComplete(const CStateManager& mgr) = 0;
  virtual CGuiMap* IGetGuiMapPtr() = 0; // the class's name is a guess
};

// A level: little more than its map is left of the GameCube game's CWorld, now that the areas are
// CGameAreaManager's.
class CWorldMP1 : public IWorldMP1 {
public:
  enum EAreaTravelType : int;

  CWorldMP1(IObjectStore& store, CObjectId world);
  ~CWorldMP1() override;

  const CObjectId& IGetWorldAssetId() const override;
  const rstl::string& IGetStringTableEntry() const override;
  const CMapWorldMP1* IGetMapWorld() const override;
  CMapWorldMP1* IMapWorld() override;
  bool IHasMapWorld() const override;
  bool ICheckWorldComplete(const CStateManager& mgr) override;
  CGuiMap* IGetGuiMapPtr() override;

  const CMapWorldMP1* GetMapWorld() const;
  bool CheckWorldComplete(const CStateManager& mgr, const CObjectId& area, const CObjectId& x);
  void TravelToArea(const TAreaId& area, CStateManager& mgr, EAreaTravelType type);
  void PreRender(CStateManager& mgr);
  void SetQuitReason(const CStateManager& mgr);
  void AddPersistentSound(CObjectId sound, CAudioHandle handle);
  void StopPersistentSound(CObjectId sound);
  void StopPersistentSounds();
  bool IsPersistentSound(CObjectId sound) const;
  inline const CObjectId& GetWorldAssetId() const { return mWorldAssetId; }

private:
  // The names are guesses.
  enum EPhase { kP_Loading, kP_LoadingMap, kP_Unknown2, kP_Unknown3, kP_Done };

  struct SPersistentSound {
    inline SPersistentSound(const CObjectId& sound, const CAudioHandle& handle) : mSound(sound), mHandle(handle) {}

    CObjectId mSound;
    CAudioHandle mHandle;
  };

  EPhase mPhase;
  CObjectId mWorldAssetId;
  rstl::single_ptr< TCachedToken< CGuiMap > > mGuiMap;
  rstl::single_ptr< CMapWorldMP1 > mMapWorld;
  CObjectId x30_;
  IObjectStore* mStore;
  rstl::reserved_vector< SPersistentSound, 10 > mPersistentSounds;
  NGameInstanceState::EQuitReason mQuitReason;

  friend struct SWorldMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SWorldMP1Layout {
  CHECK_OFFSETOF(CWorldMP1, mWorldAssetId, 0xc);
  CHECK_OFFSETOF(CWorldMP1, mGuiMap, 0x20);
  CHECK_OFFSETOF(CWorldMP1, mMapWorld, 0x28);
  CHECK_OFFSETOF(CWorldMP1, mStore, 0x40);
  CHECK_OFFSETOF(CWorldMP1, mPersistentSounds, 0x48);
  CHECK_OFFSETOF(CWorldMP1, mQuitReason, 0x114);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CWorldMP1, 0x118);
