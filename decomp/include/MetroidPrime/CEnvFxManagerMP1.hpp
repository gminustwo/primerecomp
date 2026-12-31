#pragma once

#include "Kyoto/Audio/CAudioHandle.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEnvFxManagerGrid.hpp"
#include "MetroidPrime/CNearList.hpp"
#include "MetroidPrime/NGameAreaMP1.hpp"
#include "rstl/bit_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CEnvFxContextSceneNodeMPTProxy;
class CGenDescription;
class CStateManager;
struct SLdrEnvFxLooseData;

// Snow, rain and what floats in water around the player. The names are the GameCube game's, or guesses.
class CEnvFxManagerMP1 {
public:
  typedef rstl::reserved_vector< CVector3_Fixed8_8, 256 > TForces;

  CEnvFxManagerMP1();
  ~CEnvFxManagerMP1();

  void Initialize(CStateManager& mgr);
  void Destroy();
  void Update(CStateManager& mgr, float dt);
  void UpdateRenderData(const CStateManager& mgr);
  void ResetCellCache();
  void SetColorIntensity(float intensity);
  void FadeDensity(float density, int milliseconds);
  void FadeOpacity(float opacity, float time);
  bool IsAnyEffectActive() const;
  bool IsEffectActive(NGameAreaMP1::EEnvFxType type) const;
  bool IsEffectActiveAtPosition(NGameAreaMP1::EEnvFxType type, const CVector3f& pos) const;

  inline bool IsSplashActive() const { return mSplashActive; }
  inline float GetRainMagnitude() const { return mRainMagnitude; }
  inline void SetSplashRate(float rate) { mSplashRate = rate; } // for one frame

private:
  CVector3f GetParticleBoundsToWorldScale() const;
  CTransform4f GetModelToWorld() const;
  void MoveWrapCells(int x, int z);
  void SetHudEffectGeneratorRateScalar(CStateManager& mgr, float scale);
  void UpdateSound(CStateManager& mgr);
  void UpdateVisorSplashes(float dt, CStateManager& mgr, const CTransform4f& xf);
  void CreateForces(const CVector3_Fixed8_8& offset, TForces& forces, float dt, NGameAreaMP1::EEnvFxType type,
                    const CVector3f& worldToGrid) const;
  void UpdateCellVisibility(CStateManager& mgr, NGameAreaMP1::EEnvFxType type, const CTransform4f& camera,
                            const CTransform4f& xf, const CTransform4f& inverse);
  void CreateParticles(NGameAreaMP1::EEnvFxType type);
  void UpdateSnow(TForces& forces);
  void UpdateRain(const CVector3_Fixed8_8& offset, const CVector3f& worldToGrid, float dt);
  void UpdateUnderwater(const CVector3_Fixed8_8& offset);
  static void BuildNearList(CNearList& list, CStateManager& mgr);

  inline float GetNextDensity(float density, float dt) const;

  NGameAreaMP1::EEnvFxType mEffectType;
  float mColorIntensity;
  uchar mTextureDepths[4]; // by type
  CAABox mBounds;
  CVector3f mFocusCellPosition;
  bool mSplashActive;
  float mFirstSnowForce;
  int mSplashCell; // the player's while it rains on it, or -1
  int mPlayerCell;
  float mPlayerHeight;
  float mRainMagnitude; // the density
  float mTargetDensity;
  float mDensitySpeed;
  float mOpacity;
  float mTargetOpacity;
  float mOpacitySpeed;
  rstl::vector< CEnvFxManagerGrid > mGrids;
  rstl::bit_vector< rstl::vector< uint > > mDirtyCells; // to be looked at again
  CEnvFxManagerGridVisibility mVisibility;
  float mSplashRate;
  float mRainSoundFactor; // how much of what is around the player it rains on
  rstl::optional_object< TLockedToken< CGenDescription > > mVisorEffectDesc;
  TUniqueId mVisorEffect;
  bool mSoundActive;
  CAudioHandle mLeftSound;
  CAudioHandle mRightSound;
  rstl::reserved_vector< CVector3f, 16 > mSnowDrifts;
  uint mSeed;
  rstl::single_ptr< CEnvFxContextSceneNodeMPTProxy, NSceneNodeProxy::graveyard_traits > mNode;
  rstl::ncrc_ptr< SLdrEnvFxLooseData > mData;
  bool mUnderwater;
  int mWrapX;
  int mWrapZ;

  friend struct SEnvFxManagerMP1Layout;
};
CHECK_SIZEOF(CEnvFxManagerMP1, 0x1d8);

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
struct SEnvFxManagerMP1Layout {
  CHECK_OFFSETOF(CEnvFxManagerMP1, mFocusCellPosition, 0x24);
  CHECK_OFFSETOF(CEnvFxManagerMP1, mRainMagnitude, 0x44);
  CHECK_OFFSETOF(CEnvFxManagerMP1, mGrids, 0x60);
  CHECK_OFFSETOF(CEnvFxManagerMP1, mSplashRate, 0xb0);
  CHECK_OFFSETOF(CEnvFxManagerMP1, mVisorEffect, 0xd4);
  CHECK_OFFSETOF(CEnvFxManagerMP1, mSnowDrifts, 0xe4);
  CHECK_OFFSETOF(CEnvFxManagerMP1, mNode, 0x1b0);
  CHECK_OFFSETOF(CEnvFxManagerMP1, mUnderwater, 0x1c8);
};
#pragma GCC diagnostic pop
