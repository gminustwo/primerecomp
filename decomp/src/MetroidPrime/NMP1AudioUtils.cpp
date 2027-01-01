#include "MetroidPrime/NMP1AudioUtils.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/Audio/NAxal.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/TOptionalToken.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameObjectComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"

const CDataEnumValue NMP1AudioUtils::kUserFactor_UnderWater(0u);
const CDataEnumValue NMP1AudioUtils::kUserFactor_Rain(1u);
const uchar NMP1AudioUtils::CAudioSys::kMaxVolume = 127;

namespace NMP1AudioUtils {

CSfxManager::ESfxChannels CSfxManager::mCurrentChannel = CSfxManager::kSC_Game;
CSfxManager::CSfxChannel CSfxManager::mChannels[6];
bool CSfxManager::mDoUpdate;

typedef rstl::optional_object< TLockedToken< CAudioSoundEffect > > TOptionalSound;

float ConvertVolume(uchar volume) { return NAxal::ConvertMIDICCToScale(volume); }

void CScriptRoomAcoustics_EnableAuxCallbacks() {}

void CScriptRoomAcoustics_DisableAuxCallbacks() {}

// Looped sounds are played only for those who ask for one: nobody else stops them.
static inline bool CanPlay(const TOptionalSound& sound, bool looped) {
  return sound.valid() && (!(*sound)->IsLooped() || looped);
}

static inline float ConvertClampedVolume(short volume) {
  return ConvertVolume(uchar(CMath::Clamp< short >(0, volume, 0xff)));
}

// From 0 to 127, 64 being the middle, to -1 to 1.
static inline float ConvertPan(short pan) {
  const uchar clamped = uchar(CMath::Clamp< short >(0, pan, 0x7f));
  if (clamped == 0) {
    return -1.f;
  }
  if (clamped == 0x7f) {
    return 1.f;
  }
  if (clamped == 0x40) {
    return 0.f;
  }
  return float(clamped - 0x40) * (1.f / 64.f);
}

uint CSfxManager::GetEmitterId(const CGameObjectComponent& component) {
  return component.GetEntityUniqueId().GetRaw();
}

CAudioHandle CSfxManager::AddEmitter(C3DEmitterParmData& parms, bool acoustics, bool looped, short priority,
                                     int area) {
  const TOptionalSound sound =
      TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, parms.mSfxId, parms.mAreaAssetId);
  return AddEmitter(sound, parms, false, looped, priority, area);
}

CAudioHandle CSfxManager::AddEmitter(const TOptionalSound& sound, C3DEmitterParmData& parms, bool acoustics,
                                     bool looped, short priority, int area) {
  if (!CanPlay(sound, looped)) {
    return CAudioHandle::NullHandle();
  }
  NAudioManager::SSoundParameters parameters;
  parameters.mAreaAssetId = parms.mAreaAssetId;
  parameters.mOwnerId = parms.mEntityId.GetRaw();
  parameters.mRoutingMode = NAudioManager::kRM_Unknown4;
  parameters.mTransform = parms.mTransform;
  CAudioHandle handle = (*sound)->Play(parameters);
  if (!handle.IsValid()) {
    return CAudioHandle::NullHandle();
  }
  handle.SetTransformAndVelocity(parms.mTransform, parms.mVelocity);
  if (parms.mMaxDist > 0.f) {
    if (parms.mFallOff > 0.f) {
      handle.Set3DMinMaxDistance(0.f, parms.mMaxDist, parms.mFallOff * -0.2f);
    } else {
      handle.Set3DMinMaxDistance(0.f, parms.mMaxDist);
    }
  }
  if (parms.mMaxVol != 0x7f) {
    handle.SetVolume(ConvertVolume(parms.mMaxVol));
  }
  return handle;
}

