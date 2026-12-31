#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/IAreaGameLogic.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEntityMP1;
class CGameArea;
class CPFAreaMP1;
class CScriptAreaAttributesMP1;
class CStateManager;
enum EGameObjectListMP1 : int;

// What goes with a loaded room; the GameCube game's CGameArea::CPostConstructed, whose names are used.
class CGameAreaPostConstructedMP1 {
public:
  CGameAreaPostConstructedMP1();

  void AreaPreloaded(const CGameArea& area);

  inline void SetOcclusionState(NGameAreaMP1::EOcclusionState state) {
    if (mOcclusionState != state) {
      mOcclusionState = state;
      mOcclusionPinger = 0;
    }
  }
  inline void PingOcclusion() {
    if (mOcclusionPinger < 2) {
      ++mOcclusionPinger;
    } else {
      mOcclusionPinger = 3;
      if (!mFinishedOccluding) {
        mFinishedOccluding = true;
      }
    }
  }

  rstl::optional_object< TToken< CPFAreaMP1 > > mPathToken;
  CPFAreaMP1* mPath;
  rstl::single_ptr< IGameObjectSmallList > x20_; // of some class with a virtual destructor
  const CScriptAreaAttributesMP1* mAreaAttributes;
  NGameAreaMP1::EOcclusionState mOcclusionState;
  int mOcclusionPinger; // frames that it has been out of sight
  float mOcclusionTime;
  bool mFinishedOccluding : 1;
  bool mSkipOcclusionPing : 1; // the next one
  bool mShouldRender : 1;
  float mThermalCurrent;
  float mThermalSpeed;
  float mThermalTarget;
  float mWorldLightingLevel;
  float mWorldLightingSpeed; // of two fades that go on side by side
  float mWorldLightingTarget;
  float mWorldLightingSpeed2;
  float mWorldLightingTarget2;
  int mPlayerActorsLoading; // the GameCube game's name
};
CHECK_SIZEOF(CGameAreaPostConstructedMP1, 0x68);

// What an area keeps for the GameCube game's part of it.
class CAreaGameLogicMP1 : public IAreaGameLogic {
public:
  CAreaGameLogicMP1(CGameArea& area);
  ~CAreaGameLogicMP1() override;
  void AliveUpdate(float dt) override;
  void AreaPreloaded(CStateManager& mgr) override;
  void AreaLoaded(CStateManager& mgr) override;
  bool AreaUnloading(CStateManager& mgr) override;
  void UpdatePathFindAreaTransform() override;
  void BeginLoadingContent() override;
  bool UpdateLoadingContent() override;
  void BeginUnloadingContent() override;
  bool UpdateUnloadingContent() override;
  void CacheTokenList(rstl::vector< CToken >& tokens) override;
  TGameObjectSmallLists BuildAdditionalObjectSmallLists() const override;

  void UpdateThermalHeat(float dt);
  void UpdateWorldLight(float dt);
  void SetOcclusionState(CStateManager& mgr, NGameAreaMP1::EOcclusionState state);
  void SetSceneActiveState(CStateManager& mgr, bool active);
  NGameAreaMP1::EOcclusionState GetOcclusionState() const;
  IGameObjectSmallList* GameObjectSmallList(EGameObjectListMP1 list);
  const IGameObjectSmallList* GetGameObjectSmallList(EGameObjectListMP1 list) const;
  void OnObjectCreated(CStateManager& mgr, CEntityMP1& entity);
  void OnObjectDeleted(CEntityMP1& entity);
  void SetAreaAttributes(CScriptAreaAttributesMP1* attributes);
  void PreRender();
  void PingOcclusionState();
  bool IsFinishedOccluding() const;
  void RemoveStaticGeometry();
  void AddStaticGeometry();
  bool GetShouldRender() const;
  void SetShouldRender(CStateManager& mgr, bool render);
  float GetOcclusionTime() const;
  void OtherAreaOcclusionChanged();
  void SetThermalHeatFade(float speed, float target);
  void SetWorldLightFade(float speed, float target);
  void SetSecondaryWorldLightFade(float speed, float target);
  float GetWorldLightExposureBias(float scale) const;
  float GetXrayLight() const;
  NGameAreaMP1::EEnvFxType GetEnvFxType() const;

  inline CPFAreaMP1* GetPathArea() const { return mPostConstructed.mPath; }
  inline const CObjectId& GetWe2AssetId() const { return mWe2AssetId; }
  inline bool GetX15() const { return x15_; }
  inline void SetX15(bool set) { x15_ = set; }
  inline int GetPlayerActorsLoading() const { return mPostConstructed.mPlayerActorsLoading; }
  inline void AddPlayerActorsLoading(int count) { mPostConstructed.mPlayerActorsLoading += count; }
  inline float GetThermalCurrent() const { return mPostConstructed.mThermalCurrent; }
  inline const CScriptAreaAttributesMP1* GetAreaAttributes() const { return mPostConstructed.mAreaAttributes; }

private:
  bool x15_;
  CObjectId mWe2AssetId; // the GameCube game's area
  rstl::vector< CToken > mTokens; // what the room waits for
  CGameAreaPostConstructedMP1 mPostConstructed;
};
CHECK_SIZEOF(CAreaGameLogicMP1, 0xa0);
