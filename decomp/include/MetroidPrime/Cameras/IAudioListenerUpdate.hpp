#pragma once

#include "types.h"

class CStateManager;
class CTransform4f;

// Where the sound is heard from.
class IAudioListenerUpdate {
public:
  IAudioListenerUpdate();
  virtual ~IAudioListenerUpdate();
  virtual const CTransform4f& Update(CStateManager& mgr) = 0;
  virtual const CTransform4f& GetAudioListenerTransform() const = 0;
};
