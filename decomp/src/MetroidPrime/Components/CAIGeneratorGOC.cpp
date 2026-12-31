#include "MetroidPrime/Components/CAIGeneratorGOC.hpp"

#include "Collision/CCollidableObject.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/Animation/CCharPose.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CFixedLengthRay.hpp"
#include "Kyoto/Math/CFrustumPlanes.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameInstanceState.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAIGeneratorSelectorGOC.hpp"
#include "MetroidPrime/Components/CCreatureBaseGOC.hpp"
#include "MetroidPrime/Components/CCreatureDespawnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureSpawnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CGeneratorDeleterGOC.hpp"
#include "MetroidPrime/Components/CObjectSelectorGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NAIGeneratorSelector.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/NCreatureEffects.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/PathFinding/NPathFind.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/SGenerateOptions.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIGenerator.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAIGeneratorSelector.hpp"
#include "MetroidPrime/ScriptLoader/SLdrBoolActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureSpawnBehavior.hpp"
#include "MetroidPrime/ScriptLoader/SLdrGeneratorDeleter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxRealActionPayload.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"
#include "rstl/algorithm.hpp"

static const NScriptMsg::EScriptLink skSL_SpawnJump = {0x188eb58d};
static const NScriptMsg::EScriptLink skSL_Selector = {0x7506ca25};
static const NScriptMsg::EScriptLink skSL_Proxy = {0xc8127d67};
static const NScriptMsg::EScriptEvent skSE_Generated = {0x84b85c2f};
static const NScriptMsg::EScriptEvent skSE_CreatureDead = {0xef69440c};
static const NScriptMsg::EScriptEvent skSE_LimitReached = {0x2f8998fe};
static const NScriptMsg::EScriptEvent skSE_AllDead = {0x70ffc10f};
static const NScriptMsg::EScriptAction skSA_OnCreatureDead = {0xd5cff3a4};
static const NScriptMsg::EScriptAction skSA_DeactivateComponent = {'ICMP'};
static const EGOComponentType skCT_DynamicActorCollision = EGOComponentType(0x21c57d2b);
static const EGOComponentType skCT_CreatureHealth = EGOComponentType(0x81519976);
static const EGOComponentType skCT_CreatureSpawnBehavior = EGOComponentType(0xc1c02476);
static const EGOComponentType skCT_CreatureDespawnBehavior = EGOComponentType(0x52bfd9ad);
static const float skLookAtEpsilon = 1.9073486e-06f;
static const float skAboveFloor = 0.002f;
static const int skMostAlive = 100;

// These are inline in the game, and their names are guesses.
static inline CVector3f PlayerPosition(const CStateManager& mgr) {
  const CEntityGOC* const player = mgr.GameData()->GetPlayer();
  return player != nullptr ? player->Placement().mTranslation : CVector3f::skZeroVector;
}
static inline CChar* CharacterOf(CStateManager& mgr, TUniqueId id) {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return nullptr;
  }
  IRenderMethod* const render = component->EntityGOC()->FirstRenderMethod(mgr);
  return render != nullptr ? render->Character() : nullptr;
}
static inline const CChar* GetCharacterOf(const CStateManager& mgr, TUniqueId id) {
  const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
  if (component == nullptr || component->EntityGOC() == nullptr) {
    return nullptr;
  }
  const IRenderMethod* const render = component->EntityGOC()->GetFirstRenderMethod(mgr);
  return render != nullptr ? render->GetCharacter() : nullptr;
}
inline bool CCreatureSpawnBehaviorGOC::CanUseSpawnJumpWaypoint() const {
  return Properties< SLdrCreatureSpawnBehavior >().x23_;
}
static inline void Connect(SConnectionList& connections, NScriptMsg::EScriptEvent event,
                           NScriptMsg::EScriptAction action, TUniqueId target) {
  connections.push_back(SConnection(event, action, SConnectionTarget(kInvalidEditorId, target)));
}

COMPONENT_CASTS_SOURCE(CAIGeneratorGOC, 0xac073df4)

COMPONENT_TYPE_SOURCE(CAIGeneratorGOC, 0xac073df4)

COMPONENT_INTERFACE_SOURCE(CAIGeneratorGOC, 0xac073df4)

void CAIGeneratorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0xb6f41ae:
    OnAction_Generate(mgr, msg);
    break;
  case 0x1061e25a:
    OnAction_UpdateProxyLocators(mgr, msg);
    break;
  case 0x1a2ba07c:
    OnAction_IncrementAliveMax(mgr, msg);
    break;
  case 0x2ce88594:
    OnAction_DeleteGenerated(mgr, msg);
    break;
  case 0x3f7b328b:
    OnAction_DespawnGenerated(mgr, msg);
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4739c796:
    OnAction_SetSpawnTimeDelay(mgr, msg, PayloadOf< SLdrMinMaxRealActionPayload >(msg));
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0x5a97d0d3:
    OnAction_Stop(mgr, msg);
    break;
  case 0x636d89c7:
    OnAction_DecrementAliveMax(mgr, msg);
    break;
  case 0x7bb2422f:
    OnAction_EnableLifetimeGenerationLimit(mgr, msg, PayloadOf< SLdrBoolActionPayload >(msg));
    break;
  case 0x7bdcd228:
    OnAction_Reset(mgr, msg);
    break;
  case 0x9753a9e9:
    OnAction_SetAliveMaxToValue(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0xb2038dd8:
    OnAction_ResetAndGenerate(mgr, msg);
    break;
  case 0xd5cff3a4:
    OnAction_OnCreatureDead(mgr, msg);
    break;
  }
}

COMPONENT_SIZE(CAIGeneratorGOC)

void CAIGeneratorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  StopAllProxyLocatorTelegraphEffects(mgr);
  mThinkSlot.Disconnect();
  mPathFind->SetArea(-1);
  if (mTask.valid()) {
    mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mTask);
  }
  DeleteGenerated(mgr);
}

void CAIGeneratorGOC::OnAction_Generate(CStateManager& mgr, const CScriptMsg& msg) {
  SetGenerationEnabled(mgr, true);
}

void CAIGeneratorGOC::OnAction_Stop(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    mGenerating = false;
    mThinkSlot.SetActive(false);
    StopAllProxyLocatorTelegraphEffects(mgr);
  }
}

void CAIGeneratorGOC::OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg) {
  Reset(mgr);
}

void CAIGeneratorGOC::OnAction_ResetAndGenerate(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    Reset(mgr);
    mGenerating = true;
    UpdateThinkHandle();
    PreGenerate(mgr);
  }
}

void CAIGeneratorGOC::OnAction_DeleteGenerated(CStateManager& mgr, const CScriptMsg& msg) {
  DeleteGenerated(mgr);
}

