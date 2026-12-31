#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "MetroidPrime/CCommandFrame.hpp"
#include "MetroidPrime/CTimeDilationManager.hpp"
#include "MetroidPrime/CStateManagerObject.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/enum_bit_field.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CAutoSave;
class CDataEnumValue;
class CDisplayManager;
class CEntityGOC;
class CFrustumPlanes;
class CGameAreaManager;
class CGameInstanceState;
class CGameOcclusionManager;
class CGameState;
class CGameStateManager;
class CGameTerrainManager;
class CMusicManager;
class CParticlePhysicsWorldSlot;
class CPhysicsWorld;
class CRumbleManagerList;
class CSceneManager;
class CSceneProxy;
class CStateManagerGameData;
class CTouchManager;
class CTransform4f;
class CUIDisplayManager;
class CVector3f;
class CVertexBlendPaletteManager;
class IStateManagerGameLogic;
struct SStateManagerSignals;

namespace NStateManager {
// Only kSMT_Game's value is known: it owns the sound listener and the player's inventory.
enum EStateManagerType {
  kSMT_Unknown0, // the menus'?
  kSMT_Game,
  kSMT_Unknown2, // gets the proxy events of the others, like the first two
  kSMT_Unknown3,
  kSMT_Unknown4,
  kSMT_Unknown5,
  kSMT_Unknown6,
};
} // namespace NStateManager

namespace NUIRelayGOC {
enum EUIProxyEvent { // the names are guesses
  kUPE_Invalid = -1,
  kUPE_ShowLabel = 0,
  kUPE_HideLabel = 1,
  kUPE_OpenTransition = 4,
  kUPE_CloseTransition = 5,
  kUPE_SwapTransition = 6,
  kUPE_KillTransition = 7,
  kUPE_TransitionOpened = 8,
  kUPE_TransitionClosed = 9,
  kUPE_TransitionSwapped = 10,
  kUPE_TransitionKilled = 11,
  kUPE_QueueTutorial = 12,
  kUPE_FilteredEvent = 13,
  kUPE_Count
};
struct SUIProxyEventData;
} // namespace NUIRelayGOC

// The running game: new in Remastered, where the GameCube game's CStateManager became
// CStateManagerGameLogicMP1, reached through mGameLogic.
class CStateManager {
public:
  enum EUpdateFlag : uchar { kUF_Unknown0 = 0, kUF_Unknown1 = 1 };
  enum EResetElapsedTime { kRET_No, kRET_Yes };
  enum EInitPhase { // names are guesses
    kIP_Start = 0,
    kIP_CreateManagers = 1,
    kIP_SeedRandom = 2,
    kIP_ResetInventory = 3,
    kIP_InitGameLogic = 4,
    kIP_WaitGameLogic = 5,
    kIP_LoadArea = 6,
    kIP_WaitArea = 7,
    kIP_WaitNeighbors = 8,
    kIP_FirstUpdate = 9,
    kIP_Done = 10
  };
  enum EShutdownPhase { kSP_Start, kSP_Unload, kSP_WaitUnload, kSP_Finish, kSP_Done };

  typedef rstl::enum_bit_field< EUpdateFlag, uchar, kUF_Unknown1 > TUpdateFlags;

  CStateManager(NStateManager::EStateManagerType type, const CObjectId& startArea,
                const rstl::ncrc_ptr< CGameStateManager >& gameState,
                const rstl::ncrc_ptr< IStateManagerGameLogic >& gameLogic);
  CStateManager(NStateManager::EStateManagerType type, const CObjectId& startArea,
                const rstl::ncrc_ptr< CGameStateManager >& gameState);
  ~CStateManager();

  bool InitializeState();
  bool ShutdownState();

  void Update(float dt, TUpdateFlags flags);
  void UpdateEverything(float dt);
  void BeginFrame(float dt);
  void EndFrame(float dt);
  void DoPreThinkLogic(float dt);
  void DoThinkLogic(float dt);
  void DoTouchLogic();
  void UpdatePhysicsState(float dt);
  void UpdateEffects(float dt);
  void UpdateAutoSave(float dt);
  void UpdateRumbleManagers(float dt);
  void UpdateDisplayManager(float dt);
  void UpdateTerrainManager(float dt, bool force);
  void PostCameraMove(float dt);
  void UpdateRenderState();
  void PushRenderState(rstl::ncrc_ptr< CSceneProxy >& scene, EResetElapsedTime reset);

