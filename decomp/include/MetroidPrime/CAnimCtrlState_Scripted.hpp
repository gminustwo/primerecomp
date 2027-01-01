#pragma once

#include "Kyoto/Animation/CAnimPlaybackParms.hpp"
#include "MetroidPrime/NAnimationController.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CAnimationController;
class CStateManager;
enum EFSMStateMsg : int;

// The part of an animation controller that plays what scripts ask for. The names of the fields are guesses.
class CAnimCtrlState_Scripted {
public:
  class CScriptedData {
  public:
    CScriptedData(const CAnimPlaybackParms& parms, NAnimationController::ELoopAnimation loop, float duration);

    CAnimPlaybackParms mParms;
    float mDuration; // when it loops; 0 for until the loop is broken
    bool mLoop;
  };
  CHECK_SIZEOF(CScriptedData, 0x34);

  CAnimCtrlState_Scripted();

  void Reset();
  void Update(CStateManager& mgr, CAnimationController& controller, EFSMStateMsg msg, float dt);
  void PlayScripted(CAnimationController& controller, const CScriptedData& data);
  bool IsOver(const CAnimationController& controller) const;
  void IssueScriptedRequest(const CAnimPlaybackParms& parms, NAnimationController::ELoopAnimation loop,
                            float duration);

  inline bool HasRequest() const { return mRequest.valid(); } // name is a guess

private:
  rstl::optional_object< CScriptedData > mRequest;
  CScriptedData mCurrent;
  float mTimeLeft;
};
CHECK_SIZEOF(CAnimCtrlState_Scripted, 0x70);
