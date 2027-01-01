#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CInterfaceIOWin.hpp"
#include "rstl/array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CRenderJobProxy;
struct SPerformanceHint;

namespace NWorldTransitionIOWin {
// The names of the fields are guesses.
struct STextTeleportData {
  inline STextTeleportData(const rstl::string& text, const CObjectId& soundId) : mText(text), mSoundId(soundId) {}

  rstl::string mText;
  CObjectId mSoundId;
};
} // namespace NWorldTransitionIOWin

// What is shown between two worlds: an elevator ride or a text. Two scenes show the ride by turns, one fading into the
// other, until the next world is there. The names of the fields, the values and the inline functions are guesses.
class CWorldTransitionIOWin : public CInterfaceIOWin {
public:
  enum EElevatorDirection { kED_Up, kED_Down };
  enum EWorldTransitionIndex { kWTI_First, kWTI_Second, kWTI_Count };

  CWorldTransitionIOWin(const rstl::ncrc_ptr< CGameStateManager >& gameState,
                        const rstl::strong_ptr< CStateManager >& mgr, EWorldTransitionIndex index);
  ~CWorldTransitionIOWin() override;

  EMessageResult OnMessage(const CArchitectureMessage& message, CArchitectureQueue& queue,
                           CIOWinUtils& utils) override;
  bool RequiresDraw(const CGameDrawState& state) const override;
  void Draw(const CGameDrawState& state, const CIOWinUtils& utils) const override;
  EMessageResult FrameBegin(CArchitectureQueue& queue) override;
  EMessageResult TimerTick(const CArchMsgParmTimerTick& tick, CArchitectureQueue& queue) override;
  EMessageResult UpdateRenderState(float dt, CArchitectureQueue& queue) override;
  EMessageResult QuitGameplay(CArchMsgParmQuitGameplay::EQuitGameplayType type, CArchitectureQueue& queue) override;
  EMessageResult PrepareForShutdown(CArchitectureQueue& queue) override;
  bool ShouldProcessFrame() const override;

  // For all that there are.
  static rstl::strong_ptr< CStateManager > GetStateManagerForPrimaryTransitionRoom();
  static bool WillDraw();
  static bool IsInitialized();
  static bool CanEnableTextTeleport();
  static void EnableTransition(EElevatorDirection direction);
  static void UpdatePlayerSuit(const CDataEnumValue& suit);
  static void UpdatePlayerWeapon(const CDataEnumValue& beam);
  static void EnableTextTeleport(const rstl::string& text, const CObjectId& id);
  static void OnTeleportTextFinished();

  bool WillDrawInternal() const;
  bool IsActive() const;
  void BeginTransition(EElevatorDirection direction);
  void UpdatePlayerSuitInternal(const CDataEnumValue& suit);
  void UpdatePlayerWeaponInternal(const CDataEnumValue& beam);
  void QueueTextTeleport(const NWorldTransitionIOWin::STextTeleportData& data);
  void OnTeleportTextFinishedInternal();
  bool TryBeginTextTeleport(const NWorldTransitionIOWin::STextTeleportData& data);
  void BeginCrossFade();
  void NotifyCrossFadeComplete();
  void RestartTransition();
  void CreateUnloader(CArchitectureQueue& queue);
  // What the resolution may go down to while two scenes are drawn.
  void DRSUpdate();
  void DRSEnable();
  void DRSDisable();

private:
  enum EType { kT_None, kT_Elevator, kT_Text };
  enum EState { kS_Starting, kS_Loading, kS_Loaded, kS_Ended };

  inline bool IsReady() const;
  template < typename Function >
  inline void ForEachTransition(const Function& function) const;

  static rstl::array< CWorldTransitionIOWin*, kWTI_Count > mpInstanceList;

  bool mWasActive; // when the frame began
  float mTime;
  EType mType;
  EState mState;
  EWorldTransitionIndex mIndex;
  CDataEnumValue mSuit;
  CDataEnumValue mBeam;
  EElevatorDirection mDirection;
  rstl::optional_object< NWorldTransitionIOWin::STextTeleportData > mQueuedText;
  bool mTextFinished;
  bool mCrossFading;
  bool mCrossFadeComplete;
  float mCrossFadeStart;
  rstl::single_ptr< CRenderJobProxy > mAuxRenderJob;
  rstl::single_ptr< SPerformanceHint > mPerformanceHint;
  bool mPerformanceHintAdded;

  friend struct SWorldTransitionIOWinLayout;
};

struct SWorldTransitionIOWinLayout {
  CHECK_OFFSETOF(CWorldTransitionIOWin, mType, 0x58);
  CHECK_OFFSETOF(CWorldTransitionIOWin, mQueuedText, 0x70);
  CHECK_OFFSETOF(CWorldTransitionIOWin, mTextFinished, 0x9c);
  CHECK_OFFSETOF(CWorldTransitionIOWin, mPerformanceHint, 0xb0);
};
CHECK_SIZEOF(CWorldTransitionIOWin, 0xc0);
