#pragma once

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrIntActionPayload;

class CAnimPlaybackParms;
class CAnimScriptNotify;
class CAnimSecondaryPlaybackParms;
class CChar;
class CVector2f;
struct SLdrActorKeyframeAnimationInfo;

class CActorKeyframeGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CActorKeyframeGOC);

  CActorKeyframeGOC(SGOComponentInfo& info);
  ~CActorKeyframeGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_StartAnim01(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Resume(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim09(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim10(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim13(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim05(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim08(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim17(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim04(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim16(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnimByIndex(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_StartAnim00(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetNotMirrored(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim03(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim12(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetMirrored(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim07(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim11(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim19(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim06(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim15(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim18(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim02(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Pause(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StartAnim14(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ToggleMirrored(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_StopSecondary(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  enum EPhaseDriven { kPD_No, kPD_Yes }; // the values' names are guesses

  void StartPhaseDrivenAnimation(CStateManager& mgr, int index, const NScriptMsg::SOriginator& originator);
  void SetPhaseForCurrentAnimation(CStateManager& mgr, float phase);
  void SetGridParametersForCurrentAnimation(CStateManager& mgr, const CVector2f& parameters);
  int GetAnimIdOfRightMostAnim(CStateManager& mgr);

  // The game inlines it; the name is a guess.
  inline int GetCurrentIndex() const { return mCurrentIndex; }

private:
  void StartAnimation(CStateManager& mgr, const CScriptMsg& msg);
  void StartAnimation(CStateManager& mgr, int index, const NScriptMsg::SOriginator& originator,
                      const EPhaseDriven& phaseDriven);
  void StartNextAnimation(CStateManager& mgr, const SLdrActorKeyframeAnimationInfo& info);
  void TryAutoStartLogic(CStateManager& mgr);
  void UpdateThinkHandle();
  void ThinkOneShot(CStateManager& mgr, const SLdrActorKeyframeAnimationInfo& info);
  void ThinkLoopingWithDuration(CStateManager& mgr, float dt, const SLdrActorKeyframeAnimationInfo& info);
  int GetArrayIndexFromStartAnimScriptAction(NScriptMsg::EScriptAction action) const;
  const SLdrActorKeyframeAnimationInfo* GetAnimInfoFromArrayIndex(int index) const;
  int GetAnimIdFromArrayInfo(const CChar& character, const SLdrActorKeyframeAnimationInfo& info) const;
  CChar* CharacterForComponent(TUniqueId id, CStateManager& mgr) const;
  // Whether it plays now.
  bool PlayKeyframedAnimation(TUniqueId id, CStateManager& mgr, const SLdrActorKeyframeAnimationInfo& info,
                              float& duration, int index);
  rstl::optional_object< CAnimPlaybackParms > BuildAnimPlaybackParms(CStateManager& mgr, const CChar& character,
                                                                     int anim,
                                                                     const SLdrActorKeyframeAnimationInfo& info) const;
  rstl::optional_object< CAnimSecondaryPlaybackParms >
  BuildSecondaryAnimPlaybackParms(int anim, const SLdrActorKeyframeAnimationInfo& info) const;
  void AddKeyframeTarget(TUniqueId id, CChar& character);
  bool SetPhaseForComponent(TUniqueId id, CStateManager& mgr, float phase);
  bool SetGridParametersForComponent(TUniqueId id, CStateManager& mgr, const SLdrActorKeyframeAnimationInfo& info,
                                     const CVector2f& parameters);
  static void OnScriptEvent(void* self, const CAnimScriptNotify& notify);

  // The game inlines it; the name is a guess.
  inline void StopSecondaryAnimation(TUniqueId id, CStateManager& mgr, const SLdrActorKeyframeAnimationInfo& info);

  TFrameSignal::slot mThinkSlot;

private:
  rstl::vector< TUniqueId > mListenedIds; // whose animations' events it already gets
  rstl::vector< TUniqueId > mTargets;     // who plays it now
  int mCurrentIndex;
  float mTimeLeft;
  bool mPlaying;
  bool mStarted; // once
  bool mMirrored;
  EPhaseDriven mPhaseDriven;
  rstl::optional_object< NScriptMsg::SOriginator > mOriginator; // while another animation follows
};
CHECK_SIZEOF(CActorKeyframeGOC, 0x100);
