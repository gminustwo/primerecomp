#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/pair.hpp"
#include "types.h"

namespace NGameWater {
enum EWaterSortType : uchar;
} // namespace NGameWater

// How an actor is lit. The GameCube game's had its shadow and its light sources here.
class CLightParametersMP1 {
public:
  CLightParametersMP1(const CColor4f& a, const CColor4f& b, bool c, bool d, bool e);
  CLightParametersMP1();
  virtual ~CLightParametersMP1();

  // Which model flags it adds; the names are guesses.
  inline bool GetFlag13() const { return x28_1_; }
  inline bool GetFlag12() const { return x28_2_; }
  inline const CColor4f& GetColor() const { return mColor; }
  inline bool GetFlag0() const { return x28_0_; }
  inline const CColor4f& GetX18() const { return x18_; }

private:
  CColor4f mColor;
  CColor4f x18_;
  uchar x28_0_ : 1;
  uchar x28_1_ : 1;
  uchar x28_2_ : 1;
};
CHECK_SIZEOF(CLightParametersMP1, 0x30);

class CScannableParametersMP1 {
public:
  inline CScannableParametersMP1() : mScanId(CObjectId::Invalid()) {}
  inline CScannableParametersMP1(const CObjectId& scanId) : mScanId(scanId) {}

  inline const CObjectId& GetScannableObject0() const { return mScanId; }

private:
  CObjectId mScanId;
};
CHECK_SIZEOF(CScannableParametersMP1, 0x10);

class CVisorParametersMP1 {
public:
  inline CVisorParametersMP1(uint mask, bool b1, bool scanPassthrough)
  : mMask(mask), mB1(b1), mScanPassthrough(scanPassthrough) {}

  inline uint GetMask() const { return mMask; }
  inline bool GetBool1() const { return mB1; }
  inline bool GetScanPassthrough() const { return mScanPassthrough; }

  static inline CVisorParametersMP1 None() { return CVisorParametersMP1(0xf, false, false); }

private:
  uint mMask : 4; // the visors it can be targeted in, one bit each
  uint mB1 : 1;
  uint mScanPassthrough : 1;
};
CHECK_SIZEOF(CVisorParametersMP1, 4);

class CActorParametersMP1 {
public:
  typedef rstl::pair< CObjectId, CObjectId > TModelIds; // a model and its skin

  CActorParametersMP1();
  CActorParametersMP1(const CLightParametersMP1& light, const CScannableParametersMP1& scan,
                      const TModelIds& xray, const TModelIds& infra, const CObjectId& frozen,
                      const CVisorParametersMP1& visor, bool globalTimeProvider, float fadeIn,
                      float fadeOut, bool x94_7, bool hotInThermal, bool renderUnsorted,
                      bool x94_3, bool x94_4, bool noSortThermal, bool x94_6, float thermalHeat,
                      float particleThermalHeat, float sortBias,
                      NGameWater::EWaterSortType waterSort);

  CActorParametersMP1 Scannable(const CScannableParametersMP1& scan) const;
  CActorParametersMP1 HotInThermal(bool hot) const;
  CActorParametersMP1 ThermalHeat(float heat) const;
  CActorParametersMP1 ParticleThermalHeat(float heat) const;
  CActorParametersMP1 VisorParameters(const CVisorParametersMP1& visor) const;

  inline const CLightParametersMP1& GetLighting() const { return mLight; }
  inline const CScannableParametersMP1& GetScannable() const { return mScan; }
  inline const TModelIds& GetXRay() const { return mXRay; }
  inline const TModelIds& GetInfra() const { return mInfra; }
  inline const CObjectId& GetFrozen() const { return mFrozen; }
  inline const CVisorParametersMP1& GetVisorParameters() const { return mVisor; }
  inline bool UseGlobalRenderTime() const { return mUseGlobalRenderTime; }
  inline bool IsHotInThermal() const { return mHotInThermal; }
  inline bool ForceRenderUnsorted() const { return mForceRenderUnsorted; }
  inline bool GetFlag3() const { return x94_3_; }
  inline bool GetFlag4() const { return x94_4_; }
  inline bool NoSortThermal() const { return mNoSortThermal; }
  inline bool GetFlag6() const { return x94_6_; }
  inline bool GetFlag7() const { return x94_7_; }
  inline float GetFadeInTime() const { return mFadeInTime; }
  inline float GetFadeOutTime() const { return mFadeOutTime; }
  inline float GetThermalHeat() const { return mThermalHeat; }
  inline float GetParticleThermalHeat() const { return mParticleThermalHeat; }
  inline float GetSortBias() const { return mSortBias; }
  inline NGameWater::EWaterSortType GetWaterSortType() const { return mWaterSortType; }

private:
  CLightParametersMP1 mLight;
  CScannableParametersMP1 mScan;
  TModelIds mXRay;
  TModelIds mInfra;
  CObjectId mFrozen;
  CVisorParametersMP1 mVisor;
  uchar mUseGlobalRenderTime : 1;
  uchar mHotInThermal : 1;
  uchar mForceRenderUnsorted : 1;
  uchar x94_3_ : 1;
  uchar x94_4_ : 1;
  uchar mNoSortThermal : 1;
  uchar x94_6_ : 1;
  uchar x94_7_ : 1;
  float mFadeInTime;
  float mFadeOutTime;
  float mThermalHeat;
  float mParticleThermalHeat;
  float mSortBias;
  NGameWater::EWaterSortType mWaterSortType;
};
CHECK_SIZEOF(CActorParametersMP1, 0xb0);
