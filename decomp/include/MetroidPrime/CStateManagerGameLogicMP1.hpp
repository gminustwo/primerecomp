#pragma once

#include "Kyoto/Audio/IAudioEnvironmentEvaluator.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CSceneNodeProxy.hpp"
#include "Kyoto/Input/CFinalInput.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CCameraFilterMP1.hpp"
#include "MetroidPrime/IStateManagerGameLogic.hpp"
#include "MetroidPrime/Weapons/WeaponTypes.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/array.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/list.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CAABox;
class CAABox2i;
class CActorMP1;
class CActorModelParticlesMP1;
class CAreaGameLogicMP1;
class CCameraManagerMP1;
class CCollisionResponseData;
class CDamageInfoMP1;
class CDamageVulnerabilityMP1;
class CDecalContextSceneNodeMPTProxy;
class CEntityGOC;
class CEnvFxManagerMP1;
class CFixedLengthRay;
class CFluidPlaneManagerMP1;
class CFrustumPlanes;
class CGameArea;
class CGameProjectileMP1;
class CGameRenderCommandState;
class CGameRenderCommandStateCache;
class CGameRendererMP1;
class CGuiRenderCommandState;
class CGuiRenderCommandStateCache;
class CHUDVisorEffectData;
class CIncludeExcludeCollisionFilterMP1;
class CMapWorldInfoMP1;
class CMaterialFilterMP1;
class CParticleGen;
class CPlane;
class CPlayerMP1;
class CPlayerStateMP1;
class CPortalFrustumManagerMP1;
class CRayCastResultMP1;
class CScriptMailboxMP1;
class CSinglePathMazeMP1;
class CSpaceWarpSceneNodeMPTProxy;
class CStateManagerContainer;
class CStreamedGeometrySceneNodeMPTProxy;
class CVisorEffectManagerMP1;
class CWeaponMgrMP1;
class CWorldMP1;
class CXRayHintManager;
class IGameObjectSmallList;
class SConnectionTarget;

namespace SLMP1 {
class CSortedListManagerMP1;
} // namespace SLMP1

namespace NGameWater {
enum EWaterSortType : uchar;
} // namespace NGameWater

namespace NSceneRenderSort {
enum ESortType : char;
} // namespace NSceneRenderSort

enum EListenNoiseType : int;

// The GameCube game's object lists, now made of the components that carry the entities. The first
// seven are its own, in its order; the lists' classes name the rest, see GameObjectSmallListsMP1.hpp.
enum EGameObjectListMP1 : int {
  kGOL_All,
  kGOL_Actor,
  kGOL_PhysicsActor,
  kGOL_GameCamera,
  kGOL_ListeningAi,
  kGOL_AiWaypoint,
  kGOL_PlatformAndDoor,
  kGOL_Dock,
  kGOL_GrapplePoint,
  kGOL_RoomAcoustics,
  kGOL_Trigger,
  kGOL_Max
};

typedef rstl::reserved_vector< TUniqueId, 1024 > TEntityList;

// What is left of the GameCube game's CStateManager, whose fields and names it mostly keeps. The
// rest is in CStateManager, which runs this through IStateManagerGameLogic.
class CStateManagerGameLogicMP1 : public IStateManagerGameLogic {
public:
  enum ECinematicTimerUpdate { kCTU_NotInCinematics, kCTU_Always }; // the names are guesses

