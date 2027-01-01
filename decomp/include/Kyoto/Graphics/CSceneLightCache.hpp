#pragma once

#include "Kyoto/Graphics/AmbientLighting.hpp"
#include "Kyoto/Graphics/CLight.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CLightSceneNode;

// All the lights that are on in a scene, sorted by what they are. The names of the fields are guesses.
class CSceneLightCache {
public:
  // How far a light reaches along x; everywhere if there is no end to it.
  struct SLightRange {
    float mMin;
    float mMax;
  };

  struct SLightNodeInfo {
    SLightNodeInfo();

    rstl::vector< rstl::rc_ptr< CLightSceneNode > > mLights;
    rstl::vector< SLightRange > mRanges; // one for each of them
  };
  CHECK_SIZEOF(SLightNodeInfo, 0x20);

  struct SAmbientInfo {
    SAmbientInfo();

    CColor4f mColor;
    CColor4f mNotBaked; // the part of it that wasn't worked out beforehand
    bool mAny;
  };
  CHECK_SIZEOF(SAmbientInfo, 0x24);

  class CLightingSetCache {
  public:
    CLightingSetCache();
    ~CLightingSetCache();

    void Clear(bool all); // or only the lights that aren't static
    void Add(const rstl::rc_ptr< CLightSceneNode >& light);
    void Finalize(bool all);
    CColor4f GetAmbientBaked() const;

    // The names are guesses.
    inline const rstl::vector< rstl::rc_ptr< CLightSceneNode > >& GetLights() const { return mLights; }
    inline const rstl::vector< rstl::rc_ptr< CLightSceneNode > >& GetDynamicLights() const { return mDynamic.mLights; }
    inline const SAmbientInfo& GetAmbient() const { return mAmbient; }

  protected:
    void ClearLightInfo(SLightNodeInfo& info);
    void AddAmbient(SAmbientInfo& info, const CLightSceneNode& light);
    void FinalizeLightInfo(SLightNodeInfo& info);

    rstl::vector< rstl::rc_ptr< CLightSceneNode > > mLights; // all of them, the static ones first
    SLightNodeInfo mStatic;
    SLightNodeInfo mStaticBaked;
    SLightNodeInfo mDynamic;
    SLightNodeInfo mDynamicBaked;
    SAmbientInfo mStaticAmbient;
    SAmbientInfo mDynamicAmbient;
    SAmbientInfo mAmbient; // both together
  };
  CHECK_SIZEOF(CLightingSetCache, 0x100);

  CSceneLightCache();
  ~CSceneLightCache();

  static const bool SortLightArray(const rstl::rc_ptr< CLightSceneNode >& a, const rstl::rc_ptr< CLightSceneNode >& b);

  void Clear(bool all);
  void Add(const rstl::rc_ptr< CLightSceneNode >& light);
  void Finalize(bool all);
  rstl::rc_ptr< CLightSceneNode > GetFirstLightByType(ELightType type) const;
  bool IsFullBright() const;

  // The names are guesses.
  inline const CLightingSetCache& GetLightingSet() const { return mLightingSet; }
  inline const NAmbientLighting::CAmbientSource& GetAmbientSource() const { return mAmbientSource; }
  inline NAmbientLighting::CAmbientSource& AmbientSource() { return mAmbientSource; }
  inline bool IsPureBlack() const { return mPureBlack; }
  inline void SetFullBright(bool on) { mFullBright = on; }
  inline void SetPureBlack(bool on) { mPureBlack = on; }
  inline void SetBakedLighting(bool on) { mBakedLighting = on; }
  inline void SetHasBakedLightingData(bool has) { x103_ = has; } // the name is a guess

private:
  CLightingSetCache mLightingSet;
  bool mFullBright;
  bool mPureBlack;
  bool mBakedLighting;
  bool x103_;
  NAmbientLighting::CAmbientSource mAmbientSource;
};
CHECK_SIZEOF(CSceneLightCache, 0x168);
