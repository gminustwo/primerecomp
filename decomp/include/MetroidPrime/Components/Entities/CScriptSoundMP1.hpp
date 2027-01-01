#pragma once

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CScriptSoundMP1 : public CEntityMP1 {
public:
  CScriptSoundMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CObjectId& sound, float maxDistance,
                  float distanceCompensation, float startDelay, int minVolume, int volume, int x, int priority,
                  int pan, int y, bool looped, bool nonEmitter, bool autoStart, bool occlusionTest, bool acoustics,
                  bool worldSound, bool allowDuplicates, int pitch, NAudioManager::EBooleanOverride a,
                  NAudioManager::EBooleanOverride b, bool c);
  ~CScriptSoundMP1() override;

private:
  char x20_[0x260];
};
CHECK_SIZEOF(CScriptSoundMP1, 0x280);