  enum EGameState { kGS_Running, kGS_SoftPaused, kGS_Paused };
  // Guesses, but for the message screen: the GameCube game's EStateManagerTransition.
  enum EPauseScreen {
    kPS_InGame,
    kPS_MapScreen,
    kPS_PauseGame,
    kPS_LogBook,
    kPS_SaveGame,
    kPS_MessageScreen
  };
  enum EBossType {
    kBT_None = -1,
    kBT_ParasiteQueen,
    kBT_Flaahgra,
    kBT_Thardus,
    kBT_OmegaPirate,
    kBT_Ridley,
    kBT_MetroidPrime,
    kBT_MetroidPrimeEssence // has no name of its own
  };
  enum EPlayerDeadAlphaType { kPDA_FirstPerson, kPDA_Ball }; // names are guesses
  enum EInitPhase { kIP_LoadWorld, kIP_LoadFirstArea, kIP_Done };
  enum ECameraFilterStage {
    kCFS_Zero,
    kCFS_One,
    kCFS_Two,
    kCFS_Three,
    kCFS_Four,
    kCFS_Five,
    kCFS_Six,
    kCFS_Seven,
    kCFS_Eight,
    kCFS_Max
  };

  struct SSpaceWarpRequest {
    CVector3f mPosition;
    float mStrength;
  };

  CStateManagerGameLogicMP1();
  ~CStateManagerGameLogicMP1() override;

  uint GetGameLogicType() const override;
  void Initialize(CStateManager& mgr) override;
  bool IsFullyInitialized() const override;
  void GameMainLoop(CStateManager& mgr, CStateManagerUpdateAccess& access, float dt) override;
  void ProcessInput(CStateManager& mgr, const CFinalInput& input) override;
  void UpdateRenderState(CStateManager& mgr) override;
  void OnUnloadAreasForShutdown(CStateManager& mgr) override;
  void Shutdown(CStateManager& mgr) override;
  void AreaLoaded(CStateManager& mgr, TAreaId area) override;
  void OnAllInitialAreasLoaded(CStateManager& mgr) override;
  bool RequiresLegacyGraveyard() override;
  CObjectId GetWorldTransitionAreaId(uint world) const override;
  bool IsPlayerAlive(const CStateManager& mgr) const override;
  bool IsPaused() const override;
  IGameRenderer* GameRenderer() override;
  const IGameRenderer* GetGameRenderer() const override;
  void CreateRenderCommandStates() override;
  void PushRenderCommandStates() override;

  void GameObjectCreated(CStateManager& mgr, CEntityGOC& entity);
  void GameObjectDeleted(CStateManager& mgr, CEntityGOC& entity);
  void InitializeState(CStateManager& mgr, CObjectId world, CObjectId area, CObjectId x);

  void DoDebugDumps();
  void UpdateGameState();
  void UpdateRedundantHintSystem(CStateManager& mgr, float dt);
  void DoPreThinkLogic(CStateManager& mgr, float dt);
  void UpdateSortedLists(CStateManager& mgr);
  void ProcessPlayerInput(CStateManager& mgr);
  void DoTouchLogic(CStateManager& mgr, CStateManagerUpdateAccess& access);
  void DoThinkLogic(CStateManager& mgr, CStateManagerUpdateAccess& access, float dt);
  void DoPostThinkLogic(CStateManager& mgr, float dt);
  void DoUpdateDisplayManager(CStateManager& mgr, CStateManagerUpdateAccess& access, float dt);
  void DoPostCameraMove(CStateManager& mgr, CStateManagerUpdateAccess& access, float dt);
  void UpdateXRay(float dt);
  void UpdateThermal(CStateManager& mgr, float dt);
  void UpdateXRayHints(CStateManager& mgr, float dt);
  void UpdateEscapeSequenceTimer(CStateManager& mgr, float dt);
  void UpdateEnvFx(CStateManager& mgr, float dt);
  void UpdateScreenFxRandom(CStateManager& mgr, float dt);
  void UpdateStreamAudio(float dt);
  void UpdateRoomAcoustics(TAreaId area);
  rstl::single_ptr< ISlot >
  ConnectPostThink(const TFunctorR< void, const float, CStateManager& >& callback);
  void ResetEscapeSequenceTimer(float time);
  bool SpecialSkipCinematic();
  void CreateStandardGameObjects(CStateManager& mgr);
  void SetGameState(EGameState state);

