#include "MetroidPrime/CStateManager.hpp"

#include "Kyoto/Audio/CAudioManager.hpp"
#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/Graphics/CGraphicsThreadProxy.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "Kyoto/Particles/CParticleResourceRef.hpp"
#include "Kyoto/Particles/NParticlePhysicsWorld.hpp"
#include "Kyoto/Physics/CParticlePhysicsWorld.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Threads/CSpinLock.hpp"
#include "MetroidPrime/CAutoSave.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameGlobalObjects.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CGameOcclusionManager.hpp"
#include "MetroidPrime/CGameStateManager.hpp"
#include "MetroidPrime/CGameTerrainManager.hpp"
#include "MetroidPrime/CMusicManager.hpp"
#include "MetroidPrime/CPlayerState.hpp"
#include "MetroidPrime/CPostFXManager.hpp"
#include "MetroidPrime/CRumbleManager.hpp"
#include "MetroidPrime/CSceneManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CStateManagerGameLogicDefault.hpp"
#include "MetroidPrime/CTimeDilationManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/CVertexBlendPaletteManager.hpp"
#include "MetroidPrime/CVolumetricFogManager.hpp"
#include "MetroidPrime/Cameras/CCameraManager.hpp"
#include "MetroidPrime/Cameras/CGameCamera.hpp"
#include "MetroidPrime/IGameRenderer.hpp"
#include "MetroidPrime/IStateManagerGameLogic.hpp"
#include "MetroidPrime/NStateManager.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/NUIRelayGOC.hpp"
#include "MetroidPrime/Player/CGameState.hpp"
#include "MetroidPrime/SGPUFrameTimingData.hpp"
#include "MetroidPrime/SStateManagerSignals.hpp"
#include "rstl/new.hpp"
#include "Reprimed.hpp"

// Its slot in the table of the worlds that particles collide with; free again once it is gone.
class CParticlePhysicsWorldSlot {
public:
  inline CParticlePhysicsWorldSlot(uint index, const CPhysicsWorld* world) : mIndex(index) {
    CParticlePhysicsWorld::SetPhysicsWorld(index, world);
    NParticlePhysicsWorld::RegisterParticlePhysicsWorld(CParticlePhysicsWorld::Instance(index), index);
  }
  inline ~CParticlePhysicsWorldSlot() {
    CParticlePhysicsWorld::SetPhysicsWorld(mIndex, nullptr);
    NParticlePhysicsWorld::UnregisterParticlePhysicsWorld(mIndex);
  }

private:
  uint mIndex;
};

// Lets messages through until its scope ends. The name is a guess.
class CScriptMsgsAllowed {
public:
  inline explicit CScriptMsgsAllowed(bool& allowed) : mAllowed(allowed), mBefore(allowed) { allowed = true; }
  inline ~CScriptMsgsAllowed() { mAllowed = mBefore; }

private:
  bool& mAllowed;
  const bool mBefore;
};

static inline CSceneManager* NewSceneManager(NStateManager::EStateManagerType type) {
  switch (type) {
  case NStateManager::kSMT_Game: {
    CSceneManager* const manager = NEW CSceneManager;
    manager->InitDecalManager();
    return manager;
  }
  case NStateManager::kSMT_Unknown4:
    return NEW CSceneManager;
  case NStateManager::kSMT_Unknown0:
  case NStateManager::kSMT_Unknown2:
  case NStateManager::kSMT_Unknown3:
  case NStateManager::kSMT_Unknown5:
  case NStateManager::kSMT_Unknown6:
    return NEW CUISceneManager;
  default:
    return nullptr;
  }
}

CStateManager::CStateManager(NStateManager::EStateManagerType type, const CObjectId& startArea,
                             const rstl::ncrc_ptr< CGameStateManager >& gameState,
                             const rstl::ncrc_ptr< IStateManagerGameLogic >& gameLogic)