void CAIGeneratorGOC::OnAction_DespawnGenerated(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  for (const CGuid& object : mObjects) {
    const CUniqueIdEnumerator::TRange made = objects.GetUniqueIdListForEditorId(object);
    for (TEditorIdMap::const_iterator it = made.first; it != made.second; ++it) {
      CEntityGOC* const entity = CEntityGOC::CastToPtr(objects.ComponentByIdEvenIfInLimbo(it->second));
      if (entity == nullptr || entity->GetGeneration().mGeneratorId != GetEntityUniqueId()) {
        continue;
      }
      const TUniqueId id = entity->GetFirstComponentByComponentType(skCT_CreatureDespawnBehavior);
      if (id != kInvalidUniqueId) {
        if (CCreatureDespawnBehaviorGOC* const despawn =
                static_cast< CCreatureDespawnBehaviorGOC* >(objects.ComponentById(id))) {
          despawn->SetShouldDespawn();
        }
      }
    }
  }
}

void CAIGeneratorGOC::OnAction_EnableLifetimeGenerationLimit(CStateManager& mgr, const CScriptMsg& msg,
                                                             const SLdrBoolActionPayload& payload) {
  mLimited = payload.x8_;
  UpdateThinkHandle();
}

void CAIGeneratorGOC::OnAction_OnCreatureDead(CStateManager& mgr, const CScriptMsg& msg) {
  if (mNumAlive > 0) {
    --mNumAlive;
    for (TFunctorR< void, CStateManager& > callback : mOnCreatureDead) {
      callback(mgr);
    }
    QueueScriptMsgs(skSE_CreatureDead, mgr);
    if (NumCanGenerate() <= 0 && mNumAlive == 0) {
      QueueScriptMsgs(skSE_AllDead, mgr);
    }
  }
}

void CAIGeneratorGOC::OnAction_UpdateProxyLocators(CStateManager& mgr, const CScriptMsg& msg) {
  UpdateProxyInfo(mgr);
}

void CAIGeneratorGOC::OnAction_IncrementAliveMax(CStateManager& mgr, const CScriptMsg& msg) {
  mMostAlive = CMath::Clamp(0, mMostAlive + 1, skMostAlive);
}

void CAIGeneratorGOC::OnAction_DecrementAliveMax(CStateManager& mgr, const CScriptMsg& msg) {
  mMostAlive = CMath::Clamp(0, mMostAlive - 1, skMostAlive);
}

void CAIGeneratorGOC::OnAction_SetAliveMaxToValue(CStateManager& mgr, const CScriptMsg& msg,
                                                  const SLdrIntActionPayload& payload) {
  mMostAlive = CMath::Clamp(0, int(payload.x8_), skMostAlive);
}

void CAIGeneratorGOC::OnAction_SetSpawnTimeDelay(CStateManager& mgr, const CScriptMsg& msg,
                                                 const SLdrMinMaxRealActionPayload& payload) {
  SetSpawnTimeDelayRange(payload.mMinMaxDouble.mMin, payload.mMinMaxDouble.mMax);
}

CAIGeneratorGOC::CAIGeneratorGOC(SGOComponentInfo& info, const CGuid& deleterId)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAIGeneratorGOC::Think)
, mNextSelector(nullptr)
, mProxy(kInvalidUniqueId)
, mDeleterId(deleterId)
, mGeneration(0)
, mSelector(nullptr)
, mLocationsSelector(kInvalidUniqueId)
, mNumGenerated(0)
, mNumAlive(0)
, mMostAlive(Properties< SLdrAIGenerator >().xa0_)
, mProxyLocator(-1)
, mTime(0.f)
, mTimeSinceSearch(2.f)
, mInterval(-1.f)
, mShortestDelay(Properties< SLdrAIGenerator >().mMinMaxDouble.mMin)
, mLongestDelay(Properties< SLdrAIGenerator >().mMinMaxDouble.mMax)
, mPlayerAngle(Properties< SLdrAIGenerator >().xb8_)
, mPlayerDistance(Properties< SLdrAIGenerator >().xb0_)
, mCreatureDistance(Properties< SLdrAIGenerator >().xb4_)
, mLaunchEffect(-2)
, mGenerating(Properties< SLdrAIGenerator >().xcc_)
, mFacePlayer(true)
, mLimited(Properties< SLdrAIGenerator >().xcd_)
, mProxyMoved(false)
, mTestPlayerAngle(Properties< SLdrAIGenerator >().xd4_) {}

void CAIGeneratorGOC::Think(CStateManager& mgr, float dt) {
  if (mGenerating) {
    bool generated = Update(mgr, dt);
    if (Properties< SLdrAIGenerator >().xd3_) {
      while (generated) {
        generated = Update(mgr, dt);
      }
      mGenerating = false;
      mThinkSlot.SetActive(false);
    }
  }
}

CAIGeneratorGOC::~CAIGeneratorGOC() {}

void CAIGeneratorGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  FindLinkedObjects(mgr.GetObjectManager(), skSL_SpawnJump, mSpawnJumpWaypoints);
  mPossibleWaypoints.reserve(mSpawnJumpWaypoints.size());
  const int effects = Properties< SLdrAIGenerator >().x68_.size();
  mTelegraphEffects.reserve(effects);
  for (int i = 0; i < effects; ++i) {
    mTelegraphEffects.push_back(STelegraphEffect());
  }
}

void CAIGeneratorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  UpdateThinkHandle();
}

void CAIGeneratorGOC::UpdateThinkHandle() {
  mThinkSlot.SetActive(mGenerating && IsReallyActive() &&
                       (!mLimited || mNumGenerated < Properties< SLdrAIGenerator >().x9c_));
}

void CAIGeneratorGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  CacheSelectorsAndProxy(mgr);
  mPathFind.reset(NEW CPathFindSearch(mgr.AreaManager()->PathFindAreaManager(), GetEntityUniqueId(), 1,
                                      CPathFindSearch::TObstructions(), CPathFindSearch::TObstructions(), 1.f, 1.f, 2.f,
                                      2.f, 8.f, 0.5f, 3.5f, -3.5f, 5.f, 5.f, 100.f, 10.f, 1, EPathFindBuilderType(0), 0,
                                      CPFRegion::ERootPosition(0), 0.f, CPFArea::ENearGroundCheckFilter(0), 0.f));
  if (const CPFArea* const area = NPathFind::CPFAreaFromGameArea(*EntityGOC()->GetArea())) {
    mPathFind->SetArea(area->GetIndex());
  }
  ResetSpawnTimerCounters();
}