  void EnterMessageScreen(uint message, float time, bool x, const CObjectId& id);
  void SetMessageAfterScreenCounter(uint frames, uint message, float time, const CObjectId& id);
  void SetDesiredPauseScreen(EPauseScreen screen);
  bool CanEnterMapScreen() const;
  bool IsHudMessageActive() const;
  void SetEnergyBarActorInfo(TUniqueId boss, float totalEnergy, EBossType type, bool x);
  const char* GetEnergyBarActorStringId() const;
  void SetBillboardParams(const rstl::string& texture, const CVector2i& extent,
                          const CVector2i& offset);
  void ClearBillboardParams();
  float GetPlayerDeadAlpha(EPlayerDeadAlphaType type) const;

  const CEntityMP1* GetObjectById(TUniqueId id) const;
  CEntityMP1* ObjectById(TUniqueId id);
  const CEntityMP1* GetObjectByIdEvenOutOfLookup(TUniqueId id) const;
  CEntityMP1* ObjectByIdEvenOutOfLookup(TUniqueId id);
  const CEntityMP1* GetObjectByEntityGOC(const CEntityGOC& entity) const;
  CEntityMP1* ObjectByEntityGOC(CEntityGOC& entity);
  const CEntityMP1* GetObjectByEntityGOCEvenOutOfLookup(const CEntityGOC& entity) const;
  CEntityMP1* ObjectByEntityGOCEvenOutOfLookup(CEntityGOC& entity);
  TUniqueId GetIdForScript(const SConnectionTarget& target) const;
  TUniqueId GetIdForScript(CGuid id) const;
  CGuid GetEditorIdForUniqueId(TUniqueId id) const;
  void SendScriptMsg(TUniqueId from, CGuid to, EScriptObjectMessage msg, EScriptObjectState state);
  void DeliverScriptMsg(CEntityMP1* to, TUniqueId from, EScriptObjectMessage msg);
  void DeliverScriptMsg(TUniqueId to, TUniqueId from, EScriptObjectMessage msg);
  void DeleteObjectRequest(TUniqueId id);
  void DeleteObjectRequest(CEntityMP1& entity);
  void AddObjectToSmallLists(CEntityMP1& entity);
  void RemoveObjectFromSmallLists(CEntityMP1& entity);
  void UpdateObjectInLists(CEntityMP1& entity);
  void SetEntityAreaId(CEntityMP1& entity, TAreaId area);
  TGameObjectSmallLists& GameObjectSmallList(EGameObjectListMP1 list); // one for each area
  const TGameObjectSmallLists& GetGameObjectSmallList(EGameObjectListMP1 list) const;
  bool IsAi(const CEntityMP1* entity) const;
  bool ShouldUpdateAi(CStateManager& mgr, const IMP1EntityBaseGOC& entity) const;

  uint GetUpdateCount() const;
  bool IsRandomAvailable() const;
  void SetRandomAvailable(bool available);
  const CSinglePathMazeMP1* GetSinglePathMaze() const;
  CSinglePathMazeMP1* SinglePathMaze();
  void SetSinglePathMaze(rstl::single_ptr< CSinglePathMazeMP1 >&& maze);
  CScriptMailboxMP1* ScriptMailbox();
  const CScriptMailboxMP1* GetScriptMailbox() const;
  const CPlayerStateMP1* GetPlayerState() const;
  CPlayerStateMP1* PlayerState();
  const CActorMP1* GetPlayerPhysicsActor() const;
  CActorMP1* PlayerPhysicsActor();
  const CActorMP1* GetPlayerActor() const;
  CActorMP1* PlayerActor();
  CMapWorldInfoMP1* MapWorldInfo();
  const CMapWorldInfoMP1* GetMapWorldInfo() const;