  void ProcessInput(const CFinalInput& input);
  void ConsumePlayerInput();
  void BeginInputFrame();
  void EndInputFrame();
  void LegacyEndInputFrame();

  void GameLogicOnAreaLoaded(TAreaId area);
  void EmitUIProxyEvent(NUIRelayGOC::EUIProxyEvent event);
  void EmitUIProxyEvent(const NUIRelayGOC::SUIProxyEventData& event);
  void SetInventoryCountCallback(const CDataEnumValue& item, float before, float after);
  void SetInventoryCapacityCallback(const CDataEnumValue& item, float before, float after);
  void PumpScriptMessagesAndAllow();
  void RemoveFromSortedList(CGameObjectComponent& component);
  void CreatePhysicsWorld();
  void StartAutoSave();
  void UpdateListenerData(const CTransform4f& xf, const CVector3f& velocity);
  void SetCameraPositionForAcousticBoundsFade(const CVector3f& position);

  uint StartTimeScale(float a, float b, float c, float d);
  void BlendOutTimeScale(uint id);
  void StopTimeScale(uint id);
  int GetTimeScaleState(uint id) const;
  float GetCurrentTimeScale() const;
  rstl::single_ptr< ISlot > ConnectToOnRequestCompleteSignal(
      uint id,
      const TFunctorR< void, CStateManager&, CTimeScaleRequest::ERequestCompletionReason >& fn);

  bool IsPaused() const;
  bool IsSkippingCinematic();
  CGameInstanceState* GameInstanceState();
  const CGameInstanceState* GetGameInstanceState() const;
  CGameState& GameState();
  const CGameState& GetGameState() const;
  CDisplayManager* GetDisplayManager() const;
  const CUIDisplayManager* GetUIDisplayManager() const;
  CUIDisplayManager* UIDisplayManager();

  // The game inlines these; the names are guesses.
  inline NStateManager::EStateManagerType GetType() const { return mType; }
  inline CStateManagerObject& ObjectManager() { return mObjects; }
  inline const CStateManagerObject& GetObjectManager() const { return mObjects; }
  inline SStateManagerSignals& Signals() const { return *mSignals; }
  inline CGameAreaManager* AreaManager() const { return mAreaManager.get(); }
  inline const CTimeDilationManager* TimeDilation() const { return mTimeDilation.get(); }
  inline CStateManagerGameData* GameData() const { return mGameData.get(); }
  inline int GetFrameCount() const { return mFrameCount; } // name is a guess
  inline const rstl::weak_ptr< CStateManager >& GetWeakThis() const { return mThis; } // name is a guess
  inline void SetWeakThis(const rstl::weak_ptr< CStateManager >& self) { mThis = self; } // name is a guess
  inline EShutdownPhase GetShutdownPhase() const { return mShutdownPhase; }
  inline EInitPhase GetInitPhase() const { return mInitPhase; }
  inline IStateManagerGameLogic* GameLogic() const { return mGameLogic.get(); }
  inline CSceneManager* SceneManager() const { return mSceneManager.get(); }
  inline CDisplayManager* DisplayManager() const { return mDisplayManager.get(); }
  inline CGameOcclusionManager* OcclusionManager() const { return mOcclusionManager.get(); }
  inline CVertexBlendPaletteManager* BlendPaletteManager() const { return mBlendPaletteManager.get(); }
  inline CGameTerrainManager* TerrainManager() const { return mTerrainManager.get(); }
  inline CTouchManager* TouchManager() const { return mTouchManager.get(); }
  inline CMusicManager* MusicManager() const { return mMusicManager.get(); }
  inline CRumbleManagerList* RumbleManagers() const { return mRumbleManagers.get(); }
  // Made when it is first asked for, by whoever that is.
  inline const CCommandFrame& GetCommandFrame() const { return mCommandFrame; }
  inline CCommandFrame& CommandFrame() { return mCommandFrame; }
  // As if there were one for each player.
  inline const CCommandFrame& GetCommandFrame(int player) const { return (&mCommandFrame)[player]; }
  inline const CFinalInput& GetFinalInput() const { return mInputs[0]; }
  inline const CFinalInput& GetFinalInput(int player) const { return mInputs[player]; }
  inline CPhysicsWorld* PhysicsWorld() const {
    if (mPhysicsWorld.get() == nullptr) {
      const_cast< CStateManager* >(this)->CreatePhysicsWorld();
    }
    return mPhysicsWorld.get();
  }
  inline bool IsAutoSaving() const { return mAutoSave.get() != nullptr; } // the name is a guess
  inline CPhysicsWorld* PhysicsWorldIfAny() const { return mPhysicsWorld.get(); }
  inline bool HasGameState() const { return mGameState.get() != nullptr; }
  inline bool GetScriptMsgsAllowed() const { return mScriptMsgsAllowed; }
  inline void SetScriptMsgsAllowed(bool allowed) { mScriptMsgsAllowed = allowed; }
  inline TUpdateFlags GetUpdateFlags() const { return mUpdateFlags; }
  inline void SetUpdateDisplay(bool update) { mUpdateDisplay = update; }

private:
  void FinishInputs();
  inline void UpdateTerrain(float dt, bool force, const CFrustumPlanes* frustum);