void CAIGeneratorGOC::CacheSelectorsAndProxy(CStateManager& mgr) {
  const SScriptLinkList& links = GetLinks();
  int count = 0;
  for (const SScriptLink& link : links) {
    if (link.mLink == skSL_Selector) {
      ++count;
    }
  }
  mSelectors.reserve(count);
  CStateManagerObject& objects = mgr.ObjectManager();
  int numObjects = 0;
  float probability = 0.f;
  for (const SScriptLink& link : links) {
    if (link.mLink == skSL_Selector) {
      const TUniqueId target = objects.GetUniqueIdForConnection(link.mTarget);
      if (target == kInvalidUniqueId) {
        continue;
      }
      const CGameObjectComponent* const object = objects.GetComponentById(target);
      if (object == nullptr || object->EntityGOC() == nullptr) {
        continue;
      }
      const TUniqueId id =
          object->EntityGOC()->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x55960d16));
      if (const CAIGeneratorSelectorGOC* const selector =
              CAIGeneratorSelectorGOC::CastToConstPtr(objects.GetComponentById(id))) {
        mSelectors.push_back(id);
        numObjects += selector->GetObjects().size();
        probability += selector->GetProperties().x50_;
      }
    } else if (link.mLink == skSL_Proxy) {
      const TUniqueId target = objects.GetUniqueIdForConnection(link.mTarget);
      if (target == kInvalidUniqueId) {
        continue;
      }
      if (const CEntityGOC* const proxy = NGOCUtils::GetRepresentativeEntity(target, mgr)) {
        if (proxy->HasAnyFlag(0x100)) {
          SetupCreatureProxy(mgr, *proxy);
        } else if (proxy->IsPlayer()) {
          SetupPlayerProxy(mgr, *proxy);
        }
      }
    }
  }
  if (Properties< SLdrAIGenerator >().mAIGeneratorSelectionMethod == 0) {
    rstl::sort(mSelectors.begin(), mSelectors.end(), NAIGeneratorSelector::SSortByAIGeneratorSelectorPriority(mgr));
  }
  mNextSelector = mSelectors.begin();
  mObjects.reserve(numObjects);
  const float scale = probability > 0.f ? FastReciprocalF(probability) : 0.f;
  float start = 0.f;
  for (const TUniqueId id : mSelectors) {
    if (CAIGeneratorSelectorGOC* const selector = CAIGeneratorSelectorGOC::CastToPtr(objects.ComponentById(id))) {
      mObjects.insert_into(mObjects.end(), selector->GetObjects().size(), selector->GetObjects().begin());
      if (scale != 0.f) {
        start = selector->SetNormalizedProbabilityRange(start, scale);
      }
    }
  }
}

void CAIGeneratorGOC::ResetSpawnTimerCounters() {
  mTime = 0.f;
  mTimeSinceSearch = 2.f;
  mInterval = -1.f;
}

void CAIGeneratorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
  if (!IsReallyActive()) {
    if (mTask.valid()) {
      mgr.GameInstanceState()->AITaskMgr(mgr).CancelRequest(*mTask);
    }
    StopAllProxyLocatorTelegraphEffects(mgr);
  }
}

void CAIGeneratorGOC::StopAllProxyLocatorTelegraphEffects(CStateManager& mgr) {
  for (SProxyLocatorInfo& locator : mProxyLocators) {
    StopProxyLocatorTelegraphEffectOnNode(mgr, locator);
  }
}

bool CAIGeneratorGOC::Update(CStateManager& mgr, float dt) {
  if (!mProxyLocators.empty()) {
    const CVector3f position = GetProxyPosition(mgr);
    const CQuaternion rotation = GetProxyRotation(mgr);
    if (!mProxyPosition.valid() || !mProxyRotation.valid() || !(*mProxyPosition == position) ||
        !(*mProxyRotation == rotation)) {
      mProxyMoved = true;
      mProxyPosition = position;
      mProxyRotation = rotation;
      StopAllProxyLocatorTelegraphEffects(mgr);
    } else if (mProxyMoved) {
      mProxyMoved = false;
      UpdateProxyInfo(mgr);
    }
    if (mGenerating && !mProxyMoved) {
      UpdateProxyLocatorTelegraphEffects(mgr, dt);
    }
  }
  const SLdrAIGenerator& properties = Properties< SLdrAIGenerator >();
  int most = mMostAlive - mNumAlive;
  if (mLimited) {
    most = CMath::FastMin(properties.x9c_ - mNumGenerated, most);
  }
  if (most < 1) {
    return false;
  }
  if (!properties.xd3_) {
    mTime += dt;
    mTimeSinceSearch += dt;
    if (mTime <= GetTimeInterval(mgr) || mTimeSinceSearch <= 2.f) {
      return false;
    }
  }
  if (mPlaces.empty()) {
    int numActive = 0;
    switch (properties.mAIGeneratorSelectionMethod) {
    case 0:
      mSelector = GetHighestPrioritySelector(mgr, most, numActive);
      break;
    case 1:
      mSelector = GetRandomSelector(mgr, most, numActive);
      break;
    case 2:
      mSelector = GetSelector(mgr, most, numActive);
      break;
    default:
      break;
    }
    if (mSelector == nullptr) {
      return false;
    }
    UpdateGenerateTransform(mgr);
    if (mPlaces.empty() && mSelector != nullptr && mProxyLocators.empty()) {
      mTimeSinceSearch = 0.f;
      return false;
    }
  } else {
    if (!properties.xd3_ && (!mTask.valid() || mTask->IsExpired(mgr))) {
      mTask = mgr.GameInstanceState()->AITaskMgr(mgr).RequestTimeRange(GetEntityUniqueId(), mgr, EAITaskType(7), 0.f,
                                                                       1.f, 2);
    }
    if (properties.xd3_ || (mTask.valid() && mTask->TryExecute(mgr))) {
      GenerateAI(mgr, mSelector);
      mPlaces.clear();
    }
  }
  return true;
}

CAIGeneratorSelectorGOC* CAIGeneratorGOC::GetSelector(CStateManager& mgr, int most, int& numActive) {
  for (int i = 0; i < mSelectors.size(); ++i) {
    const TUniqueId id = *mNextSelector;
    ++mNextSelector;
    if (mNextSelector == mSelectors.end()) {
      mNextSelector = mSelectors.begin();
    }
    CAIGeneratorSelectorGOC* const selector = CAIGeneratorSelectorGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
    if (selector != nullptr && selector->IsReallyActive()) {
      ++numActive;
      if (!selector->IsUsedUp() && selector->GetNumToGenerate(most) > 0) {
        return selector;
      }
    }
  }
  return nullptr;
}

CAIGeneratorSelectorGOC* CAIGeneratorGOC::GetHighestPrioritySelector(CStateManager& mgr, int most, int& numActive) {
  for (const TUniqueId id : mSelectors) {
    CAIGeneratorSelectorGOC* const selector = CAIGeneratorSelectorGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
    if (selector != nullptr && selector->IsReallyActive()) {
      ++numActive;
      if (!selector->IsUsedUp() && selector->GetNumToGenerate(most) > 0) {
        return selector;
      }
    }
  }
  return nullptr;
}

