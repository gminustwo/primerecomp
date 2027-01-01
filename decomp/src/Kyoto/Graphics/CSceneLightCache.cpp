#include "Kyoto/Graphics/CSceneLightCache.hpp"

#include "Kyoto/Graphics/CLightSceneNode.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

#include <float.h>

static constexpr CColor4f skBlack(0.0f, 0.0f, 0.0f, 1.0f);

static inline bool is_black(const CColor4f& color) {
  return color.GetRed() == skBlack.GetRed() && color.GetGreen() == skBlack.GetGreen() &&
         color.GetBlue() == skBlack.GetBlue() && color.GetAlpha() == skBlack.GetAlpha();
}

CSceneLightCache::SLightNodeInfo::SLightNodeInfo() {}

CSceneLightCache::SAmbientInfo::SAmbientInfo()
: mColor(skBlack), mNotBaked(skBlack), mAny(false) {}

const bool CSceneLightCache::SortLightArray(const rstl::rc_ptr< CLightSceneNode >& a,
                                            const rstl::rc_ptr< CLightSceneNode >& b) {
  return a->IsStatic() && !b->IsStatic();
}

CSceneLightCache::CLightingSetCache::CLightingSetCache() {}

CSceneLightCache::CLightingSetCache::~CLightingSetCache() {}

void CSceneLightCache::CLightingSetCache::Clear(bool all) {
  if (all) {
    mLights.clear();
    ClearLightInfo(mStatic);
    ClearLightInfo(mStaticBaked);
    mStaticAmbient = SAmbientInfo();
  } else {
    mLights.resize(mStatic.mLights.size() + mStaticBaked.mLights.size());
  }
  ClearLightInfo(mDynamic);
  ClearLightInfo(mDynamicBaked);
  mDynamicAmbient = SAmbientInfo();
  mAmbient = SAmbientInfo();
}

void CSceneLightCache::CLightingSetCache::ClearLightInfo(SLightNodeInfo& info) {
  info.mLights.clear();
  info.mRanges.clear();
}

void CSceneLightCache::CLightingSetCache::Add(const rstl::rc_ptr< CLightSceneNode >& light) {
  const bool baked = light->IsBaked();
  const bool isStatic = light->IsStatic();
  if (light->GetLight().GetType() == kLT_Ambient) {
    AddAmbient(isStatic ? mStaticAmbient : mDynamicAmbient, *light);
    return;
  }
  rstl::reserve_by_doubling(mLights, mLights.size() + 1, 1);
  mLights.push_back(light);
  SLightNodeInfo& info = isStatic ? (baked ? mStaticBaked : mStatic) : (baked ? mDynamicBaked : mDynamic);
  rstl::reserve_by_doubling(info.mLights, info.mLights.size() + 1, 1);
  info.mLights.push_back(light);
}

void CSceneLightCache::CLightingSetCache::AddAmbient(SAmbientInfo& info, const CLightSceneNode& light) {
  if (!light.IsBaked()) {
    info.mNotBaked = CColor4f::Add(info.mNotBaked, light.GetLight().GetScaledColor());
  }
  info.mColor = CColor4f::Add(info.mColor, light.GetLight().GetScaledColor());
  info.mAny = true;
}

void CSceneLightCache::CLightingSetCache::Finalize(bool all) {
  if (all) {
    rstl::sort(mLights.begin(), mLights.end(), SortLightArray);
    FinalizeLightInfo(mStatic);
    FinalizeLightInfo(mStaticBaked);
  }
  FinalizeLightInfo(mDynamic);
  FinalizeLightInfo(mDynamicBaked);
  mAmbient.mColor = CColor4f::AddRGB(mStaticAmbient.mColor, mDynamicAmbient.mColor, 1.0f);
  mAmbient.mNotBaked = CColor4f::AddRGB(mStaticAmbient.mNotBaked, mDynamicAmbient.mNotBaked, 1.0f);
  mAmbient.mAny = mStaticAmbient.mAny || mDynamicAmbient.mAny;
}

void CSceneLightCache::CLightingSetCache::FinalizeLightInfo(SLightNodeInfo& info) {
  if (info.mLights.empty()) {
    return;
  }
  info.mRanges.resize_uninitialized(info.mLights.size());
  for (int i = 0; i < info.mLights.size(); ++i) {
    const CLight& light = info.mLights[i]->GetLight();
    if (light.GetType() == kLT_Ambient || light.GetType() == kLT_Directional ||
        light.GetDistanceAttn().mType == kLDA_None) {
      info.mRanges[i].mMin = -FLT_MAX;
      info.mRanges[i].mMax = FLT_MAX;
    } else {
      info.mRanges[i].mMin = light.GetInfluenceBounds().GetMinPoint().GetX();
      info.mRanges[i].mMax = light.GetInfluenceBounds().GetMaxPoint().GetX();
    }
  }
}

CColor4f CSceneLightCache::CLightingSetCache::GetAmbientBaked() const {
  return CColor4f(mAmbient.mColor.GetRed() - mAmbient.mNotBaked.GetRed(),
                  mAmbient.mColor.GetGreen() - mAmbient.mNotBaked.GetGreen(),
                  mAmbient.mColor.GetBlue() - mAmbient.mNotBaked.GetBlue(), 1.0f);
}

CSceneLightCache::CSceneLightCache()
: mFullBright(false)
, mPureBlack(false)
, mBakedLighting(true)
, x103_(false)
, mAmbientSource(NAmbientLighting::CAmbientSource::Black()) {}

CSceneLightCache::~CSceneLightCache() {}

void CSceneLightCache::Clear(bool all) {
  mLightingSet.Clear(all);
  mAmbientSource = NAmbientLighting::CAmbientSource::Black();
}

void CSceneLightCache::Add(const rstl::rc_ptr< CLightSceneNode >& light) {
  if (light->IsFill()) {
    mAmbientSource.SetFill(
        NAmbientLighting::SFillAmbientData(light->GetLight().GetDirection(), light->GetLight().GetScaledColor()));
    return;
  }
  mLightingSet.Add(light);
}

void CSceneLightCache::Finalize(bool all) { mLightingSet.Finalize(all); }

rstl::rc_ptr< CLightSceneNode > CSceneLightCache::GetFirstLightByType(ELightType type) const {
  const rstl::vector< rstl::rc_ptr< CLightSceneNode > >& lights = mLightingSet.GetLights();
  for (rstl::vector< rstl::rc_ptr< CLightSceneNode > >::const_iterator it = lights.begin(); it != lights.end(); ++it) {
    if ((*it)->GetLight().GetType() == type) {
      return *it;
    }
  }
  return rstl::rc_ptr< CLightSceneNode >();
}

bool CSceneLightCache::IsFullBright() const {
  if (mFullBright) {
    return true;
  }
  if (!mAmbientSource.IsBlack() || !is_black(mLightingSet.GetAmbient().mColor) ||
      !mLightingSet.GetLights().empty()) {
    return false;
  }
  return !x103_ || !mBakedLighting;
}
