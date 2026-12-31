#include "MetroidPrime/CFluidPlaneManagerMP1.hpp"

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/Components/CExplosionMP1GOC.hpp"
#include "MetroidPrime/NMP1AudioUtils.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptWaterMP1.hpp"
#include "MetroidPrime/TCastTo.hpp"
#include "rstl/algorithm.hpp"

CFluidPlaneManagerMP1::CFluidProfile CFluidPlaneManagerMP1::sProfile;
uchar CFluidPlaneManagerMP1::sRippleAmpTable[64][64];
uchar CFluidPlaneManagerMP1::sRippleAmpMinDist[64];
uchar CFluidPlaneManagerMP1::sRippleAmpMaxDist[64];
const float CFluidPlaneManagerMP1::kOldestTime = 9999.f;

void CFluidPlaneManagerMP1::CFluidProfile::Clear() {
  x10_ = 0.f;
  xc_ = 0.f;
  x8_ = 0.f;
  x4_ = 0.f;
  x0_ = 0.f;
}

CFluidPlaneManagerMP1::CFluidPlaneManagerMP1()
: mRippleManager(20, 0.5f), mUVTime(0.f), x128_(false), x129_(false) {
  sProfile.Clear();
  for (CSplashRecord& splash : mSplashes) {
    splash.SetTime(kOldestTime);
  }
  RippleAmpTabulate();
}

// How high the wave is at a distance from the middle, at a part of its time.
static inline float ComputeRippleAmplitude(float distance, float time) {
  const float width = (1.f - time) * 0.25f + 0.1f;
  float min = time - width * 0.f;
  float max = width * 1.25f + time;
  if (min < 0.f) {
    min = 0.f;
  } else if (max > 1.f) {
    max = 1.f;
  }
  if (distance >= min && distance <= max) {
    const float t = (distance - min) / (max - min);
    if (t < 0.4f) {
      return t * 2.5f;
    }
    if (t > 0.75f) {
      return (1.f - t) * 4.f;
    }
    return 1.f;
  }
  return 0.f;
}

void CFluidPlaneManagerMP1::RippleAmpTabulate() {
  float distance = 0.f;
  for (int i = 0; i < 64; ++i) {
    float time = 0.f;
    float min = 1.f;
    float max = 0.f;
    for (int j = 0; j < 64; ++j) {
      const float amplitude = ComputeRippleAmplitude(distance, time);
      const float falloff = (1.f - time) * (1.f - time);
      const uchar value = int(falloff * amplitude * 255.f);
      sRippleAmpTable[i][j] = value;
      if (value != 0 && time < min) {
        min = time;
      }
      if (value != 0 && time > max) {
        max = time;
      }
      time += 1.f / 63.f;
    }
    sRippleAmpMinDist[i] = rstl::max_val(0, int(uchar(int(min * 255.f))) - 1);
    sRippleAmpMaxDist[i] = rstl::min_val(255, int(uchar(int(max * 255.f))) + 1);
    distance += 1.f / 63.f;
  }
}

void CFluidPlaneManagerMP1::Update(float dt) {
  mUVTime += dt;
  mRippleManager.Update(dt);
  for (auto it = mSplashes.begin(); it != mSplashes.end(); ++it) {
    it->SetTime(it->GetTime() + dt);
    if (it->GetTime() > kOldestTime) {
      it->SetTime(kOldestTime);
    }
  }
}

void CFluidPlaneManagerMP1::StartFrame(bool x) const {
  x129_ = x;
  sProfile.Clear();
}

void CFluidPlaneManagerMP1::EndFrame() const { x129_ = false; }

float CFluidPlaneManagerMP1::GetLastSplashDeltaTime(TUniqueId id) const {
  float time = kOldestTime;
  for (auto it = mSplashes.begin(); it != mSplashes.end(); ++it) {
    if (id == it->GetUniqueId() && time > it->GetTime()) {
      time = it->GetTime();
    }
  }
  return time;
}

float CFluidPlaneManagerMP1::GetLastRippleDeltaTime(TUniqueId id) const {
  return mRippleManager.GetLastRippleDeltaTime(id);
}

void CFluidPlaneManagerMP1::CreateSplash(TUniqueId id, CStateManager& mgr,
                                         const CScriptWaterMP1& water, const CVector3f& pos,
                                         float scale, bool sound, bool effect) {
  if (!water.IsPointInsideCoverage(pos)) {
    return;
  }
  CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  // One that is still in another water makes none here.
  if (const CActorMP1* actor = TCastToConstPtr< CActorMP1 >(logic.GetObjectById(id))) {
    if (actor->InFluidId() != kInvalidUniqueId && actor->InFluidId() != water.GetUniqueId() &&
        water.GetUniqueId() != kInvalidUniqueId) {
      return;
    }
  }
  float oldestTime = 0.f;
  CSplashRecord* oldest = nullptr;
  for (auto it = mSplashes.begin(); it != mSplashes.end(); ++it) {
    if (it->GetTime() > oldestTime) {
      oldestTime = it->GetTime();
      oldest = &*it;
    }
  }
  if (oldest != nullptr) {
    *oldest = CSplashRecord(id);
  } else {
    mSplashes.push_back(CSplashRecord(id));
  }
  const float splashScale = water.GetSplashEffectScale(scale);
  const CTransform4f xf(CMatrix3f::skIdentity, pos);
  if (effect && water.GetSplashEffect(scale).valid()) {
    CExplosionMP1GOC::CreateExplosionGameObject(
        mgr, *water.GetSplashEffect(scale), *logic.GetPlayer()->GetOwnerGOC()->EntityGOC()->GetArea(),
        rstl::string_l("Splash"), xf, 1, CVector3f(splashScale, splashScale, splashScale),
        water.GetSplashColor());
  }
  if (sound) {
    NMP1AudioUtils::CSfxManager::AddEmitter(water.GetSplashSound(scale), *water.GetOwnerGOC(), xf,
                                            CVector3f(0.f, 0.f, 1.f), true, false, 0x7f, 0);
  }
}

uint CFluidPlaneManagerMP1::GetFreqTableIndex(float scale) { return 0; }