  bool WorldExists() const;
  TAreaId GetVisAreaId(CStateManager& mgr) const;
  TAreaId GetCurrentAreaId() const;
  CObjectId GetCurrentAreaAssetId() const;
  void SetCurrentAreaId(CObjectId asset, TAreaId area);
  void MarkAreaVisited(CObjectId asset);
  rstl::ncrc_ptr< CAreaGameLogicMP1 > AreaGameLogic(const TAreaId& area) const;
  rstl::ncrc_ptr< const CAreaGameLogicMP1 > GetAreaGameLogic(const TAreaId& area) const;
  rstl::ncrc_ptr< const CAreaGameLogicMP1 > GetAreaGameLogic(const CObjectId& asset) const;
  TAreaId GetAreaIdFromWe2AssetId(const CStateManager& mgr, CObjectId asset) const;
  bool IsAreaFullyLoaded(const TAreaId& area) const;

  rstl::optional_object< CAABox > CalculateObjectBounds(const CActorMP1& actor);
  void UpdateActorInSortedLists(CActorMP1& actor);
  void BuildNearList(TEntityList& out, const CAABox& box, const CMaterialFilterMP1& filter,
                     const CActorMP1* actor) const;
  void BuildNearList(TEntityList& out, const CVector3f& pos, const CVector3f& dir, float length,
                     const CMaterialFilterMP1& filter, const CActorMP1* actor) const;
  void BuildColliderList(TEntityList& out, const CActorMP1& actor, const CAABox& box) const;
  CRayCastResultMP1 RayWorldIntersection(TUniqueId& idOut, const CVector3f& pos,
                                         const CVector3f& dir, float length,
                                         const CIncludeExcludeCollisionFilterMP1& filter,
                                         const TEntityList& list) const;
  CRayCastResultMP1 RayStaticIntersection(const CVector3f& pos, const CVector3f& dir, float length,
                                          const CIncludeExcludeCollisionFilterMP1& filter) const;
  bool LineOfSightTest(const CVector3f& start, const CVector3f& end, const TEntityList& nearList,
                       const CIncludeExcludeCollisionFilterMP1& filter,
                       const CActorMP1* damagee) const;
  bool LineOfSightTest(const CVector3f& start, const CVector3f& end,
                       const CMaterialFilterMP1& filter, const CActorMP1* damagee) const;
  bool LineOfSightTestInternal(const CVector3f& start, const CVector3f& end,
                               const CIncludeExcludeCollisionFilterMP1& filter,
                               const TEntityList& nearList, const CActorMP1* damagee) const;

  bool CanCreateProjectile(TUniqueId owner, EWeaponType type, int max) const;
  void AddWeaponId(TUniqueId owner, EWeaponType type);
  void RemoveWeaponId(TUniqueId owner, EWeaponType type);
  int GetWeaponIdCount(TUniqueId owner, EWeaponType type);

  void ApplyDamageDirectly(CStateManager& mgr, TUniqueId damager, TUniqueId damagee,
                           TUniqueId radiusSender, const CDamageInfoMP1& info, float damage);
  bool ApplyLocalDamage(const CVector3f& pos, const CVector3f& dir, CActorMP1& damagee,
                        float damage, const CDamageInfoMP1& info, TUniqueId sender, bool x);
  void ApplyKnockBack(CStateManager& mgr, CActorMP1& actor, const CDamageInfoMP1& info,
                      const CDamageVulnerabilityMP1& vulnerability, const CVector3f& dir,
                      float dampen);
  void ApplyDamage(CStateManager& mgr, TUniqueId damager, TUniqueId damagee, TUniqueId radiusSender,
                   const CDamageInfoMP1& info, const CMaterialFilterMP1& filter,
                   const CVector3f& knockback, const rstl::optional_object< CVector3f >& position,
                   bool x);
  void ProcessRadiusDamage(CStateManager& mgr, const CActorMP1& damager, CActorMP1& damagee,
                           TUniqueId sender, const CDamageInfoMP1& info,
                           const CMaterialFilterMP1& filter);
  void ApplyDamageToWorld(CStateManager& mgr, TUniqueId sender, const CActorMP1& actor,
                          const CVector3f& pos, const CDamageInfoMP1& info,
                          const CMaterialFilterMP1& filter);
  void TestBombHittingWater(const CActorMP1& bomb, const CVector3f& pos, CActorMP1& water);
  bool CanDamage(const CVector3f& pos, const CActorMP1& damagee, TEntityList& nearList);
  bool CanDamageStaticTest(const CFixedLengthRay& ray,
                           const CIncludeExcludeCollisionFilterMP1& filter);
  void ApplyRadiusDamage(CStateManager& mgr, const CActorMP1& damager, const CVector3f& pos,
                         TUniqueId sender, CActorMP1& damagee, const CDamageInfoMP1& info);
  void ApplyPlayerKnockBackForce(CStateManager& mgr, CPlayerMP1& player, const CVector3f& dir,
                                 float force, float x);
  void InformListeners(const CVector3f& pos, EListenNoiseType type);
  void DoCollisionResponse(CStateManager& mgr, const CCollisionResponseData& data,
                           const CRayCastResultMP1& hit, TUniqueId id, const CDamageInfoMP1& info,
                           bool a, bool b);

