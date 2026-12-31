#pragma once

#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/Cameras/IAudioListenerUpdate.hpp"
#include "types.h"

class CAudioListenerUpdateMP1 : public IAudioListenerUpdate {
public:
  CAudioListenerUpdateMP1();
  ~CAudioListenerUpdateMP1() override;
  const CTransform4f& Update(CStateManager& mgr) override;
  const CTransform4f& GetAudioListenerTransform() const override;

private:
  CTransform4f mTransform;
};
CHECK_SIZEOF(CAudioListenerUpdateMP1, 0x38);
