#pragma once

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimRenderDataRef;
class CStateManager;
class CTransform4f;
class ISkinnedModelSurfaceDataMPT;

// Where the rain splashes on a model. Remastered keeps the splashes up to date, but draws none.
class CRainSplashGenMP1 {
public:
  // The names of the fields are guesses.
  class CSplash {
  public:
    CSplash();

    void Reset(const CVector3f& pos, const CVector3f& normal);
    void Update(float dt, CStateManager& mgr);
    bool IsActive() const;

  private:
    CVector3f mPos;
    CVector3f mNormal;
    float mTime;
    float mSpeed;
    bool mActive : 1;
  };
  CHECK_SIZEOF(CSplash, 0x24);

  CRainSplashGenMP1(const CVector3f& scale, int maxSplashes, int genRate, float minZ, float alpha);

  void Update(float dt, CStateManager& mgr);
  void GeneratePoints(rstl::ncrc_ptr< ISkinnedModelSurfaceDataMPT >& surface, const CTransform4f& xf,
                      const CAnimRenderDataRef& renderData);
  void Render(const CStateManager& mgr, const CTransform4f& xf) const;

  inline bool IsRaining() const { return mRaining; }

private:
  void UpdateSplashList(float dt, CStateManager& mgr, int start, int end);
  void UpdateSplashes(float magnitude, float dt, CStateManager& mgr);
  void AddSplash(const CVector3f& pos, const CVector3f& normal);

  rstl::vector< CSplash > mSplashes;
  CRandom16 mRandom;
  CVector3f mScale;
  float mGenerateTimer;
  float mGenerateInterval;
  float mDt;
  float mMinZ;
  float mAlpha;
  int mCurPoint;
  int mQueueTail;
  int mQueueHead;
  int mQueueSize;
  int mGenRate;
  bool x48_0_ : 1;
  bool mRaining : 1;

  friend struct SRainSplashGenLayout;
};
CHECK_SIZEOF(CRainSplashGenMP1, 0x50);

struct SRainSplashGenLayout {
  CHECK_OFFSETOF(CRainSplashGenMP1, mRandom, 0x10);
  CHECK_OFFSETOF(CRainSplashGenMP1, mGenerateTimer, 0x20);
  CHECK_OFFSETOF(CRainSplashGenMP1, mQueueTail, 0x38);
};