CAudioHandle CSfxManager::AddEmitter(CObjectId id, const CGameObjectComponent& component, const CTransform4f& xf,
                                     const CVector3f& velocity, bool acoustics, bool looped, short priority,
                                     int area) {
  return AddEmitter(id, component, component.GetEntityUniqueId(), xf, velocity, false, looped, priority, area);
}

CAudioHandle CSfxManager::AddEmitter(CObjectId id, const CGameObjectComponent& component, TUniqueId emitter,
                                     const CTransform4f& xf, const CVector3f& velocity, bool acoustics,
                                     bool looped, short priority, int area) {
  const CObjectId& areaId = component.EntityGOC()->GetAreaAssetId();
  const TOptionalSound sound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, id, areaId);
  if (!CanPlay(sound, looped)) {
    return CAudioHandle::NullHandle();
  }
  NAudioManager::SSoundParameters parameters;
  parameters.mAreaAssetId = areaId;
  parameters.mOwnerId = emitter.GetRaw();
  parameters.mRoutingMode = NAudioManager::kRM_Unknown4;
  parameters.mTransform = xf;
  CAudioHandle handle = (*sound)->Play(parameters);
  if (!handle.IsValid()) {
    return CAudioHandle::NullHandle();
  }
  handle.SetTransformAndVelocity(parameters.mTransform, velocity);
  return handle;
}

CAudioHandle CSfxManager::AddEmitter(CObjectId id, const CGameObjectComponent& component, const CTransform4f& xf,
                                     const CVector3f& velocity, uchar vol, bool acoustics, bool looped,
                                     short priority, int area) {
  return AddEmitter(id, component, component.GetEntityUniqueId(), xf, velocity, vol, false, looped, priority, area);
}

CAudioHandle CSfxManager::AddEmitter(CObjectId id, const CGameObjectComponent& component, TUniqueId emitter,
                                     const CTransform4f& xf, const CVector3f& velocity, uchar vol, bool acoustics,
                                     bool looped, short priority, int area) {
  const CObjectId& areaId = component.EntityGOC()->GetAreaAssetId();
  const TOptionalSound sound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, id, areaId);
  if (!CanPlay(sound, looped)) {
    return CAudioHandle::NullHandle();
  }
  NAudioManager::SSoundParameters parameters;
  parameters.mAreaAssetId = areaId;
  parameters.mOwnerId = emitter.GetRaw();
  parameters.mRoutingMode = NAudioManager::kRM_Unknown4;
  parameters.mTransform = xf;
  parameters.x24_ = ConvertVolume(vol);
  CAudioHandle handle = (*sound)->Play(parameters);
  if (!handle.IsValid()) {
    return CAudioHandle::NullHandle();
  }
  handle.SetTransformAndVelocity(parameters.mTransform, velocity);
  return handle;
}

CAudioHandle CSfxManager::AddEmitter(CObjectId id, const CTransform4f& xf, uchar vol, bool acoustics, bool looped) {
  const TOptionalSound sound =
      TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, id, CObjectId::Invalid());
  if (!CanPlay(sound, looped)) {
    return CAudioHandle::NullHandle();
  }
  NAudioManager::SSoundParameters parameters;
  parameters.mRoutingMode = NAudioManager::kRM_Unknown4;
  parameters.mTransform = xf;
  parameters.x24_ = ConvertVolume(vol);
  CAudioHandle handle = (*sound)->Play(parameters);
  if (!handle.IsValid()) {
    return CAudioHandle::NullHandle();
  }
  handle.SetTransform(parameters.mTransform);
  return handle;
}

CAudioHandle CSfxManager::SfxStart(const CObjectId& id, short vol, short pan, bool acoustics, short priority,
                                   bool looped, int area) {
  const TOptionalSound sound =
      TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, id, CObjectId::Invalid());
  if (!CanPlay(sound, looped)) {
    return CAudioHandle::NullHandle();
  }
  NAudioManager::SSoundParameters parameters;
  parameters.x24_ = ConvertClampedVolume(vol);
  parameters.x30_ = ConvertPan(pan);
  parameters.mRoutingMode = acoustics ? NAudioManager::kRM_Unknown2 : NAudioManager::kRM_Unknown0;
  const CAudioHandle handle = (*sound)->Play(parameters);
  return handle.IsValid() ? handle : CAudioHandle::NullHandle();
}

