#pragma once

#include "MetroidPrime/CRippleManagerMP1.hpp"
#include "MetroidPrime/ScriptTypes.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CScriptWaterMP1;
class CStateManager;
class CVector3f;

// Splashes and ripples: who made one, and when.
class CFluidPlaneManagerMP1 {
public:
  class CFluidProfile {
  public:
    void Clear();

  private:
    float x0_;
    float x4_;
    float x8_;
    float xc_;
    float x10_;
    float x14_; // it isn't cleared
  };

  class CSplashRecord {
  public:
    inline CSplashRecord(TUniqueId id) : mTime(0.f), mId(id) {}

    inline float GetTime() const { return mTime; }
    inline void SetTime(float time) { mTime = time; }
    inline TUniqueId GetUniqueId() const { return mId; }

  private:
    float mTime;
    TUniqueId mId;
  };

  CFluidPlaneManagerMP1();

  void Update(float dt);
  void StartFrame(bool x) const;
  void EndFrame() const;
  float GetLastSplashDeltaTime(TUniqueId id) const;
  float GetLastRippleDeltaTime(TUniqueId id) const;
  // The last one is new: without it nothing is seen.
  void CreateSplash(TUniqueId id, CStateManager& mgr, const CScriptWaterMP1& water,
                    const CVector3f& pos, float scale, bool sound, bool effect);

  static void RippleAmpTabulate();
  static uint GetFreqTableIndex(float scale);

  static CFluidProfile sProfile;
  static uchar sRippleAmpTable[64][64];
  static uchar sRippleAmpMinDist[64];
  static uchar sRippleAmpMaxDist[64];
  static const float kOldestTime;

  inline CRippleManagerMP1& RippleManager() { return mRippleManager; }

private:
  CRippleManagerMP1 mRippleManager;
  rstl::reserved_vector< CSplashRecord, 32 > mSplashes;
  float mUVTime;
  mutable bool x128_;
  mutable bool x129_;
};
CHECK_SIZEOF(CFluidPlaneManagerMP1, 0x130);
CHECK_SIZEOF(CFluidPlaneManagerMP1::CFluidProfile, 0x18);