: mType(type)
, mGameState(gameState)
, mSignals(NEW SStateManagerSignals)
, mAreaManager(NEW CGameAreaManager)
, mGameLogic(gameLogic)
, mSceneManager(NewSceneManager(type))
, mMusicManager(NEW CMusicManager)
, mInputUsed(1, false)
, mScriptMsgsAllowed(false)
, mUpdateDisplay(true)
, mFrameCount(0)
, mElapsedTime(0.f)
, x4e06b8_(1.f)
, mInitPhase(kIP_Start)
, mShutdownPhase(kSP_Start)
, mStartArea(startArea) {
  if (gameLogic.get() != nullptr && gameLogic->RequiresLegacyGraveyard()) {
    mObjects.UseLegacyGraveyard();
  }
  CAudioManager::IncrementPlaybackSet();
  CAudioManager::AudioRandom().SetSeed(0);
  mInputs.push_back(CFinalInput::NoInput(0, CGameArchitectureSupport::GetSimulationTimeStep(), nullptr));
  const TAreaId area =
      mAreaManager->BeginAreaLoad(NGameArea::GetGlobalAreaAssetId(mType), EAreaLoadType(1));
  do {
    mAreaManager->UpdateAreaLoading(*this, 0.1f);
  } while (mAreaManager->UpdateLoadedAreaList(*this));
  mAreaManager->SetCurrentArea(*this, area);
}

CStateManager::CStateManager(NStateManager::EStateManagerType type, const CObjectId& startArea,
                             const rstl::ncrc_ptr< CGameStateManager >& gameState)
: CStateManager(type, startArea, gameState,
                rstl::ncrc_ptr< IStateManagerGameLogic >(rstl::make_ncrc_ptr< CStateManagerGameLogicDefault >())) {}

CStateManager::~CStateManager() {}