  NStateManager::EStateManagerType mType;
  rstl::ncrc_ptr< CGameStateManager > mGameState;
  rstl::weak_ptr< CStateManager > mThis; // enable_shared_from_this's
  rstl::single_ptr< SStateManagerSignals > mSignals;
  CStateManagerObject mObjects;
  rstl::single_ptr< CGameAreaManager > mAreaManager;
  rstl::single_ptr< CStateManagerGameData > mGameData;
  rstl::ncrc_ptr< IStateManagerGameLogic > mGameLogic;
  rstl::single_ptr< CSceneManager > mSceneManager;
  rstl::single_ptr< CDisplayManager > mDisplayManager; // a CUIDisplayManager for some types
  rstl::single_ptr< CGameOcclusionManager > mOcclusionManager;
  rstl::single_ptr< CVertexBlendPaletteManager > mBlendPaletteManager;
  rstl::single_ptr< CGameTerrainManager > mTerrainManager;
  rstl::single_ptr< CPhysicsWorld > mPhysicsWorld;
  rstl::single_ptr< CParticlePhysicsWorldSlot > mParticlePhysicsWorld; // its slot in the table of particle physics worlds
  rstl::single_ptr< CTouchManager > mTouchManager;
  rstl::single_ptr< CMusicManager > mMusicManager;
  rstl::single_ptr< CAutoSave > mAutoSave;
  rstl::single_ptr< CRumbleManagerList > mRumbleManagers;
  rstl::single_ptr< CTimeDilationManager > mTimeDilation;
  CCommandFrame mCommandFrame;
  rstl::reserved_vector< CFinalInput, 1 > mInputs;
  rstl::reserved_vector< bool, 1 > mInputUsed; // the next input replaces the last, not adds to it
  bool mScriptMsgsAllowed;
  bool mUpdateDisplay;
  int mFrameCount;
  TUpdateFlags mUpdateFlags;
  float mElapsedTime; // since the last PushRenderState that reset it
  float x4e06b8_;     // 1
  EInitPhase mInitPhase;
  EShutdownPhase mShutdownPhase;
  CObjectId mStartArea;
  rstl::single_ptr< ISlot > mInventoryCountConnection;
  rstl::single_ptr< ISlot > mInventoryCapacityConnection;

  friend struct SStateManagerLayout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SStateManagerLayout {
  CHECK_OFFSETOF(CStateManager, mGameState, 0x8);
  CHECK_OFFSETOF(CStateManager, mSignals, 0x28);
  CHECK_OFFSETOF(CStateManager, mObjects, 0x30);
  CHECK_OFFSETOF(CStateManager, mAreaManager, 0x4e0140);
  CHECK_OFFSETOF(CStateManager, mGameLogic, 0x4e0150);
  CHECK_OFFSETOF(CStateManager, mDisplayManager, 0x4e0168);
  CHECK_OFFSETOF(CStateManager, mTimeDilation, 0x4e01b8);
  CHECK_OFFSETOF(CStateManager, mCommandFrame, 0x4e01c0);
  CHECK_OFFSETOF(CStateManager, mInputs, 0x4e0318);
  CHECK_OFFSETOF(CStateManager, mInputUsed, 0x4e06a0);
  CHECK_OFFSETOF(CStateManager, mScriptMsgsAllowed, 0x4e06a8);
  CHECK_OFFSETOF(CStateManager, mFrameCount, 0x4e06ac);
  CHECK_OFFSETOF(CStateManager, mElapsedTime, 0x4e06b4);
  CHECK_OFFSETOF(CStateManager, mInitPhase, 0x4e06bc);
  CHECK_OFFSETOF(CStateManager, mStartArea, 0x4e06c4);
  CHECK_OFFSETOF(CStateManager, mInventoryCountConnection, 0x4e06d8);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CStateManager, 0x4e06e8);
