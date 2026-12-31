#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Cameras/IAudioListenerUpdate.hpp"

class CDefaultAudioListenerUpdate : public IAudioListenerUpdate {
public:
  CDefaultAudioListenerUpdate();
  ~CDefaultAudioListenerUpdate() override;
  const CTransform4f& Update(CStateManager& mgr) override;
  const CTransform4f& GetAudioListenerTransform() const override;

private:
  CTransform4f mTransform;
};
CHECK_SIZEOF(CDefaultAudioListenerUpdate, 0x38);