bool CStateManager::InitializeState() {
  switch (mInitPhase) {
  case kIP_Start:
    mInitPhase = kIP_CreateManagers;
    mInputs[0] = CFinalInput::NoInput(0, CGameArchitectureSupport::GetSimulationTimeStep(), nullptr);
  case kIP_CreateManagers:
    mGameData.reset(NEW CStateManagerGameData(*this));
    mGameData->SetLevelStartTimestamp(*this);
    mMusicManager->Initialize(*this);
    if (NStateManager::ShouldCreateTouchManagerForType(mType)) {
      mTouchManager.reset(NEW CTouchManager);
    }
    if (NStateManager::ShouldCreateUIDisplayManagerForType(mType)) {
      const CUISceneManager& scenes = static_cast< const CUISceneManager& >(*mSceneManager);
      mDisplayManager.reset(
          NEW CUIDisplayManager(*this, scenes.GetPerspectiveScene(), scenes.GetOrthographicScene()));
    } else {
      mDisplayManager.reset(NEW CDisplayManager(*this, mSceneManager->GetMasterScene()));
    }
    mOcclusionManager.reset(NEW CGameOcclusionManager(*this));
    mBlendPaletteManager.reset(NEW CVertexBlendPaletteManager(*this));
    mTerrainManager.reset(NEW CGameTerrainManager);
    mRumbleManagers.reset(NEW CRumbleManagerList(*this));
    mTimeDilation.reset(NEW CTimeDilationManager);
    mInventoryCountConnection = GameState().PlayerState().Inventory().CountChangedSignal().Connect(
        TFunctorR< void, const CDataEnumValue&, const float, const float >(this,
                                                                           &CStateManager::SetInventoryCountCallback));
    mInventoryCapacityConnection = GameState().PlayerState().Inventory().CapacityChangedSignal().Connect(
        TFunctorR< void, const CDataEnumValue&, const float, const float >(
            this, &CStateManager::SetInventoryCapacityCallback));
    mInitPhase = kIP_SeedRandom;
    break;
  case kIP_SeedRandom: {
    const uint seed = uint(CStopwatch::GetGlobalMicroseconds());
    mAreaManager->SetRandomSeed(seed);
    CAudioManager::AudioRandom().SetSeed(seed);
    mInitPhase = kIP_ResetInventory;
  }
  case kIP_ResetInventory:
    if (mType == NStateManager::kSMT_Game) {
      GameState().PlayerState().ResetInventory(NPlayerState::EPersistenceLevel(1),
                                               CPlayerState::EOnlyResetItemsByPersistence(0));
    }
    mInitPhase = kIP_InitGameLogic;
  case kIP_InitGameLogic:
    if (mGameLogic.get() != nullptr) {
      mGameLogic->Initialize(*this);
    }
    mInitPhase = kIP_WaitGameLogic;
  case kIP_WaitGameLogic:
    if (mGameLogic.get() != nullptr) {
      mGameLogic->Initialize(*this);
      if (!mGameLogic->IsFullyInitialized()) {
        break;
      }
    }
    mInitPhase = kIP_LoadArea;
  case kIP_LoadArea:
    if (mStartArea != CObjectId::Invalid()) {
      mAreaManager->SetCurrentArea(*this,
                                   mAreaManager->BeginAreaLoad(mStartArea, EAreaLoadType(1)));
    }
    mInitPhase = kIP_WaitArea;
  case kIP_WaitArea: {
    const CScriptMsgsAllowed allowed(mScriptMsgsAllowed);
    mAreaManager->UpdateAreaLoading(*this, 0.05f);
    if (!mAreaManager->UpdateLoadedAreaList(*this)) {
      mObjects.PumpScriptMsgs(*this);
      mInitPhase = kIP_WaitNeighbors;
    }
    break;
  }
  case kIP_WaitNeighbors:
    if (mGameLogic.get() != nullptr && mGameLogic->RequiresNeighborsLoadedOnInitialLoad()) {
      {
        const CScriptMsgsAllowed allowed(mScriptMsgsAllowed);
        mAreaManager->UpdateAreaLoading(*this, 0.05f);
        mAreaManager->UpdateLoadedAreaList(*this);
      }
      if (!mAreaManager->IsAreaAndNeighborAreaLoaded(mAreaManager->GetCurrentAreaId())) {
        break;
      }
    }
    mInitPhase = kIP_FirstUpdate;
    break;
  case kIP_FirstUpdate: {
    {
      const CScriptMsgsAllowed allowed(mScriptMsgsAllowed);
      if (mGameLogic.get() != nullptr) {
        mGameLogic->OnAllInitialAreasLoaded(*this);
      }
      mDisplayManager->Reset(*this);
    }
    if (mPhysicsWorld.get() != nullptr) {
      mPhysicsWorld->InitialUpdate();
    }
    {
      const CScriptMsgsAllowed allowed(mScriptMsgsAllowed);
      mSignals->mInitialized.Send(*this);
    }
    mInitPhase = kIP_Done;
    break;
  }
  default:
    break;
  }
  return mInitPhase == kIP_Done;
}

