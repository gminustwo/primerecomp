#include "MetroidPrime/Components/CSimpleSoundGOC.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrSimpleSound.hpp"

COMPONENT_CASTS_SOURCE(CSimpleSoundGOC, 0xb6ec1a51)

CSimpleSoundGOC::CSimpleSoundGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

COMPONENT_TYPE_SOURCE(CSimpleSoundGOC, 0xb6ec1a51)

COMPONENT_INTERFACE_SOURCE(CSimpleSoundGOC, 0xb6ec1a51)

void CSimpleSoundGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  }
}

static inline float EvaluateClamped(const CMayaSpline& spline, float time) {
  const float minTime = spline.GetMinTime();
  const float maxTime = spline.GetMaxTime();
  return spline.EvaluateAt(CMath::Clamp(minTime, time, maxTime), nullptr);
}

CSimpleSoundGOC::~CSimpleSoundGOC() {}

void CSimpleSoundGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) { Stop(); }

void CSimpleSoundGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mSound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(
      *gpResourceStore, Properties< SLdrSimpleSound >().mTunableSoundData.x0_, EntityGOC()->GetAreaAssetId());
}

void CSimpleSoundGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    Stop();
  }
}

void CSimpleSoundGOC::Stop() {
  if (mHandle.IsValid() && mHandle.IsPlaying()) {
    mHandle.Stop();
  }
}

bool CSimpleSoundGOC::IsValid() const { return mSound.valid(); }

bool CSimpleSoundGOC::IsAmbient() const { return Properties< SLdrSimpleSound >().mTunableSoundData.xb8_; }

void CSimpleSoundGOC::Play(const CVector3f& position) {
  if (!mSound.valid() || (mHandle.IsValid() && mHandle.IsPlaying())) {
    return;
  }
  NAudioManager::SSoundParameters parms;
  parms.mAreaAssetId = EntityGOC()->GetAreaAssetId();
  parms.mOwnerId = GetEntityUniqueId().GetRaw();
  if (!IsAmbient()) {
    parms.mRoutingMode = NAudioManager::kRM_Unknown4;
    parms.mTransform = CTransform4f::Translate(position);
    parms.x40_ = EntityGOC()->Placement().mScale.Magnitude();
  }
  mHandle = (*mSound)->Play(parms);
}

void CSimpleSoundGOC::SetSplineTime(float time) {
  if (!mHandle.IsValid() || !mHandle.IsPlaying()) {
    return;
  }
  const SLdrTunableSoundData& data = Properties< SLdrSimpleSound >().mTunableSoundData;
  const int cutoff = int(EvaluateClamped(data.x10_, time));
  mHandle.SetVoiceFilter(cutoff != -1 ? NAxal::SFilterSettings(NAxal::kFT_LowPassOnePole, cutoff, 0.f, 0.f)
                                      : NAxal::SFilterSettings());
  mHandle.SetPitchBend(EvaluateClamped(data.x48_, time));
  mHandle.SetVolume(CMath::Clamp(-1.f, EvaluateClamped(data.x80_, time), 1.f));
}

void CSimpleSoundGOC::SetVolume(float volume) {
  if (mHandle.IsValid()) {
    mHandle.SetVolume(volume);
  }
}

void CSimpleSoundGOC::SetPitchBend(float bend) {
  if (mHandle.IsValid()) {
    mHandle.SetPitchBend(bend);
  }
}

void CSimpleSoundGOC::SetVoiceFilter(const NAxal::SFilterSettings& filter) {
  if (mHandle.IsValid()) {
    mHandle.SetVoiceFilter(filter);
  }
}

void CSimpleSoundGOC::SetTranslationAndFrameDelta(const CVector3f& translation, const CVector3f& delta, float dt) {
  if (mHandle.IsValid() && !IsAmbient()) {
    mHandle.SetTransformAndFrameDelta(CTransform4f::Translate(translation), delta, dt);
  }
}

COMPONENT_CONSTRUCT(CSimpleSoundGOC)
COMPONENT_SIZE(CSimpleSoundGOC)
