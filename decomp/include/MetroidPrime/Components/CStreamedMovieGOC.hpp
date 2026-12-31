#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

struct SLdrBoolActionPayload;
struct SLdrObjectIdActionPayload;

class CStreamedMovieGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CStreamedMovieGOC);

  CStreamedMovieGOC(SGOComponentInfo& info);
  ~CStreamedMovieGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Unload(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Load(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Skip(CStateManager& mgr, const CScriptMsg& msg, const SLdrBoolActionPayload& payload);
  void OnAction_SetMovie(CStateManager& mgr, const CScriptMsg& msg, const SLdrObjectIdActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Play(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);

  void UpdateFunctorState(bool active);
  void ValidateMovieFile();
  bool IsMovieActive() const;
  void Unload(CStateManager& mgr);
  void Load(CStateManager& mgr);
  void Play(CStateManager& mgr);
  void Skip(CStateManager& mgr, bool atOnce);
  void Stop(CStateManager& mgr);
  bool IsMovieFileValid() const;
  void LoadMovie(CStateManager& mgr);
  void ResumeVariousThingsAfterPlayback(CStateManager& mgr);
  float GetNoInputTime(CStateManager& mgr, float dt);
  void StopVariousThingsForPlayback(CStateManager& mgr);
  bool GetAnyInputThisFrame();

private:
  // The names of the enum and of the fields are guesses.
  enum ESkipState {
    kSS_None,
    kSS_Requested,
    kSS_FadingOut, // CCinematicSkipIOWin does it
    kSS_Covered,
    kSS_AtOnce,
    kSS_NearlyOver, // no use to skip it now
  };

  TFrameSignal::slot mThinkSlot;
  CObjectId mMovie;
  ESkipState mSkipState;
  float mNoInputTime;
  float mVolume;
  float mLoadDelay; // when it is over, the movie is loaded
  uint mMovieHandle;
  bool mDimmingDisabled;
  bool mPauseRequested; // so the player can't pause
  bool mSentLoaded;
  bool mSentStarted;
  bool mSentNearlyOver;
  bool mSentOver;
};
CHECK_SIZEOF(CStreamedMovieGOC, 0xc0);