bool CStateManager::ShutdownState() {
  if (mSceneManager.get() != nullptr) {
    mSceneManager->UpdateForShutdown();
  }
  switch (mShutdownPhase) {
  case kSP_Start:
    mShutdownPhase = kSP_Unload;
  case kSP_Unload:
    CAudioManager::SetGameState(NAudioManager::EGameState(0), NAudioManager::kEL_Yes);
    mMusicManager->BeginShutdown(*this);
    if (mGameLogic.get() != nullptr) {
      mGameLogic->OnUnloadAreasForShutdown(*this);
    }
    mAreaManager->BeginUnloadAllPreloadedAreas();
    mShutdownPhase = EShutdownPhase(mShutdownPhase + 1);
  case kSP_WaitUnload: {
    const bool allowed = mScriptMsgsAllowed;
    mScriptMsgsAllowed = true;
    mObjects.PumpScriptMsgs(*this);
    mObjects.ClearGraveyard();
    CParticleResourceRef::UpdateParticleGraveyard();
    if (mAreaManager->UpdateAllAreasUnload(*this, 0.005f)) {
      if (mPhysicsWorld.get() != nullptr) {
        mPhysicsWorld->RunUpdateForShutdown();
      }
      mMusicManager->ShutdownUpdate(*this, 0.1f);
      CAudioManager::Update(0.1f);
      break; // messages stay allowed
    }
    mScriptMsgsAllowed = allowed;
    mShutdownPhase = EShutdownPhase(mShutdownPhase + 1);
  }
  case kSP_Finish:
    if (mGameState.get() != nullptr && mRumbleManagers.get() != nullptr) {
      mRumbleManagers->HardStop();
    }
    mMusicManager->ShutdownSystem(*this);
    CGraphicsThreadProxy::FlushRenderQueue();
    if (mPhysicsWorld.get() != nullptr) {
      mPhysicsWorld->RemoveAllObjects();
    }
    if (mGameData.get() != nullptr) {
      mGameData->Shutdown(*this);
    }
    if (mGameLogic.get() != nullptr) {
      mGameLogic->Shutdown(*this);
    }
    mInventoryCountConnection.reset();
    mInventoryCapacityConnection.reset();
    mShutdownPhase = EShutdownPhase(mShutdownPhase + 1);
    break;
  default:
    break;
  }
  return mShutdownPhase == kSP_Done;
}

void CStateManager::GameLogicOnAreaLoaded(TAreaId area) {
  if (mGameLogic.get() != nullptr) {
    mGameLogic->AreaLoaded(*this, area);
  }
}

void CStateManager::EmitUIProxyEvent(NUIRelayGOC::EUIProxyEvent event) {
  NUIRelayGOC::SUIProxyEventData data;
  data.mEvent = event;
  EmitUIProxyEvent(data);
}

void CStateManager::EmitUIProxyEvent(const NUIRelayGOC::SUIProxyEventData& event) {
  mSignals->mUIProxyEvent.Send(*this, event);
  mGameState->GameState().GameInstanceState()->UIProxyRequests().QueueUIProxyEvent(*this, event);
}

CGameInstanceState* CStateManager::GameInstanceState() {
  return mGameState->GameState().GameInstanceState();
}

const CGameInstanceState* CStateManager::GetGameInstanceState() const {
  return mGameState->GameState().GameInstanceState();
}

CGameState& CStateManager::GameState() { return mGameState->GameState(); }

const CGameState& CStateManager::GetGameState() const { return mGameState->GameState(); }

bool CStateManager::IsPaused() const {
  return mGameState->GameState().GameInstanceState()->GetPauseState().GetIsPaused();
}

CDisplayManager* CStateManager::GetDisplayManager() const { return mDisplayManager.get(); }

const CUIDisplayManager* CStateManager::GetUIDisplayManager() const {
  return NStateManager::ShouldCreateUIDisplayManagerForType(mType)
             ? static_cast< const CUIDisplayManager* >(mDisplayManager.get())
             : nullptr;
}

CUIDisplayManager* CStateManager::UIDisplayManager() {
  return NStateManager::ShouldCreateUIDisplayManagerForType(mType)
             ? static_cast< CUIDisplayManager* >(mDisplayManager.get())
             : nullptr;
}

bool CStateManager::IsSkippingCinematic() { return mDisplayManager->IsSkippingCinematic(); }

void CStateManager::SetInventoryCountCallback(const CDataEnumValue& item, float before,
                                              float after) {
  mAreaManager->ForEachArea_SetInventoryCallback(*this, item, before, after);
}

void CStateManager::SetInventoryCapacityCallback(const CDataEnumValue& item, float before,
                                                 float after) {
  mAreaManager->ForEachArea_SetInventoryCapacityCallback(*this, item, before, after);
}