  void PreRender(CStateManager& mgr);
  void DrawWorld(CStateManager& mgr);
  void IncrementRenderFrameCount();
  uint GetRenderFrameCount() const;
  const rstl::ncrc_ptr< CDecalContextSceneNodeMPTProxy >& GetDecalManagerMP1() const;
  CGameRenderCommandState* RenderCommandState() const;
  const CGameRenderCommandState* GetRenderCommandState() const;
  CGuiRenderCommandState* GuiRenderCommandState() const;
  const CGuiRenderCommandState* GetGuiRenderCommandState() const;
  void DrawSpaceWarp(const CStateManager& mgr, const CVector3f& pos, float strength, bool now) const;
  void TouchPlayerActor(CStateManager& mgr) const;
  void DisplayPlayerCoord() const;
  void AddDrawableActor(const CActorMP1& actor, const CVector3f& pos, const CAABox& box, float bias,
                        NGameWater::EWaterSortType sort) const;
  void AddDrawableActorParticle(const CActorMP1& actor, const CVector3f& pos, const CAABox& box,
                                float bias, NSceneRenderSort::ESortType sort) const;
  void AddPlaneObject(const CActorMP1& actor, const CPlane& plane, const CAABox& box) const;
  void AddParticleGen(const CParticleGen& gen, float bias) const;
  void AddParticleGenExplicit(const CParticleGen& gen, const CVector3f& pos, const CAABox& box,
                              float bias) const;
  void AddProjectile(const CGameProjectileMP1& projectile) const;
  CFrustumPlanes SetupViewForDraw(const CStateManager& mgr, const CAABox2i& viewport) const;
  void DrawDebugStuff() const;
  void RenderCamerasAndAreaLights() const;
  void DrawE3DeathEffect() const;
  void DrawAdditionalFilters() const;
  float AdjustFogVolumeHeight(float height) const;
  void RecursiveDrawTree(TUniqueId id) const;
  bool RenderLast(const TUniqueId& id);
  bool RenderFirstSorted(const TUniqueId& id);
  bool RenderLastAfterCameraFilters(const TUniqueId& id);
  static void RendererDrawCallback(const void* drawable, const void* context, int type);