CAIGeneratorSelectorGOC* CAIGeneratorGOC::GetRandomSelector(CStateManager& mgr, int most, int& numActive) {
  const float number = EntityGOC()->GetArea()->Random().Float();
  for (const TUniqueId id : mSelectors) {
    CAIGeneratorSelectorGOC* const selector = CAIGeneratorSelectorGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
    if (selector != nullptr && selector->IsReallyActive()) {
      ++numActive;
      if (!selector->IsUsedUp() && selector->HasProbability(number) && selector->GetNumToGenerate(most) > 0) {
        return selector;
      }
    }
  }
  return nullptr;
}

void CAIGeneratorGOC::UpdateGenerateTransform(CStateManager& mgr) {
  mFacePlayer = mSelector->GetProperties().x5d_;
  if (!mProxyLocators.empty()) {
    mFacePlayer = false;
    if (mProxyMoved) {
      UpdateProxyInfo(mgr);
    }
    UpdateGenerateTransformFromProxy(mgr, mProxyLocator);
  } else if (!FindLinkedGenerateTransform(mgr)) {
    const SLdrAIGenerator& properties = Properties< SLdrAIGenerator >();
    if (!properties.xd5_) {
      mFacePlayer = true;
      FindRandomGenerateTransform(mgr, AsReal(properties.xa4_), properties.xa8_);
    }
  }
}

bool CAIGeneratorGOC::UpdateProxyInfo(CStateManager& mgr) {
  int count = 0;
  const CChar* const character = GetCharacterOf(mgr, mProxy);
  if (character != nullptr) {
    for (SProxyLocatorInfo& locator : mProxyLocators) {
      locator.mUsable = false;
      if (locator.mNode == -1) {
        continue;
      }
      locator.mEnabled = locator.mState == -1 || character->GetPose().GetStateBit(locator.mState);
      if (!locator.mEnabled) {
        continue;
      }
      ++count;
      const CTransform4f xf = character->GetTransform(locator.mNode);
      const CVector3f position = xf.GetTranslation();
      CVector3f direction = xf.GetColumn(2);
      locator.mCoords->mTranslation = position;
      const float distance = Properties< SLdrAIGenerator >().xc8_;
      locator.mCoords->mRotation = CQuaternion::FromMatrix(
          CTransform4f::LookAt(position, position + direction * distance, CVector3f::skUpVector, skLookAtEpsilon));
      direction.SetY(0.f);
      direction.Normalize();
      const CVector3f point = direction * Properties< SLdrAIGenerator >().xc8_ + position;
      const CUnitVector3f normal(-direction.GetX(), -direction.GetY(), -direction.GetZ());
      locator.mPlane = CPlane(normal, CVector3f::Dot(point, normal));
    }
  }
  return count > 0;
}

void CAIGeneratorGOC::UpdateGenerateTransformFromProxy(const CStateManager& mgr, int& index) {
  if (mProxy != kInvalidUniqueId) {
    mgr.GetObjectManager().GetComponentById(mProxy);
  }
  const CVector3f player = PlayerPosition(mgr);
  int usable = 0;
  int inFront = 0;
  for (SProxyLocatorInfo& locator : mProxyLocators) {
    if (locator.mNode == -1) {
      continue;
    }
    locator.mUsable = false;
    locator.mInFront = false;
    locator.mFacing = -10.f;
    if (!locator.mEnabled) {
      continue;
    }
    const CTransform4f xf = locator.mCoords->mRotation.BuildTransform4f(locator.mCoords->mTranslation);
    const CVector2f forward = CVector2f(xf.Get(0, 2), xf.Get(2, 2)).AsNormalizedOrZero();
    const CVector2f toPlayer =
        CVector2f(player.GetX() - xf.Get(0, 3), player.GetZ() - xf.Get(2, 3)).AsNormalizedOrZero();
    locator.mFacing = toPlayer.GetX() * forward.GetX() + toPlayer.GetY() * forward.GetY();
    if (CVector2f::IsAngleBetweenLessThan(forward, toPlayer,
                                          CRelAngle::FromDegrees(Properties< SLdrAIGenerator >().xc4_))) {
      if (locator.mPlane.GetConstant() <= CVector3f::Dot(player, locator.mPlane.GetNormal())) {
        continue;
      }
      ++inFront;
      locator.mInFront = true;
    }
    ++usable;
    locator.mUsable = true;
  }
  index = -1;
  if (usable > 0) {
    if (inFront < 1) {
      float best = -10.f;
      for (int i = 0; i < mProxyLocators.size(); ++i) {
        if (mProxyLocators[i].mUsable && mProxyLocators[i].mFacing > best) {
          index = i;
          best = mProxyLocators[i].mFacing;
        }
      }
    } else {
      int left = EntityGOC()->GetArea()->Random().RangeI(0, inFront - 1);
      for (int i = 0; i < mProxyLocators.size(); ++i) {
        if (mProxyLocators[i].mUsable && mProxyLocators[i].mInFront) {
          if (left == 0) {
            index = i;
            break;
          }
          --left;
        }
      }
    }
    if (index != -1) {
      const CCoords& coords = *mProxyLocators[index].mCoords;
      mPlaces.push_back(coords.mRotation.BuildTransform4f(coords.mTranslation));
    }
  }
}

