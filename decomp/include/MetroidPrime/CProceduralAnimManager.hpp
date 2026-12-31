#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "types.h"

class CChar;
class CProceduralAnimationInfo;
class CTransform4f;

// Moves a character to an offset from its entity and back again. The names of the fields are guesses.
class CProceduralAnimManager {
public:
  CProceduralAnimManager();

  void Update(const CTransform4f& xf, CChar& character, const CProceduralAnimationInfo& info, float dt);

private:
  enum EState { kS_Idle, kS_Active };

  CVector3f mOffset;
  EState mState;
  float mReturnSpeed;
};
CHECK_SIZEOF(CProceduralAnimManager, 0x14);
