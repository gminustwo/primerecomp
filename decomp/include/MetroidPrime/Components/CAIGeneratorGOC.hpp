#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CAITaskManager.hpp"
#include "MetroidPrime/CUniqueIdEnumerator.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/PathFinding/CPathFindSearch.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/shared_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrBoolActionPayload;
struct SLdrIntActionPayload;
struct SLdrMinMaxRealActionPayload;
class CAABox;
class CAIGeneratorSelectorGOC;
class CChar;
class CCollidableObject;
class CPhysicsObject;

// Makes creatures as long as there may be more of them: at the places its selectors name, somewhere around it, or at
// the locators of another object, its proxy.
class CAIGeneratorGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAIGeneratorGOC);

  // A locator of the proxy where creatures can come out. The names of the fields are guesses.
  struct SProxyLocatorInfo {
    inline SProxyLocatorInfo(int node, int state)
    : mNode(node)
    , mState(state)
    , mCoords(NewCoords())
    , mPlane(CUnitVector3f(0.f, 1.f, 0.f), 0.f)
    , mEffectTime(0.f)
    , mFacing(0.f)
    , mEffect(-1)
    , mEnabled(true)
    , mUsable(false)
    , mInFront(false) {}

    static inline CCoords* NewCoords() { // its rotation comes later
      CCoords* const coords = NEW CCoords;
      coords->mScale = CVector3f::skOneVector;
      coords->mTranslation = CVector3f::skZeroVector;
      return coords;
    }

    int mNode;
    int mState; // of the character that says whether it is used, -1 for always
    rstl::strong_ptr< CCoords > mCoords;
    CPlane mPlane; // through it, against its direction
    float mEffectTime;
    float mFacing; // how much it looks at the player
    int mEffect;   // which of the effects that announce a creature it has
    bool mEnabled;
    bool mUsable;
    bool mInFront; // of the player
  };

  // The names of these and of the fields are guesses.
  struct STelegraphEffect {
    inline STelegraphEffect()
    : mEffect(-2)
    , mInUse(false) {}

    int mEffect;
    bool mInUse;
  };

  CAIGeneratorGOC(SGOComponentInfo& info, const CGuid& deleterId);
  ~CAIGeneratorGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_IncrementAliveMax(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_OnCreatureDead(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_ResetAndGenerate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetSpawnTimeDelay(CStateManager& mgr, const CScriptMsg& msg,
                                  const SLdrMinMaxRealActionPayload& payload);
  void OnAction_UpdateProxyLocators(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DespawnGenerated(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_DeleteGenerated(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SetAliveMaxToValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Generate(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_EnableLifetimeGenerationLimit(CStateManager& mgr, const CScriptMsg& msg,
                                              const SLdrBoolActionPayload& payload);
  void OnAction_DecrementAliveMax(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void UpdateThinkHandle();
  void CacheSelectorsAndProxy(CStateManager& mgr);
  void ResetSpawnTimerCounters();
  void StopAllProxyLocatorTelegraphEffects(CStateManager& mgr);
  bool Update(CStateManager& mgr, float dt);
  CAIGeneratorSelectorGOC* GetSelector(CStateManager& mgr, int most, int& numActive);
  CAIGeneratorSelectorGOC* GetHighestPrioritySelector(CStateManager& mgr, int most, int& numActive);
  CAIGeneratorSelectorGOC* GetRandomSelector(CStateManager& mgr, int most, int& numActive);
  void UpdateGenerateTransform(CStateManager& mgr);
  bool UpdateProxyInfo(CStateManager& mgr);
  void UpdateGenerateTransformFromProxy(const CStateManager& mgr, int& index);
  bool FindLinkedGenerateTransform(CStateManager& mgr);
  bool FindRandomGenerateTransform(CStateManager& mgr, float shortest, float longest);
  void GenerateAI(CStateManager& mgr, CAIGeneratorSelectorGOC* selector);
  CVector3f FindClosestPotentialTarget(const CStateManager& mgr, const CVector3f&) const;
  void SetupDeleters(CStateManager& mgr, const NGeneration::SGenerateOptions& options,
                     const rstl::memory_array< const TUniqueId >& set);
  void PlayProxyLocatorLaunchEffect(CStateManager& mgr);
  TUniqueId GetNextSpawnJumpWaypointId(CStateManager& mgr, const CTransform4f& place);
  void UpdatePhysicsProxyActiveState(CStateManager& mgr, bool active);
  int NumCanGenerate() const;
  void SetupCreatureProxy(CStateManager& mgr, const CEntityGOC& proxy);
  void SetupPlayerProxy(CStateManager& mgr, const CEntityGOC& proxy);
  bool PhysicsProxyIsWithinCameraFrustum(const CStateManager& mgr, const CCollidableObject& object,
                                         const CTransform4f& xf) const;
  bool LocationPassesPlayerAngleTest(const CStateManager& mgr, const CVector3f& position) const;
  bool LocationPassesDistanceTests(const CStateManager& mgr, const CPhysicsObject& proxy, const CTransform4f& xf) const;
  bool LocationPassesCollisionTest(const CStateManager& mgr, const CPhysicsObject& proxy, const CTransform4f& xf) const;
  CVector3f GetProxyPosition(const CStateManager& mgr) const;
  void UpdateProxyLocatorTelegraphEffects(CStateManager& mgr, float dt);
  void StopProxyLocatorTelegraphEffectOnNode(CStateManager& mgr, SProxyLocatorInfo& locator);
  void CacheProxyLocatorNodeIds(const CStateManager& mgr);
  void FindShortestNonPlayerCharacterDistance(const CStateManager& mgr, const CAABox& box,
                                              rstl::optional_object< float >& distance) const;
  void FindPlayerCharacterDistance(const CStateManager& mgr, const CAABox& box,
                                   rstl::optional_object< float >& distance) const;
  CQuaternion GetProxyRotation(const CStateManager& mgr) const;
  void DeleteGenerated(CStateManager& mgr);
  void Reset(CStateManager& mgr);
  float GetTimeInterval(CStateManager& mgr);
  void PreGenerate(CStateManager& mgr) const;
  void SetGenerationEnabled(CStateManager& mgr, bool enabled);
  bool HasActiveDeleter(const CStateManager& mgr) const;
  void ConnectOnCreatureDead(const TFunctorR< void, CStateManager& >& callback);
  void SetSpawnTimeDelayRange(float shortest, float longest);
  void ResetSpawnTimeDelayRange();

private:
  TFrameSignal::slot mThinkSlot;
  rstl::vector< TUniqueId > mSelectors;
  rstl::vector< TUniqueId >::iterator mNextSelector;
  rstl::vector< TFunctorR< void, CStateManager& > > mOnCreatureDead;
  TUniqueId mProxy;
  rstl::vector< SProxyLocatorInfo > mProxyLocators;
  rstl::optional_object< CVector3f > mProxyPosition; // as it was the last time
  rstl::optional_object< CQuaternion > mProxyRotation;
  rstl::vector< CGuid > mObjects; // everything that its selectors make copies of
  CGuid mDeleterId;
  ushort mGeneration;
  CAIGeneratorSelectorGOC* mSelector;
  rstl::growable_reserved_vector< CTransform4f, 16 > mPlaces; // where the next one goes, once that is found
  rstl::vector< TUniqueId > mSpawnJumpWaypoints;
  rstl::vector< TUniqueId > mPossibleWaypoints;
  rstl::optional_object< CUniqueIdEnumerator > mLocations;
  TUniqueId mLocationsSelector; // whose they are
  rstl::single_ptr< CPathFindSearch > mPathFind;
  rstl::optional_object< CAITaskRequest > mTask;
  int mNumGenerated;
  int mNumAlive;
  int mMostAlive;
  int mProxyLocator; // the one it uses, -1 for none
  float mTime;       // since the last one
  float mTimeSinceSearch;
  float mInterval; // less than 0: not chosen yet
  float mShortestDelay;
  float mLongestDelay;
  float mPlayerAngle;
  float mPlayerDistance;
  float mCreatureDistance;
  int mLaunchEffect;
  rstl::vector< STelegraphEffect > mTelegraphEffects;
  bool mGenerating;
  bool mFacePlayer;
  bool mLimited; // to a number of creatures in all
  bool mProxyMoved;
  bool mTestPlayerAngle;
};
CHECK_SIZEOF(CAIGeneratorGOC, 0x500);