bool CAIGeneratorGOC::FindLinkedGenerateTransform(CStateManager& mgr) {
  const int numLocations = mSelector->GetNumLocations();
  if (numLocations == 0) {
    return false;
  }
  CStateManagerObject& objects = mgr.ObjectManager();
  for (int i = 0; i < numLocations; ++i) {
    const TUniqueId id = mSelector->GetUniqueId();
    if (!mLocations.valid() || !mLocations->HasNext() || id != mLocationsSelector) {
      mLocations = mSelector->NextLocationEnumerator(mgr);
      mLocationsSelector = id;
    }
    if (!mLocations.valid()) {
      continue;
    }
    for (ulong left = mLocations->RemainingCount(); left != 0; --left) {
      const CGameObjectComponent* place = CEntityGOC::CastToConstPtr(objects.GetComponentById(mLocations->GetNext()));
      if (place != nullptr) {
        const TUniqueId selectorId = static_cast< const CEntityGOC* >(place)->GetFirstComponentByInterfaceType(
            objects, EComponentInterfaceType(0xed02de02));
        if (CObjectSelectorGOC* const selector = CObjectSelectorGOC::CastToPtr(objects.ComponentById(selectorId))) {
          place = objects.GetComponentById(selector->Select(mgr));
        }
      }
      if (place == nullptr || !place->IsReallyActive()) {
        continue;
      }
      const CPhysicsObject* const proxy = mgr.PhysicsWorld()->PhysicsObjectById(mSelector->GetCollisionProxy());
      if (proxy == nullptr) {
        continue;
      }
      const SLdrAIGenerator& properties = Properties< SLdrAIGenerator >();
      CTransform4f xf = place->EntityGOC()->Placement().mTransform;
      CVector3f position = xf.GetTranslation();
      if (properties.xce_) {
        const float height = properties.xac_;
        position.SetY(position.GetY() + height);
        const CFixedLengthRay ray(position, CUnitVector3f(0.f, -1.f, 0.f), height + height);
        NPhysicsCollision::SRayResult result;
        if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, *proxy->GetState().GetCollisionFilter(),
                                               result) != 0) {
          if (!NCollisionUtils::is_floor(result.mMaterial, CUnitVector3f(result.mNormal.GetX(), result.mNormal.GetY(),
                                                                         result.mNormal.GetZ()))) {
            continue;
          }
          position = ray.GetDirection() * result.mDistance + ray.GetStart();
        }
      }
      const SLdrAIGeneratorSelector& selection = mSelector->GetProperties();
      position.SetY(position.GetY() + AsReal(selection.x54_) + skAboveFloor);
      xf.SetTranslation(position);
      if (selection.x5d_ || selection.x5f_) {
        const CVector3f player = PlayerPosition(mgr);
        if (selection.x5f_ && !CVector2f::IsAngleBetweenLessThan(
                                  CVector2f(xf.Get(0, 2), xf.Get(2, 2)),
                                  CVector2f(player.GetX() - position.GetX(), player.GetZ() - position.GetZ()),
                                  CRelAngle::FromDegrees(selection.x58_))) {
          continue;
        }
        if (selection.x5d_) {
          xf = CTransform4f::LookAt(position, player, CVector3f::skUpVector, skLookAtEpsilon);
        }
      }
      if (properties.xd1_ && !PhysicsProxyIsWithinCameraFrustum(mgr, *proxy->GetState().GetCollisionObject(), xf)) {
        continue;
      }
      if (LocationPassesPlayerAngleTest(mgr, position) && LocationPassesDistanceTests(mgr, *proxy, xf) &&
          LocationPassesCollisionTest(mgr, *proxy, xf)) {
        mPlaces.push_back(xf);
        return true;
      }
    }
  }
  return false;
}

bool CAIGeneratorGOC::FindRandomGenerateTransform(CStateManager& mgr, float shortest, float longest) {
  const CPhysicsObject* const proxy = mgr.PhysicsWorld()->PhysicsObjectById(mSelector->GetCollisionProxy());
  if (proxy == nullptr) {
    return false;
  }
  CTransform4f xf;
  bool found = false;
  for (int i = 0; i < 10 && !found; ++i) {
    CVector3f position = GetProxyPosition(mgr);
    CRandom16& random = EntityGOC()->GetArea()->Random();
    const float angle = random.RangeDelta(0.f, 6.2831855f);
    const float x = -__builtin_cosf(angle);
    const float z = __builtin_sinf(angle);
    position += CVector3f(x, 0.f, z) * random.RangeF(shortest, longest);
    const float height = Properties< SLdrAIGenerator >().xac_;
    position.SetY(position.GetY() + height);
    const CFixedLengthRay ray(position, CUnitVector3f(0.f, -1.f, 0.f), height + height);
    NPhysicsCollision::SRayResult result;
    if (NPhysicsCollision::RayIntersection(*mgr.PhysicsWorld(), ray, *proxy->GetState().GetCollisionFilter(), result) !=
        0) {
      if (!NCollisionUtils::is_floor(
              result.mMaterial, CUnitVector3f(result.mNormal.GetX(), result.mNormal.GetY(), result.mNormal.GetZ()))) {
        continue;
      }
      position = ray.GetDirection() * result.mDistance + ray.GetStart();
    }
    float meshHeight = 0.f;
    position.SetY(position.GetY() + AsReal(mSelector->GetProperties().x54_) + skAboveFloor);
    if (mPathFind->GetHeightOfPointAboveMesh(position, meshHeight, 0.f, 0, 0) != 0) {
      continue;
    }
    xf = CTransform4f::LookAt(position, PlayerPosition(mgr), CVector3f::skUpVector, skLookAtEpsilon);
    if (Properties< SLdrAIGenerator >().xd1_ &&
        !PhysicsProxyIsWithinCameraFrustum(mgr, *proxy->GetState().GetCollisionObject(), xf)) {
      continue;
    }
    found = LocationPassesDistanceTests(mgr, *proxy, xf) && LocationPassesCollisionTest(mgr, *proxy, xf);
  }
  if (found) {
    mPlaces.push_back(xf);
  }
  return found;
}

void CAIGeneratorGOC::GenerateAI(CStateManager& mgr, CAIGeneratorSelectorGOC* selector) {
  if (!selector->GetObjects().empty()) {
    const SLdrAIGenerator& properties = Properties< SLdrAIGenerator >();
    NGeneration::SGenerationInfo generation;
    generation.mSetId = EntityGOC()->GetInstanceData().mEditorId;
    generation.mGeneratorId = GetEntityUniqueId();
    generation.x14_ = mGeneration++;
    NGeneration::SGenerateOptions options(generation, EntityGOC()->GetUniqueId(),
                                          selector->EntityGOC()->GetAreaTransform());
    options.mRelativeToGenerator = properties.xd0_;
    rstl::vector< TUniqueId > made;
    made.reserve(selector->GetObjects().size());
    if (mFacePlayer) {
      CTransform4f& place = mPlaces[0];
      place = CTransform4f::LookAt(place.GetTranslation(), PlayerPosition(mgr), CVector3f::skUpVector, skLookAtEpsilon);
    }
    EntityGOC()->GetArea()->GenerateScriptObjectSet(
        mgr, selector->GetObjects(), mPlaces, options,
        CGameArea::TGeneratedCallback(this, &CAIGeneratorGOC::SetupDeleters), made);
    if (!mProxyLocators.empty() && properties.x50_.size() != 0) {
      PlayProxyLocatorLaunchEffect(mgr);
    }
    CStateManagerObject& objects = mgr.ObjectManager();
    for (const TUniqueId id : made) {
      CGameObjectComponent* const component = objects.ComponentById(id);
      if (component == nullptr || component->EntityGOC() == nullptr || !component->EntityGOC()->HasAnyFlag(0x100)) {
        continue;
      }
      const CEntityGOC& entity = *component->EntityGOC();
      ++mNumAlive;
      QueueScriptMsgs(skSE_Generated, mgr);
      ++mNumGenerated;
      if (mLimited && mNumGenerated == properties.x9c_) {
        QueueScriptMsgs(skSE_LimitReached, mgr);
      }
      const TUniqueId spawnId = entity.GetFirstComponentByComponentType(skCT_CreatureSpawnBehavior);
      if (spawnId != kInvalidUniqueId) {
        CCreatureSpawnBehaviorGOC* const spawn =
            static_cast< CCreatureSpawnBehaviorGOC* >(objects.ComponentById(spawnId));
        if (spawn != nullptr && spawn->CanUseSpawnJumpWaypoint() && !spawn->HasSpawnJumpWaypoint(objects)) {
          const TUniqueId waypoint = GetNextSpawnJumpWaypointId(mgr, mPlaces[0]);
          if (waypoint != kInvalidUniqueId) {
            spawn->SetSpawnJumpWaypoint(waypoint);
          }
        }
      }
      selector->HandleCreatureSpawn(mgr);
      const TUniqueId healthId = entity.GetFirstComponentByComponentType(skCT_CreatureHealth);
      if (healthId != kInvalidUniqueId) {
        if (CGameObjectComponent* const health = objects.ComponentById(healthId)) {
          SConnectionList& connections = health->ConnectionListOwnedCopy();
          connections.reserve(connections.size() * 2 + 2);
          Connect(connections, CCreatureHealthGOC::skSE_Dead, skSA_OnCreatureDead, GetUniqueId());
          Connect(connections, CCreatureHealthGOC::skSE_Dead, CAIGeneratorSelectorGOC::skSA_OnCreatureDead,
                  selector->GetUniqueId());
        }
      }
      if (properties.xcf_) {
        const TUniqueId despawnId = entity.GetFirstComponentByComponentType(skCT_CreatureDespawnBehavior);
        if (despawnId != kInvalidUniqueId) {
          if (CGameObjectComponent* const despawn = objects.ComponentById(despawnId)) {
            SConnectionList& connections = despawn->ConnectionListOwnedCopy();
            connections.reserve(connections.size() * 2 + 2);
            Connect(connections, CCreatureDespawnBehaviorGOC::skSE_DespawnEnded, skSA_OnCreatureDead, GetUniqueId());
            Connect(connections, CCreatureDespawnBehaviorGOC::skSE_DespawnEnded,
                    CAIGeneratorSelectorGOC::skSA_OnCreatureDead, selector->GetUniqueId());
          }
        }
      }
      break; // only one of a set counts
    }
    if (made.size() > 0) {
      ResetSpawnTimerCounters();
    }
  }
  UpdateThinkHandle();
}

