#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "types.h"

class CDataEnumValue;
class CPlayerSpawnTeleporterGOC;

// Brings the player back after a death, the end of a demo or a teleport to another room: covers the screen, loads
// the room anew and starts from its spawn point.
class CPlayerRespawnGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CPlayerRespawnGOC);

  CPlayerRespawnGOC(SGOComponentInfo& info);
  ~CPlayerRespawnGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_NotifyRespawnAudioFadeOutFinished(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyOfBuddyDeath(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyRespawnAudioFadeInFinished(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyOfPlayerDeath(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_NotifyOfDemoLevel(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void BeginRoomTeleport(const CStateManager& mgr, CObjectId area, CGuid spawnPoint, float a, float b, bool c, bool d);
  void CameraFreeze(CStateManager& mgr);
  void CameraUnfreeze(CStateManager& mgr);
  void PlayerFreeze(CStateManager& mgr);
  void PlayerUnfreeze(CStateManager& mgr);
  void MusicFadeOut(CStateManager& mgr, bool fade, float time);
  const CDataEnumValue& GetRespawnTransitionId() const;
  CPlayerSpawnTeleporterGOC* GetDestTeleporterGOC(CStateManager& mgr);
  void Think(CStateManager& mgr, float dt);
  void BeginFrameNotifyHandler(CStateManager& mgr, float dt);

private:
  // The names of these and of the fields are guesses.
  enum EState {
    kS_None,
    kS_CoverScreen,
    kS_WaitForCover,
    kS_Unload,
    kS_Load,
    kS_WaitForGameFlow,
    kS_Spawn,
    kS_UncoverScreen,
    kS_WaitForUncover,
  };
  enum EAreaState { kAS_None, kAS_BeginUnload, kAS_Unload, kAS_BeginLoad, kAS_Load, kAS_Neighbors };
  enum EKind { kK_Reload, kK_Stay, kK_RoomTeleport };
  enum ETellTeleporter { kTT_No, kTT_AtSpawn, kTT_AtEnd };

  inline bool CanBegin() const { return mState == kS_None || mState == kS_WaitForUncover; }

  TFrameSignal::slot mThinkSlot;
  TFrameSignal::slot mBeginFrameSlot;
  EState mState;
  EAreaState mAreaState;
  float mTime;      // in this state
  float mCoverTime; // the screen stays covered at least that long
  float mUncoverDelay;
  float mCoverDelay;
  CGuid mSpawnPoint;
  CGuid mTeleporter;
  CObjectId mTeleportArea;
  CObjectId mArea; // to be loaded
  EKind mKind;
  float x11c_; // 5000
  bool mUnloadRooms;
  bool mUnloadAnything;
  bool mPlayerFrozen;
  bool mCameraFrozen;
  bool mListenerFrozen;
  bool mPauseHeld;
  bool mRequested;
  bool mDemoLevel;
  ETellTeleporter mTellTeleporter;
  bool mAudioFadedOut;
  bool mAudioFadedIn;
};
CHECK_SIZEOF(CPlayerRespawnGOC, 0x140);
