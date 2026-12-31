#include "Kyoto/Particles/CAudioEventInstanceData.hpp"

#include "Kyoto/Audio/CAudioSoundEffect.hpp"
#include "Kyoto/CObjectId.hpp"

CAudioEventInstanceData::CAudioEventInstanceData(const TLockedToken< CAudioSoundEffect >& sound,
                                                 const CObjectId& area, uint owner) {
  NAudioManager::SSoundParameters parms;
  parms.mAreaAssetId = area;
  parms.mOwnerId = owner;
  mSound = sound->Play(parms);
}

CAudioEventInstanceData::~CAudioEventInstanceData() { StopSound(); }

void CAudioEventInstanceData::StopSound() {
  if (mSound.IsPlaying()) {
    mSound.Stop();
    mSound.SetNull();
  }
}