void CStateManager::ProcessInput(const CFinalInput& input) {
  const int controller = input.GetControllerIndex();
  if (controller == 0) { // the only one whose input is kept
    if (mInputUsed[controller]) {
      mInputs[controller] = input;
      mInputUsed[controller] = false;
    } else {
      mInputs[controller].AddExtraInputsBeforeProcessing(input);
    }
  }
  if (mGameLogic.get() != nullptr) {
    mGameLogic->ProcessInput(*this, input);
  }
}

// The same three times: always inlined, the name is a guess.
inline void CStateManager::FinishInputs() {
  for (bool& used : mInputUsed) {
    used = true;
  }
  for (CFinalInput& input : mInputs) {
    input.ClearButtonEvents();
  }
  mCommandFrame.mCameraConsumedInput = false;
}

void CStateManager::ConsumePlayerInput() { FinishInputs(); }

void CStateManager::EndInputFrame() { FinishInputs(); }

void CStateManager::LegacyEndInputFrame() { FinishInputs(); }

void CStateManager::BeginInputFrame() { mCommandFrame.BeginFrameFromControlMapper(mInputs[0]); }

void CStateManager::Update(float dt, TUpdateFlags flags) {
  mUpdateFlags = flags;
  mSceneManager->BeginFrame(dt);
  mScriptMsgsAllowed = true;
  CStateManagerUpdateAccess access(*this);
  mGameLogic->GameMainLoop(*this, access, dt);
  mScriptMsgsAllowed = false;
}

void CStateManager::UpdateEverything(float dt) {
  CStateManagerUpdateAccess access(*this);
  mGameLogic->GameMainLoop(*this, access, dt);
}

void CStateManager::BeginFrame(float dt) {
#ifdef REPRIMED
  reprimed_begin_frame(this);
#endif
  UpdateAutoSave(dt);
  mSignals->mBeginFrame.Send(*this, dt);
  mAreaManager->UpdateLoadedAreaList(*this);
  mObjects.PumpScriptMsgs(*this);
  mMusicManager->Update(*this, dt);
  if (mTimeDilation.get() != nullptr) {
    mTimeDilation->Update(*this, dt);
  }
  mSignals->mAfterTimeDilation.Send(*this, dt);
  mAreaManager->ForEachArea_BeginFrame(*this, dt);
  if (mDisplayManager.get() != nullptr) {
    mDisplayManager->ProcessInput(*this, mInputs[0]);
    if (mDisplayManager->DoesCameraConsumeInput(*this, mInputs[0])) {
      mCommandFrame.mCameraConsumedInput = true;
    }
    mDisplayManager->BeginFrame(*this);
  }
  mObjects.PumpScriptMsgs(*this);
}

void CStateManager::UpdateAutoSave(float dt) {
  if (mAutoSave.get() != nullptr) {
    mAutoSave->Update(dt);
    if (mAutoSave->IsFinished()) {
      mAutoSave.reset();
    }
  }
}

void CStateManager::PumpScriptMessagesAndAllow() { mObjects.PumpScriptMsgs(*this); }

void CStateManager::UpdateRumbleManagers(float dt) { mRumbleManagers->HardStop(); }

// Both callers have it inlined: the name is a guess.
inline void CStateManager::UpdateTerrain(float dt, bool force, const CFrustumPlanes* frustum) {
  CVector3f eye = mDisplayManager->GetCameraManager()
                      ->GetGameCamera(*this)
                      .GetPlacement()
                      .mTranslation;
  if (const CEntityGOC* player = mGameData->GetPlayer()) {
    eye = player->Placement().mTranslation;
  }
  mTerrainManager->UpdateClipMap(*frustum, eye, dt, force);
}

void CStateManager::UpdateDisplayManager(float dt) {
  if (!mUpdateDisplay) {
    return;
  }
  if (mDisplayManager.get() != nullptr) {
    mAreaManager->ForEachArea_BeforeUpdateDisplayManager(*this, dt);
    mDisplayManager->Update(*this, dt);
    mAreaManager->ForEachArea_AfterUpdateDisplayManager(*this, dt);
  }
  UpdateTerrain(dt, false, mDisplayManager->GetCameraFrustumForVisibility(*this));
  mOcclusionManager->UpdateGameQueryData();
  mOcclusionManager->QueryGameVisibility(*this);
  mSignals->mDisplayUpdated.Send(*this, dt);
}