CVector3f CAIGeneratorGOC::FindClosestPotentialTarget(const CStateManager& mgr, const CVector3f&) const {
  return PlayerPosition(mgr);
}

void CAIGeneratorGOC::SetupDeleters(CStateManager& mgr, const NGeneration::SGenerateOptions& options,
                                    const rstl::memory_array< const TUniqueId >& set) {
  if (set.size() == 0) {
    return;
  }
  CEntityGOC& entity = *EntityGOC();
  const TUniqueId id = mgr.ObjectManager().AllocateUniqueId();
  rstl::vector< SConnection, SScriptAllocator > connections;
  SScriptLinkList links;
  SLdrGeneratorDeleter* const properties = NEW SLdrGeneratorDeleter();
  properties->mGenerateDeleterOptions =
      SLdrGenerateDeleterOptions::MakeCopy(Properties< SLdrAIGenerator >().mGenerateDeleterOptions);
  SGOComponentInfo info(id, mDeleterId, entity.GetAreaAssetId(), SGOComponentInfo::kAOC_Yes, rstl::move(connections),
                        rstl::move(links), rstl::auto_ptr< const SGOComponentProperties >(properties));
  CGeneratorDeleterGOC* const deleter = NEW CGeneratorDeleterGOC(info, set, options.mGeneration.x14_);
  mgr.ObjectManager().RegisterComponent(*deleter);
  entity.AddComponentRequest(mgr, *deleter);
}

void CAIGeneratorGOC::PlayProxyLocatorLaunchEffect(CStateManager& mgr) {
  if (mProxyLocator == -1) {
    return;
  }
  if (CChar* const character = CharacterOf(mgr, mProxy)) {
    SProxyLocatorInfo& locator = mProxyLocators[mProxyLocator];
    if (locator.mEffect != -1) {
      character->SetLoopingEffectState(mTelegraphEffects[locator.mEffect].mEffect, false, false, nullptr);
      mTelegraphEffects[locator.mEffect].mInUse = false;
      locator.mEffect = -1;
    }
    NCreature::StartEffect(mLaunchEffect, Properties< SLdrAIGenerator >().x50_, *character, true,
                           &mProxyLocators[mProxyLocator].mCoords);
  }
}

TUniqueId CAIGeneratorGOC::GetNextSpawnJumpWaypointId(CStateManager& mgr, const CTransform4f& place) {
  if (mSpawnJumpWaypoints.empty()) {
    return kInvalidUniqueId;
  }
  mPossibleWaypoints.clear();
  const CVector2f forward(place.Get(0, 2), place.Get(2, 2));
  const float x = place.Get(0, 3);
  const float z = place.Get(2, 3);
  for (const TUniqueId id : mSpawnJumpWaypoints) {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(id);
    if (component == nullptr || component->EntityGOC() == nullptr || !component->EntityGOC()->IsReallyActive()) {
      continue;
    }
    const CVector3f& position = component->EntityGOC()->Placement().mTranslation;
    if (CVector2f::IsAngleBetweenLessThan(forward, CVector2f(position.GetX() - x, position.GetZ() - z),
                                          CRelAngle::FromDegrees(Properties< SLdrAIGenerator >().xc0_))) {
      mPossibleWaypoints.push_back(id);
    }
  }
  if (mPossibleWaypoints.empty()) {
    return kInvalidUniqueId;
  }
  return mPossibleWaypoints[EntityGOC()->GetArea()->Random().RangeI(0, mPossibleWaypoints.size() - 1)];
}

void CAIGeneratorGOC::UpdatePhysicsProxyActiveState(CStateManager& mgr, bool active) {
  if (mSelector != nullptr) {
    CPhysicsObject* const proxy = mgr.PhysicsWorld()->PhysicsObjectById(mSelector->GetCollisionProxy());
    if (proxy != nullptr && (proxy->GetState().GetActivationState() == CPhysicsState::kOAS_Active) != active) {
      proxy->State().SetActive(active);
    }
  }
}

int CAIGeneratorGOC::NumCanGenerate() const {
  int count = mMostAlive - mNumAlive;
  if (mLimited) {
    count = CMath::FastMin(Properties< SLdrAIGenerator >().x9c_ - mNumGenerated, count);
  }
  return CMath::FastMax(count, 0);
}

void CAIGeneratorGOC::SetupCreatureProxy(CStateManager& mgr, const CEntityGOC& proxy) {
  if (mProxy != kInvalidUniqueId) {
    return;
  }
  const TUniqueId healthId = proxy.GetFirstComponentByComponentType(skCT_CreatureHealth);
  if (healthId != kInvalidUniqueId) {
    if (CGameObjectComponent* const health = mgr.ObjectManager().ComponentById(healthId)) {
      mProxy = proxy.GetUniqueId();
      SConnectionList& connections = health->ConnectionListOwnedCopy();
      connections.reserve(connections.size() * 2 + 1);
      Connect(connections, CCreatureHealthGOC::skSE_Dead, skSA_DeactivateComponent, GetUniqueId());
      CacheProxyLocatorNodeIds(mgr);
    }
  }
}