CAudioHandle CSfxManager::SfxStart(const CObjectId& id, const CObjectId& areaId, TUniqueId owner, short vol,
                                   short pan, bool acoustics, short priority, bool looped, int area) {
  const TOptionalSound sound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, id, areaId);
  if (!CanPlay(sound, looped)) {
    return CAudioHandle::NullHandle();
  }
  NAudioManager::SSoundParameters parameters;
  parameters.mAreaAssetId = areaId;
  parameters.mOwnerId = owner != TUniqueId(uint(-1)) ? owner.GetRaw() : 0;
  parameters.x24_ = ConvertClampedVolume(vol);
  parameters.x30_ = ConvertPan(pan);
  parameters.mRoutingMode = acoustics ? NAudioManager::kRM_Unknown2 : NAudioManager::kRM_Unknown0;
  const CAudioHandle handle = (*sound)->Play(parameters);
  return handle.IsValid() ? handle : CAudioHandle::NullHandle();
}

CAudioHandle CSfxManager::SfxStart(const CObjectId& id, const CGameObjectComponent& component, short vol, short pan,
                                   bool acoustics, short priority, bool looped, int area) {
  return SfxStart(id, component, component.EntityGOC()->GetAreaAssetId(), vol, pan, acoustics, priority, looped,
                  area);
}

CAudioHandle CSfxManager::SfxStart(const CObjectId& id, const CGameObjectComponent& component,
                                   const CObjectId& owner, short vol, short pan, bool acoustics, short priority,
                                   bool looped, int area) {
  const TOptionalSound sound = TOptionalToken< CAudioSoundEffect >::GetObjLocked(*gpResourceStore, id, owner);
  if (!CanPlay(sound, looped)) {
    return CAudioHandle::NullHandle();
  }
  NAudioManager::SSoundParameters parameters;
  parameters.mAreaAssetId = owner;
  parameters.mOwnerId = component.GetEntityUniqueId().GetRaw();
  parameters.x24_ = ConvertClampedVolume(vol);
  parameters.x30_ = ConvertPan(pan);
  parameters.mRoutingMode = acoustics ? NAudioManager::kRM_Unknown2 : NAudioManager::kRM_Unknown0;
  parameters.mTransform = component.EntityGOC()->Placement().mTransform;
  const CAudioHandle handle = (*sound)->Play(parameters);
  return handle.IsValid() ? handle : CAudioHandle::NullHandle();
}

void CSfxManager::SetActiveAreas(const rstl::reserved_vector< TAreaId, 10 >& areas) {
  const CSfxChannel& channel = mChannels[mCurrentChannel];
  for (short i = 0; i < channel.mSounds.size(); ++i) {
    if (channel.mSounds[i] != nullptr) {
      if (kInvalidAreaUniqueId.Value() == 0) {
        continue;
      }
      mDoUpdate = true;
    }
  }
}

void CSfxManager::SetChannel(ESfxChannels channel) {}

static NAudioManager::EGameState GetGameState(CSfxManager::ESfxChannels channel) {
  switch (channel) {
  case CSfxManager::kSC_Game:
    return NAudioManager::kGS_Playing;
  case CSfxManager::kSC_PauseScreen:
  case CSfxManager::kSC_Paused:
    return NAudioManager::kGS_Paused;
  default:
    return NAudioManager::kGS_Unknown1;
  }
}

void CSfxManager::KillAll(ESfxChannels channel) { CAudioManager::StopAllSounds(GetGameState(channel)); }

} // namespace NMP1AudioUtils