void CStateManager::UpdateTerrainManager(float dt, bool force) {
  UpdateTerrain(dt, force, mDisplayManager->GetCameraFrustumForVisibility(*this));
}

void CStateManager::PostCameraMove(float dt) {
  mDisplayManager->CameraManager()->UpdateCameraFluidState(*this);
  mObjects.PumpScriptMsgs(*this);
  if (mGameData->GetVolumetricFogManager() != nullptr) {
    mGameData->VolumetricFogManager().Update(*this, 0.f);
  }
  mSceneManager->Update(*this, dt);
  const float exposure0 = mSceneManager->GetPostFXManager()->GetInverseExposure(kEU_Static);
  const float exposure1 = mSceneManager->GetPostFXManager()->GetInverseExposure(kEU_Auto);
  CParticleGen::SetInverseExposure(exposure1, exposure0);
  CParticleGen::SetGPUAvailability(
      CGameGlobalObjects::GetGPUFrameTimingData().CalculateGPUAvailabilityScale());
}

void CStateManager::EndFrame(float dt) {
  mElapsedTime += dt;
  mObjects.UpdateGraveyard();
  CParticleResourceRef::UpdateParticleGraveyard();
  mSignals->mEndFrame.Send(*this, *mGameState->GameState().GameInstanceState());
  mSignals->mFrameEnded.Send(*this, dt);
  ++mFrameCount;
}

void CStateManager::DoPreThinkLogic(float dt) {
  mGameData->BeforeThink(*this, mTimeDilation->GetTimeScale() * dt, dt);
  mAreaManager->ForEachArea_BeforeThink(*this, dt);
  mObjects.PumpScriptMsgs(*this);
}

float CStateManager::GetCurrentTimeScale() const { return mTimeDilation->GetTimeScale(); }

void CStateManager::DoThinkLogic(float dt) {
  mAreaManager->ForEachArea_Think(*this, dt);
  mAreaManager->ForEachArea_AfterThink(*this, dt);
  mObjects.PumpScriptMsgs(*this);
}

void CStateManager::UpdatePhysicsState(float dt) {
  mAreaManager->ForEachArea_BeforePhysics(*this, dt);
  if (mPhysicsWorld.get() != nullptr) {
    mPhysicsWorld->SetTimeSteps(mTimeDilation->GetTimeScale() * dt, dt);
    mPhysicsWorld->RunUpdate();
  }
  mAreaManager->ForEachArea_UpdatePhysics(*this, dt);
  mAreaManager->ForEachArea_AfterPhysics(*this, dt);
}

void CStateManager::DoTouchLogic() {
  if (mTouchManager.get() != nullptr) {
    mAreaManager->ForEachArea_BeforeTouch(*this);
    mTouchManager->UpdateSortedLists(*this);
    mTouchManager->DoTouchLogic(*this);
    mAreaManager->ForEachArea_AfterTouch(*this);
  }
}

void CStateManager::RemoveFromSortedList(CGameObjectComponent& component) {
  mTouchManager->RemoveFromSortedList(component);
}

void CStateManager::UpdateRenderState() {
  const bool allowed = mScriptMsgsAllowed;
  mScriptMsgsAllowed = false;
  mAreaManager->ForEachArea_BeforeUpdateRenderState(*this);
  mAreaManager->ForEachArea_UpdateRenderState(*this);
  mGameData->UpdateRenderState(*this);
  if (mGameLogic.get() != nullptr) {
    mGameLogic->UpdateRenderState(*this);
  }
  mScriptMsgsAllowed = allowed;
}