void CAIGeneratorGOC::SetupPlayerProxy(CStateManager& mgr, const CEntityGOC& proxy) {
  if (mProxy == kInvalidUniqueId) {
    mProxy = proxy.GetUniqueId();
    CacheProxyLocatorNodeIds(mgr);
  }
}

bool CAIGeneratorGOC::PhysicsProxyIsWithinCameraFrustum(const CStateManager& mgr, const CCollidableObject& object,
                                                        const CTransform4f& xf) const {
  const CFrustumPlanes* const frustum = mgr.DisplayManager()->GetCameraFrustumForVisibility(mgr);
  return frustum->BoxInFrustumPlanes(object.GetTransformedAABox(xf));
}

bool CAIGeneratorGOC::LocationPassesPlayerAngleTest(const CStateManager& mgr, const CVector3f& position) const {
  if (mTestPlayerAngle) {
    if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
      const CTransform4f& xf = player->Placement().mTransform;
      return CVector2f::IsAngleBetweenLessThan(
          CVector2f(xf.Get(0, 2), xf.Get(2, 2)),
          CVector2f(position.GetX() - xf.Get(0, 3), position.GetZ() - xf.Get(2, 3)),
          CRelAngle::FromDegrees(mPlayerAngle));
    }
  }
  return true;
}

bool CAIGeneratorGOC::LocationPassesDistanceTests(const CStateManager& mgr, const CPhysicsObject& proxy,
                                                  const CTransform4f& xf) const {
  const CAABox box = proxy.GetState().GetCollisionObject()->GetTransformedAABox(xf);
  rstl::optional_object< float > distance;
  FindPlayerCharacterDistance(mgr, box, distance);
  if (distance.valid() && !(*distance >= mPlayerDistance)) {
    return false;
  }
  distance.clear();
  FindShortestNonPlayerCharacterDistance(mgr, box, distance);
  return !distance.valid() || *distance >= mCreatureDistance;
}

bool CAIGeneratorGOC::LocationPassesCollisionTest(const CStateManager& mgr, const CPhysicsObject& proxy,
                                                  const CTransform4f& xf) const {
  return Properties< SLdrAIGenerator >().xd2_ ||
         !NPhysicsCollision::GetCollisionWithWorld_Boolean(*mgr.PhysicsWorld(), *proxy.GetState().GetCollisionObject(),
                                                           xf, *mSelector->GetCollisionFilter());
}

CVector3f CAIGeneratorGOC::GetProxyPosition(const CStateManager& mgr) const {
  if (mProxy != kInvalidUniqueId) {
    const CGameObjectComponent* const proxy = mgr.GetObjectManager().GetComponentById(mProxy);
    if (proxy != nullptr && proxy->EntityGOC() != nullptr) {
      return proxy->EntityGOC()->Placement().mTranslation;
    }
  }
  return EntityGOC()->Placement().mTranslation;
}

void CAIGeneratorGOC::UpdateProxyLocatorTelegraphEffects(CStateManager& mgr, float dt) {
  const SLdrAIGenerator& properties = Properties< SLdrAIGenerator >();
  if (properties.x68_.empty()) {
    return;
  }
  if (mProxy != kInvalidUniqueId) {
    mgr.GetObjectManager().GetComponentById(mProxy);
  }
  const CVector3f player = PlayerPosition(mgr);
  const float x = player.GetX();
  const float z = player.GetZ();
  for (SProxyLocatorInfo& locator : mProxyLocators) {
    if (locator.mNode == -1) {
      continue;
    }
    if (!locator.mEnabled) {
      StopProxyLocatorTelegraphEffectOnNode(mgr, locator);
      continue;
    }
    if (locator.mEffect == -1) {
      const CTransform4f xf = locator.mCoords->mRotation.BuildTransform4f(locator.mCoords->mTranslation);
      if (CVector2f::IsAngleBetweenLessThan(CVector2f(xf.Get(0, 2), xf.Get(2, 2)),
                                            CVector2f(x - xf.Get(0, 3), z - xf.Get(2, 3)),
                                            CRelAngle::FromDegrees(Properties< SLdrAIGenerator >().xc4_))) {
        for (int i = 0; i < mTelegraphEffects.size(); ++i) {
          if (!mTelegraphEffects[i].mInUse) {
            if (CChar* const character = CharacterOf(mgr, mProxy)) {
              NCreature::StartEffect(mTelegraphEffects[i].mEffect, Properties< SLdrAIGenerator >().x68_[i], *character,
                                     false, &locator.mCoords);
              mTelegraphEffects[i].mInUse = true;
              locator.mEffect = i;
            }
            break;
          }
        }
      }
    } else {
      locator.mEffectTime += dt;
      if (locator.mEffectTime > 0.75f) {
        StopProxyLocatorTelegraphEffectOnNode(mgr, locator);
      }
    }
  }
}

void CAIGeneratorGOC::StopProxyLocatorTelegraphEffectOnNode(CStateManager& mgr, SProxyLocatorInfo& locator) {
  if (locator.mNode != -1 && locator.mEffect != -1) {
    if (CChar* const character = CharacterOf(mgr, mProxy)) {
      character->SetLoopingEffectState(mTelegraphEffects[locator.mEffect].mEffect, false, false, nullptr);
    }
    mTelegraphEffects[locator.mEffect].mInUse = false;
    locator.mEffect = -1;
    locator.mEffectTime = 0.f;
  }
}

void CAIGeneratorGOC::CacheProxyLocatorNodeIds(const CStateManager& mgr) {
  const SLdrAIGenerator& properties = Properties< SLdrAIGenerator >();
  const int count = properties.x10_.size();
  if (count == 0 || mProxy == kInvalidUniqueId) {
    return;
  }
  if (const CChar* const character = GetCharacterOf(mgr, mProxy)) {
    mProxyLocators.reserve(count);
    rstl::string state;
    for (int i = 0; i < count; ++i) {
      const int node = character->GetNodeId(properties.x10_[i], NAnim::EAttrSpace(3));
      if (node != -1) {
        state = properties.x10_[i];
        state.append(properties.x38_);
        mProxyLocators.push_back(SProxyLocatorInfo(node, character->GetStateId(state)));
      }
    }
  }
}

