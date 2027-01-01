#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CMapUniverseMP1.hpp"
#include "MetroidPrime/CWorldMP1.hpp"
#include "MetroidPrime/NMapUtilsMP1.hpp"
#include "rstl/auto_ptr.hpp"
#include "rstl/list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGuiMapContextSceneNodeProxy;
class CMapAreaMP1;
class CMapWorldInfoMP1;
class CMapWorldMP1;
class CStateManager;
struct SGuiMapRenderData;

// Which level and room the maps show. In the GameCube game this was in CAutoMapper.
class CAutoMapControllerMP1 {
public:
  CAutoMapControllerMP1(const CStateManager& mgr);
  ~CAutoMapControllerMP1();

  void Update(const CStateManager& mgr);
  void RecalculateWorldSphere(const CStateManager& mgr) const;
  void UpdateSelectedWorldData(const CStateManager& mgr, NGuiMapFormat::CMapRenderState& state);
  const CVector3f& GetUniverseOffsetForWorld(int world) const;
  void UpdateSelectedUniverseData(const CStateManager& mgr, NGuiMapFormat::CMapRenderState& state);
  void UpdateUniversePlayerIndices(NGuiMapFormat::CMapRenderState& state) const;
  void UpdateDummyWorldLoading(const CStateManager& mgr);
  void UpdateByAutoPilotInstructions(const rstl::list< NMapUtilsMP1::CAutoPilotInstruction >& instructions);
  bool HasNewWorld() const;
  void SetFocusWorld(const IWorldMP1* world, bool changed);
  void UpdateMapVisibility(const CStateManager& mgr, CGuiMapContextSceneNodeProxy& proxy, bool all);
  void UpdateAreaRenderState(const CObjectId& area, const CMapWorldMP1& mapWorld, const CMapWorldInfoMP1& info,
                             CGuiMapContextSceneNodeProxy& proxy) const;
  void SetCurrPlayerWorld(IWorldMP1* world);
  bool HasValidWorld() const;
  bool HasNewArea() const;
  bool CanEnter() const;
  bool CheckLoadComplete();
  bool CheckAndConsumeWorldChangedFlag();
  IWorldMP1* DummyWorld(int index);
  rstl::ncrc_ptr< CMapAreaMP1 > GetSelectedMapArea() const;
  int GetPlayerAreaIndex() const;
  const CVector3f& GetWorldCenter(const CObjectId& world) const;
  CVector3f GetAreaHexPos(int area) const;
  const CVector3f& GetCenter() const;
  float GetRadius() const;
  const CObjectId& GetWorldAssetId(int index) const;
  const CMapWorldData& GetMapDataByIndex(int index) const;
  void InitializeUniverseRenderData(SGuiMapRenderData& data) const;

  inline int GetSelectionMode() const { return x26c_; } // guess
  inline void SetSelectionMode(int mode) { x26c_ = mode; }
  inline int GetFocusWorldIndex() const { return mFocusWorldIndex; }
  inline const IWorldMP1* GetFocusWorld() const { return mFocusWorld; }
  inline const IWorldMP1* GetPlayerWorld() const { return mPlayerWorld; }
  inline IWorldMP1* PlayerWorld() { return mPlayerWorld; }
  inline const CObjectId& GetPlayerAreaAssetId() const { return mPlayerAreaAssetId; }
  inline const CObjectId& GetSelectedAreaAssetId() const { return mSelectedAreaAssetId; }
  inline void SetSelectedAreaAssetId(const CObjectId& area) { mSelectedAreaAssetId = area; }

private:
  void FindWorldIndex(const CObjectId& world, int& index) const; // inlined; guess

  friend struct SAutoMapControllerMP1Check;

  TCachedToken< CMapUniverseMP1 > mUniverse;
  rstl::vector< rstl::auto_ptr< IWorldMP1 > > mDummyWorlds;
  int mFocusWorldIndex;
  const IWorldMP1* mFocusWorld; // null while it isn't loaded
  IWorldMP1* mPlayerWorld;
  bool mWorldChanged;
  rstl::reserved_vector< CVector3f, 6 > mUniverseOffsets;
  rstl::reserved_vector< NGuiMapFormat::TUniverseRenderColors, 6 > mWorldColors;
  CObjectId mFocusWorldAssetId;
  CObjectId mPlayerAreaAssetId;
  CObjectId mSelectedWorldAssetId;
  CObjectId mSelectedAreaAssetId;
  int x26c_; // 0: nothing moves, 1 and 5: the area below the view gets selected, 4: go to what is selected (guesses)
};
struct SAutoMapControllerMP1Check {
  CHECK_OFFSETOF(CAutoMapControllerMP1, mFocusWorldIndex, 0x28);
  CHECK_OFFSETOF(CAutoMapControllerMP1, mUniverseOffsets, 0x44);
  CHECK_OFFSETOF(CAutoMapControllerMP1, mWorldColors, 0x90);
  CHECK_OFFSETOF(CAutoMapControllerMP1, mPlayerAreaAssetId, 0x23c);
};
CHECK_SIZEOF(CAutoMapControllerMP1, 0x270);