static void UpdateAreaEffects(const CGameAreaManager::TEffectSlot& slot, const CStateManager& mgr, const float dt) {
  slot(mgr, dt);
}

void CStateManager::UpdateEffects(float dt) {
  mAreaManager->ForEachArea_UpdateEffects(
      *this, dt,
      TFunctorR< void, const CGameAreaManager::TEffectSlot&, const CStateManager&, const float >(&UpdateAreaEffects));
  CParticleResourceRef::ProcessAllParticleUpdateJobs();
  mAreaManager->ForEachArea_UpdateEffectsManager(*this, dt);
  mAreaManager->ForEachArea_UpdateDecalManager(*this, dt);
}

void CStateManager::PushRenderState(rstl::ncrc_ptr< CSceneProxy >& scene, EResetElapsedTime reset) {
  const CGameArea* const current = mAreaManager->GetCurrentArea().get();
  rstl::optional_object< uchar > zone;
  for (const CGameArea* area = current; area != nullptr; area = area->GetParentArea(*this)) {
    if (area->GetRoomType() == NGameArea::ERoomType(1)) {
      if (area->GetSceneProxy().get() != nullptr) {
        zone = area->GetSceneProxy()->GetGroupId();
      }
      break;
    }
  }
  rstl::optional_object< uchar > room;
  if (current != nullptr && current->GetSceneProxy().get() != nullptr) {
    room = current->GetSceneProxy()->GetGroupId();
  }
  if (!zone.valid()) {
    zone = room;
  }
  if (zone.valid() && room.valid()) {
    mGameLogic->GameRenderer()->SetZoneAndRoomGroupIds(*zone, *room);
  }
  CSpinLock& lock = mObjects.GraveyardLock();
  lock.Lock();
  mSceneManager->PushRenderState(scene, mElapsedTime);
  lock.Unlock();
  if (reset == kRET_Yes) {
    mElapsedTime = 0.f;
  }
}

void CStateManager::CreatePhysicsWorld() {
  if (mPhysicsWorld.get() == nullptr) {
    mPhysicsWorld.reset(NEW CPhysicsWorld(NPhysicsTypes::EPlaybackState(2)));
    mParticlePhysicsWorld.reset(NEW CParticlePhysicsWorldSlot(mType, mPhysicsWorld.get()));
    for (const rstl::ncrc_ptr< CGameArea >& area : mAreaManager->GetLoadedAreas()) {
      mPhysicsWorld->SetAreaLoaded(area->GetId());
    }
  }
}

void CStateManager::StartAutoSave() {
  if (mAutoSave.get() == nullptr) {
    mAutoSave.reset(NEW CAutoSave(mGameState));
  }
}

void CStateManager::UpdateListenerData(const CTransform4f& xf, const CVector3f& velocity) {
  if (mType == NStateManager::kSMT_Game) {
    CAudioManager::UpdateListener(xf, velocity);
  }
}

void CStateManager::SetCameraPositionForAcousticBoundsFade(const CVector3f& position) {
  if (mType == NStateManager::kSMT_Game) {
    CAudioManager::SetCameraPositionForAcousticBoundsFade(position);
  }
}

uint CStateManager::StartTimeScale(float a, float b, float c, float d) {
  return mTimeDilation->RequestTimeScale(a, b, c, d);
}

void CStateManager::BlendOutTimeScale(uint id) { mTimeDilation->ForceBlendOutTimeScale(id); }

void CStateManager::StopTimeScale(uint id) { mTimeDilation->StopTimeScale(*this, id); }

int CStateManager::GetTimeScaleState(uint id) const {
  return mTimeDilation->GetTimeScaleState(id);
}

rstl::single_ptr< ISlot > CStateManager::ConnectToOnRequestCompleteSignal(
    uint id,
    const TFunctorR< void, CStateManager&, CTimeScaleRequest::ERequestCompletionReason >& fn) {
  return mTimeDilation->ConnectToOnRequestCompleteSignal(id, fn);
}