void CAIGeneratorGOC::FindShortestNonPlayerCharacterDistance(const CStateManager& mgr, const CAABox& box,
                                                             rstl::optional_object< float >& distance) const {
  for (const rstl::ncrc_ptr< IGameObjectSmallList >& list :
       mgr.GetObjectManager().GetGameObjectSmallList(NGameObjectList::kSL_Creatures)) {
    if (list.get() == nullptr) {
      continue;
    }
    const CCreatureBaseGOC* next;
    for (const CCreatureBaseGOC* it = static_cast< const TCreatureBaseList* >(list.get())->GetObjects().first();
         it != nullptr; it = next) {
      next = it->mLinkCreature.mNext;
      if (!it->IsReallyActive() || NActorTargeting::IsDespawningCreature(mgr, *it->EntityGOC())) {
        continue;
      }
      const TUniqueId id = it->EntityGOC()->GetFirstComponentByComponentType(skCT_DynamicActorCollision);
      if (id == kInvalidUniqueId) {
        continue;
      }
      const CDynamicActorCollisionGOC* const collision =
          static_cast< const CDynamicActorCollisionGOC* >(mgr.GetObjectManager().GetComponentById(id));
      if (collision == nullptr) {
        continue;
      }
      if (const CPhysicsObject* const object = collision->CDynamicActorCollisionGOC::GetPhysicsObject(mgr)) {
        const float d = CAABox::DistanceBetween(box, object->GetTransformedCollisionBounds());
        if (!distance.valid() || d < *distance) {
          distance = d;
        }
      }
    }
  }
}

void CAIGeneratorGOC::FindPlayerCharacterDistance(const CStateManager& mgr, const CAABox& box,
                                                  rstl::optional_object< float >& distance) const {
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    const TUniqueId id = player->GetFirstComponentByComponentType(skCT_DynamicActorCollision);
    if (id != kInvalidUniqueId) {
      if (const CDynamicActorCollisionGOC* const collision =
              static_cast< const CDynamicActorCollisionGOC* >(mgr.GetObjectManager().GetComponentById(id))) {
        if (const CPhysicsObject* const object = collision->CDynamicActorCollisionGOC::GetPhysicsObject(mgr)) {
          distance = CAABox::DistanceBetween(box, object->GetTransformedCollisionBounds());
        }
      }
    }
  }
}

CQuaternion CAIGeneratorGOC::GetProxyRotation(const CStateManager& mgr) const {
  if (mProxy != kInvalidUniqueId) {
    const CGameObjectComponent* const proxy = mgr.GetObjectManager().GetComponentById(mProxy);
    if (proxy != nullptr && proxy->EntityGOC() != nullptr) {
      return CQuaternion::FromMatrix(proxy->EntityGOC()->Placement().mTransform);
    }
  }
  return CQuaternion::FromMatrix(EntityGOC()->Placement().mTransform);
}

void CAIGeneratorGOC::DeleteGenerated(CStateManager& mgr) {
  CStateManagerObject& objects = mgr.ObjectManager();
  for (const CGuid& object : mObjects) {
    const CUniqueIdEnumerator::TRange made = objects.GetUniqueIdListForEditorId(object);
    for (TEditorIdMap::const_iterator it = made.first; it != made.second; ++it) {
      const CEntityGOC* const entity = CEntityGOC::CastToConstPtr(objects.GetComponentByIdEvenIfInLimbo(it->second));
      if (entity != nullptr && entity->GetGeneration().mGeneratorId == GetEntityUniqueId()) {
        objects.DeleteComponentRequest(it->second);
      }
    }
  }
  const CUniqueIdEnumerator::TRange deleters = objects.GetUniqueIdListForEditorId(mDeleterId);
  for (TEditorIdMap::const_iterator it = deleters.first; it != deleters.second; ++it) {
    objects.DeleteComponentRequest(it->second);
  }
}

void CAIGeneratorGOC::Reset(CStateManager& mgr) {
  const SLdrAIGenerator& properties = Properties< SLdrAIGenerator >();
  DeleteGenerated(mgr);
  mPlaces.clear();
  mLocations.clear();
  mProxyMoved = false;
  mProxyPosition.clear();
  mProxyRotation.clear();
  mNextSelector = mSelectors.begin();
  ResetSpawnTimerCounters();
  mLocationsSelector = kInvalidUniqueId;
  mNumGenerated = 0;
  mNumAlive = 0;
  mMostAlive = properties.xa0_;
  mFacePlayer = true;
  mGenerating = properties.xcc_;
  mLimited = properties.xcd_;
  StopAllProxyLocatorTelegraphEffects(mgr);
  for (const TUniqueId id : mSelectors) {
    if (CAIGeneratorSelectorGOC* const selector =
            CAIGeneratorSelectorGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      selector->Reset();
    }
  }
  UpdateThinkHandle();
}

float CAIGeneratorGOC::GetTimeInterval(CStateManager& mgr) {
  if (mInterval < 0.f) {
    mInterval = EntityGOC()->GetArea()->Random().RangeF(mShortestDelay, mLongestDelay);
  }
  return mInterval;
}

void CAIGeneratorGOC::PreGenerate(CStateManager& mgr) const {
  for (const TUniqueId id : mSelectors) {
    if (CAIGeneratorSelectorGOC* const selector =
            CAIGeneratorSelectorGOC::CastToPtr(mgr.ObjectManager().ComponentById(id))) {
      selector->PreGenerate(mgr);
    }
  }
}

void CAIGeneratorGOC::SetGenerationEnabled(CStateManager& mgr, bool enabled) {
  if (IsReallyActive()) {
    mGenerating = enabled;
    UpdateThinkHandle();
    if (enabled) {
      PreGenerate(mgr);
    }
  }
}

bool CAIGeneratorGOC::HasActiveDeleter(const CStateManager& mgr) const {
  rstl::vector< TUniqueId > deleters;
  EntityGOC()->GetAllComponentsByInterfaceType(mgr.GetObjectManager(), EComponentInterfaceType(0x1383f6d6), deleters);
  for (const TUniqueId id : deleters) {
    const CGameObjectComponent* const deleter = mgr.GetObjectManager().GetComponentById(id);
    if (deleter != nullptr && deleter->IsReallyActive()) {
      return true;
    }
  }
  return false;
}

void CAIGeneratorGOC::ConnectOnCreatureDead(const TFunctorR< void, CStateManager& >& callback) {
  MakeRoomForOne(mOnCreatureDead);
  mOnCreatureDead.push_back(callback);
}

void CAIGeneratorGOC::SetSpawnTimeDelayRange(float shortest, float longest) {
  mShortestDelay = shortest;
  mLongestDelay = longest;
}

void CAIGeneratorGOC::ResetSpawnTimeDelayRange() {
  const SLdrAIGenerator& properties = Properties< SLdrAIGenerator >();
  mShortestDelay = properties.mMinMaxDouble.mMin;
  mLongestDelay = properties.mMinMaxDouble.mMax;
}

template CGameObjectComponent* const NScriptLoader::ConstructComponent< CAIGeneratorGOC, const CGuid& >(
    CInputStream&, SGOComponentInfo&, const CGuid&);

CGameObjectComponent* LoadAIGeneratorGOC(CInputStream& in, SGOComponentInfo& info) {
  const CGuid deleterId(in);
  return NScriptLoader::ConstructComponent< CAIGeneratorGOC >(in, info, deleterId);
}