  // The game inlines these; the names are the GameCube game's or guesses.
  inline CStateManager* GetStateManager() const { return mStateManager; }
  inline CPlayerMP1* GetPlayer() const { return mPlayer; }
  inline void SetPlayer(CPlayerMP1* player) { mPlayer = player; }
  inline TUniqueId GetPlayerActorHead() const { return mPlayerActorHead; }
  inline void SetPlayerActorHead(TUniqueId id) { mPlayerActorHead = id; }
  inline bool IsInMapScreen() const { return xc10_2_; } // the GameCube game: GetInMapScreen
  inline void SetIsInMapScreen(bool in) { xc10_2_ = in; }
  inline bool IsFullThreat() const { return xc10_5_; }
  inline void SetIsFullThreat(bool full) { xc10_5_ = full; }
  inline bool IsThermalFlagSet() const { return mThermalFlag != 0; } // the name is a guess
  inline bool GetInSaveUI() const { return xc10_3_; } // the GameCube game's name: the game was saved there
  inline void SetInSaveUI(bool in) { xc10_3_ = in; }
  inline TUniqueId GetCinematicSkipObject() const { return mSkipCineSpecialFunc; }
  inline void SetCinematicSkipObject(TUniqueId id) { mSkipCineSpecialFunc = id; }
  inline void SetXc10_1(bool set) { xc10_1_ = set; } // set when the player leaves for another world
  inline bool GetXc10_1() const { return xc10_1_; }
  // The message for the message screen: the GameCube game's names, but for the sound.
  inline uint GetPauseHudMessage() const { return mPauseHudMessage; }
  inline float GetHudMessageTime() const { return mHudMessageTime; }
  inline bool GetPauseHudMessageLargeText() const { return xb24_; }
  inline const CObjectId& GetPauseHudMessageSound() const { return xb28_; }
  inline void IncrementHudMessageFrameCount() { ++xbe4_; }
  inline const rstl::string& GetBillboardTexture() const { return mBillboardTexture; }
  inline const CVector2i& GetBillboardExtent() const { return mBillboardExtent; }
  inline const CVector2i& GetBillboardOffset() const { return mBillboardOffset; }
  inline void SetViewportScale(float x, float y) {
    xb68_ = x;
    xb6c_ = y;
  }
  inline NCameraFilterMP1::CCameraFilterPass& CameraFilterPass(ECameraFilterStage stage) {
    return mCameraFilterPasses[stage];
  }
  inline NCameraFilterMP1::CCameraBlurPass& CameraBlurPass(ECameraFilterStage stage) {
    return mCameraBlurPasses[stage];
  }
  inline rstl::list< TUniqueId >& ActiveFlickerBats() { return mActiveFlickerBats; }
  inline rstl::list< TUniqueId >& ActiveParasites() { return mActiveParasites; }
  inline CStreamedGeometrySceneNodeMPTProxy* GetStreamedGeometry() const {
    return mStreamedGeometry.get();
  }
  inline CStreamedGeometrySceneNodeMPTProxy* GetGuiStreamedGeometry() const {
    return mGuiStreamedGeometry.get();
  }
  inline EPauseScreen GetDesiredPauseScreen() const { return mDesiredPauseScreen; }
  inline CWorldMP1* GetWorld() const { return mWorld.get(); }
  inline CCameraManagerMP1* GetCameraManager() const { return mCameraManager; }
  inline void SetXRayBlurAmount(float amount) { xb54_ = amount; } // the name is a guess
  inline SLMP1::CSortedListManagerMP1* GetSortedListManager() const { return mSortedListManager; }
  inline CWeaponMgrMP1* GetWeaponMgr() const { return mWeaponMgr; }
  inline bool GetAiStopped() const { return mAiStopped; }
  inline void SetAiStopped(bool stopped) { mAiStopped = stopped; }
  inline CFluidPlaneManagerMP1* GetFluidPlaneManager() const { return mFluidPlaneManager; }
  inline uint GetHudMessageFrameCount() const { return xbe4_; } // the GameCube game's name
  inline CEnvFxManagerMP1* GetEnvFxManager() const { return mEnvFxManager; }
  inline float GetEscapeSequenceTimer() const { return mEscapeTimer; }
  inline CVisorEffectManagerMP1* GetVisorEffectManager() const {
    return mVisorEffectManager.get();
  }
  inline CActorModelParticlesMP1* GetActorModelParticles() const { return mActorModelParticles; }
  inline CXRayHintManager* GetXRayHintManager() const { return mXRayHintManager; }
  inline CPortalFrustumManagerMP1* GetPortalFrustumManager() const { return mPortalFrustumManager.get(); }
  inline const CHUDVisorEffectData* GetHUDVisorEffectData() const { return mHudVisorEffect.get(); }
  inline CHUDVisorEffectData* HUDVisorEffectData() { return mHudVisorEffect.get(); }
  inline EGameState GetGameState() const { return mGameState; }
  inline TUniqueId GetBossId() const { return mBossId; }
  inline float GetTotalBossEnergy() const { return mTotalBossEnergy; }
  inline bool GetXb50() const { return xb50_; }
  inline const CFinalInput& GetFinalInput() const { return mFinalInput; }
  inline uint GetDrawToken() const { return mObjectDrawToken; }
  inline uint GetNextDrawToken() const {
    return mObjectDrawToken + 1 != 0 ? mObjectDrawToken + 1 : 1;
  }
  inline int GetThermalFlag() const { return mThermalFlag; }
  inline void AddThermalColdScale2(float scale) { mThermalColdScale2 += scale; }
  inline void SetXc08(float value) { xc08_ = value; } // how much of a flare is left out
  inline TUniqueId GetLastRelayId() const { return xbdc_; }
  inline void SetLastRelayId(TUniqueId id) { xbdc_ = id; }
  inline TUniqueId* GetLastRelayIdPtr() { return &xbdc_; }
  inline TUniqueId GetLastTriggerId() const { return mLastTrigger; }
  inline void SetLastTriggerId(TUniqueId id) { mLastTrigger = id; }

private:
  template < typename T >
  using TNodePtr = rstl::single_ptr< T, NSceneNodeProxy::graveyard_traits >;

