#pragma once

#include "MetroidPrime/ScriptLoader/SLdrPathOffset.hpp"
#include "types.h"

class CGameCamera;
class CPathControlGOC;
class CStateManager;
class ICameraTargetGOC;
struct SCameraState;

// What the behaviors that follow a path have in common.
namespace NPathBehavior {

// What says how far along the path it is. The names are guesses.
enum EPositionMethod { kPM_Target, kPM_Timer, kPM_Camera = 3 };

// Ahead of the place on the path, or behind it.
class CPathOffset {
public:
  enum EMethod { kM_None, kM_Distance, kM_Speed, kM_Direction }; // the names are guesses

  CPathOffset(const SLdrPathOffset& data);

  void Reset();
  void Update(const ICameraTargetGOC* target, float dt, float position, float lastPosition,
              bool forward);

  // The game inlines these; the names are guesses.
  inline EMethod GetMethod() const { return EMethod(mData.mPathOffsetMethod); }
  inline float GetOffset() const { return mData.mSpline.EvaluateAt(mTime, nullptr); }

private:
  SLdrPathOffset mData;
  float mTime; // on its curve
};
CHECK_SIZEOF(CPathOffset, 0x48);

// The part that is done, from 0 to 1, and what the whole is long.
void get_compare_percentage(const CStateManager& mgr, const CGameCamera& camera,
                            const SCameraState& state, const CPathControlGOC* path,
                            const ICameraTargetGOC* target, EPositionMethod method,
                            float lastPercentage, float unused, float dt, float& percentage,
                            float& range);

} // namespace NPathBehavior