  CStateManager* mStateManager;
  uint mRenderFrameCount;
  CPlayerMP1* mPlayer;
  rstl::single_ptr< CWorldMP1 > mWorld;
  rstl::single_ptr< CStateManagerContainer > mContainer; // a static object
  CCameraManagerMP1* mCameraManager;  // from here to the hints, parts of the container
  SLMP1::CSortedListManagerMP1* mSortedListManager;
  CWeaponMgrMP1* mWeaponMgr;
  CFluidPlaneManagerMP1* mFluidPlaneManager;
  CEnvFxManagerMP1* mEnvFxManager;
  CActorModelParticlesMP1* mActorModelParticles;
  CXRayHintManager* mXRayHintManager;
  void* x68_;
  rstl::single_ptr< CVisorEffectManagerMP1 > mVisorEffectManager;
  rstl::single_ptr< CPortalFrustumManagerMP1 > mPortalFrustumManager;
  rstl::single_ptr< CGameRendererMP1 > mRenderer;
  rstl::single_ptr< CGameRenderCommandStateCache > mRenderCommandStates;
  rstl::ncrc_ptr< CGameRenderCommandState > mRenderCommandState;
  rstl::single_ptr< CGuiRenderCommandStateCache > mGuiRenderCommandStates;
  rstl::ncrc_ptr< CGuiRenderCommandState > mGuiRenderCommandState;
  TNodePtr< CStreamedGeometrySceneNodeMPTProxy > mStreamedGeometry;
  TNodePtr< CStreamedGeometrySceneNodeMPTProxy > mGuiStreamedGeometry;
  TNodePtr< CSpaceWarpSceneNodeMPTProxy > mSpaceWarp;
  mutable rstl::growable_reserved_vector< SSpaceWarpRequest, 4 > mSpaceWarps;
  rstl::ncrc_ptr< CDecalContextSceneNodeMPTProxy > mDecalManager;
  rstl::ncrc_ptr< IAudioEnvironmentEvaluator > mRoomAcoustics;
  EGameState mGameState;
  EInitPhase mInitPhase;
  CFinalInput mFinalInput;
  bool x4e0_; // the commands are off for a cinematic
  rstl::array< NCameraFilterMP1::CCameraFilterPass, kCFS_Max > mCameraFilterPasses;
  rstl::array< NCameraFilterMP1::CCameraBlurPass, kCFS_Max > mCameraBlurPasses;
  int mHintIdx;
  int mHintPeriods;
  rstl::string mBillboardTexture;
  CVector2i mBillboardExtent;
  CVector2i mBillboardOffset;
  uint mPauseHudMessage;
  bool xb24_;
  CObjectId xb28_;
  float mEscapeTimer;
  float mEscapeTotalTime;
  float mCurTimeMod900;
  TUniqueId mBossId;
  float mTotalBossEnergy;
  EBossType mBossType;
  bool xb50_;
  float xb54_;
  float mXRayTime;

public:
  float mThermalColdScale1; // guess: the GameCube game's names for the pair behind the visor
  float mThermalColdScale2;

private:
  float mThermalTime;
  float xb68_; // the GameCube game's viewport scale: 1 and 1
  float xb6c_;
  int mThermalFlag;
  TUniqueId mSkipCineSpecialFunc;
  rstl::list< TUniqueId > mActiveFlickerBats;
  rstl::list< TUniqueId > mActiveParasites;
  TUniqueId mPlayerActorHead;
  rstl::single_ptr< CSinglePathMazeMP1 > mCurrentMaze;
  TUniqueId mLastTrigger;
  TUniqueId xbdc_;
  float mHudMessageTime;
  uint xbe4_;
  uint mHudMessageFrames; // -1
  uint xbec_;             // the message shown after them
  float xbf0_;
  CObjectId xbf4_;
  EPauseScreen mDesiredPauseScreen;
  float xc08_; // 1
  mutable uint mObjectDrawToken;
  bool xc10_0_ : 1;
  bool xc10_1_ : 1;
  bool xc10_2_ : 1;
  bool xc10_3_ : 1;
  bool mAiStopped : 1; // guess
  bool xc10_5_ : 1;
  rstl::single_ptr< ISlot > mObjectCreatedConnection;
  rstl::single_ptr< ISlot > mObjectDeletedConnection;
  rstl::single_ptr< CHUDVisorEffectData > mHudVisorEffect;
  TSignalR< void, const float, CStateManager& > mPostThink;
  rstl::reserved_vector< rstl::ncrc_ptr< CGameArea >, 32 > mRenderedAreas;

  friend struct SGameLogicMP1Layout;
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
struct SGameLogicMP1Layout {
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mStateManager, 0x8);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mPlayer, 0x18);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mCameraManager, 0x30);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mVisorEffectManager, 0x70);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mRenderCommandState, 0x90);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mSpaceWarps, 0xd0);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mDecalManager, 0x138);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mGameState, 0x158);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mFinalInput, 0x160);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mCameraFilterPasses, 0x4e4);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mCameraBlurPasses, 0x9f4);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mHintIdx, 0xaf0);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mBillboardTexture, 0xaf8);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mPauseHudMessage, 0xb20);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mEscapeTimer, 0xb38);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mBossType, 0xb4c);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mThermalColdScale1, 0xb5c);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mSkipCineSpecialFunc, 0xb74);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mActiveParasites, 0xba0);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mPlayerActorHead, 0xbc8);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mHudMessageFrames, 0xbe8);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mDesiredPauseScreen, 0xc04);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mObjectCreatedConnection, 0xc18);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mPostThink, 0xc30);
  CHECK_OFFSETOF(CStateManagerGameLogicMP1, mRenderedAreas, 0xc58);
};
#pragma clang diagnostic pop
CHECK_SIZEOF(CStateManagerGameLogicMP1, 0xe60);

// While MP1's game runs, the state manager's game logic is always this one.
inline CStateManagerGameLogicMP1& GameLogicMP1(const CStateManager& mgr) {
  return *static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic());
}
