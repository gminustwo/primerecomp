#include "MetroidPrime/Components/CCollisionLogicGOC.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/CIncludeExcludeCollisionFilter.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Collision/NCollisionUtils.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CCoords.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CSphere.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsMotionState.hpp"
#include "Kyoto/Physics/CPhysicsMultiFilter.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsPlayerJumpThroughFilter.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"
#include "Kyoto/Physics/CPhysicsUserCallbackCollisionResultFilter.hpp"
#include "Kyoto/Physics/CPhysicsWorld.hpp"
#include "Kyoto/Physics/NPhysicsCollision.hpp"
#include "Kyoto/Physics/NPhysicsUtils.hpp"
#include "MetroidPrime/CAnimationController.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CActorInteractionGOC.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CExplosionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CLiquidInhabitantGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithReal32Data.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/NContactUtils.hpp"
#include "MetroidPrime/NContainerUtils.hpp"
#include "MetroidPrime/NContactUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NLightLoaders.hpp"
#include "MetroidPrime/ScriptLoader/SLdrClippingAvoidanceJoint.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCollisionLogic.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureRules.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDynamicActorCollision.hpp"
#include "MetroidPrime/Typedefs/CollisionFilterType/ICollisionFilterType.hpp"
#include "rstl/algorithm.hpp"

// The names in this file that no symbol has are guesses.
static const NScriptMsg::EScriptLink skIgnore = {0xbee3a6a4};
static NScriptMsg::EScriptEvent skHitEffect0 = {0xa7123c24};
static NScriptMsg::EScriptEvent skHitEffect1 = {0x1b26b657};
static NScriptMsg::EScriptEvent skHitEffect2 = {0x4fd0388a};
static NScriptMsg::EScriptEvent skHitEffect3 = {0x0fcde388};
static NScriptMsg::EScriptEvent skHitEffect4 = {0x59ced992};
static const float skDesiredMovementThresholdCosine = -0.70710677f;
static const float skWallCosine = -0.70710677f;
static const float skSameDirectionCosine = 0.9659258f; // of 15 degrees
static const CCollisionLogicGOC::SClippingAvoidanceContribution sNoContribution = {
    CVector3f::skZeroVector, CVector3f::skZeroVector, kInvalidPhysicsObjectId,
    CCollisionMaterial(NCollisionMaterial::kCO_None, NCollisionMaterial::kMT_None, NCollisionMaterial::kWT_None, 0, 0),
    false};
static const NCollisionMaterial::ECollisionFilter skFilters[] = {
    NCollisionMaterial::kCF_Player, NCollisionMaterial::kCF_AI, NCollisionMaterial::kCF_Unknown4000};

// The object's rule set of that number, if it has one.
static inline rstl::optional_object< TLockedToken< CRuleSet > >
RuleSetOf(const SLdrCollisionLogic& properties, uint index, const CEntityGOC& entity) {
  const TSLdrVector< CObjectId >& sets = properties.mRuleSetData.x0_;
  if (!sets.empty()) {
    const CObjectId id = sets[index];
    if (id != gkInvalidAssetId) {
      return TLockedToken< CRuleSet >(
          gpResourceStore->GetObj(CObjectTag('RSTC', id, entity.GetAreaAssetId(), nullptr)));
    }
  }
  return rstl::optional_object< TLockedToken< CRuleSet > >();
}

// Where the object wants to go; one that doesn't move looks there.
static CVector3f GetMovementDirection(CStateManager& mgr, const CEntityGOC& entity) {
  if (const CCreatureMovementGOC* const movement = FindComponent< CCreatureMovementGOC >(mgr, entity, 0xa60a6693)) {
    return movement->GetMovementDirectionVectorWR(mgr);
  }
  if (const CDynamicActorCollisionGOC* const collision =
          FindComponent< CDynamicActorCollisionGOC >(mgr, entity, 0x21c57d2b)) {
    if (const CPhysicsObject* const object = collision->GetPhysicsObject(mgr)) {
      return object->GetTransform().GetColumn(2);
    }
  }
  return entity.Placement().mTransform.GetColumn(2);
}

static inline ITouchableGOC* OtherTouchableOf(CStateManager& mgr, const CCollisionContact& contact) {
  return static_cast< ITouchableGOC* >(NContactUtils::GetOtherTouchableGOC(mgr, contact));
}

// The object that the contact is with, if it is one.
static inline CEntityGOC* EntityOf(CStateManager& mgr, const CCollisionContact& contact) {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(contact.GetScriptObjectId());
  return CEntityGOC::CastToPtr(component != nullptr ? component->EntityGOC() : nullptr);
}

static inline CAABox MakeInvertedBox() {
  return CAABox(CVector3f(1e12f, 1e12f, 1e12f), CVector3f(-1e12f, -1e12f, -1e12f));
}

COMPONENT_CASTS_SOURCE(CCollisionLogicGOC, 0x4368e960)

COMPONENT_TYPE_SOURCE(CCollisionLogicGOC, 0x4368e960)

COMPONENT_INTERFACE_SOURCE(CCollisionLogicGOC, 0x4368e960)

void CCollisionLogicGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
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
  }
}

void CCollisionLogicGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.SetActive(IsReallyActive());
}

CCollisionLogicGOC::CCollisionLogicGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterThinkSlot(this, &CCollisionLogicGOC::AfterThink)
, mPhysicsComponentId(kInvalidUniqueId)
, mCreatureRulesId(kInvalidUniqueId)
, mAnimationControllerId(kInvalidUniqueId)
, mMovementId(kInvalidUniqueId)
, mCollisionMaterial(NCollisionFilterUtils::build_collision_material(Properties< SLdrCollisionLogic >().x30_))
, mCollisionFilter(NCollisionFilterUtils::build_include_exclude_collision_filter(
      Properties< SLdrCollisionLogic >().x72_, Properties< SLdrCollisionLogic >().x46_,
      Properties< SLdrCollisionLogic >().x80_, Properties< SLdrCollisionLogic >().x5c_))
, mBaseCollisionFilter(mCollisionFilter)
, mRuleStack(*this)
, mCompositeBounds(MakeInvertedBox())
, mScaleNodeId(-1)
, mAvoidanceDisabledCount(0)
, mClippingAvoidance(SClippingAvoidanceContribution::None())
, x44c_(Properties< SLdrCollisionLogic >().xe8_)
, mDesiredMovementThresholdCosine(skDesiredMovementThresholdCosine)
, mTouchDisabled(false)
, mHasBumpedWall(false)
, mDesiredMovementIsObstructed(false)
, x457_(true)
, mCanInteractWithPlayers(true)
, mCanInteractWithAI(Properties< SLdrCollisionLogic >().x30_.xd_)
, mCanInteractWithProjectiles(Properties< SLdrCollisionLogic >().x30_.x10_)
, mCanReactOnWorldContact(false)
, x45c_(false)
, mAvoidanceEnabled(Properties< SLdrCollisionLogic >().x100_) {
  mCollisionMaterial.AddBehaviors(0x100);
}

void CCollisionLogicGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mAfterThinkSlot.Disconnect();
  mPostPhysicsUpdateSlot.reset();
  mCollidedWithSlot.reset();
  mInLiquidStateChangeSlot.reset();
}

const CCollisionLogicGOC::SClippingAvoidanceContribution& CCollisionLogicGOC::SClippingAvoidanceContribution::None() {
  return sNoContribution;
}

void CCollisionLogicGOC::AfterThink(CStateManager& mgr, float dt) {
  CDynamicActorCollisionGOC* const collision = GetPhysicsComponent(mgr);
  if (mScaleNodeId != -1) {
    if (const CAnimationControllerGOC* const animation =
            FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), 0xbca078f7)) {
      collision->ScaleCollider(
          animation->GetAnimationController().GetChar().GetTransform(mScaleNodeId).GetRow(0).Magnitude());
    }
  }
  if (const CPhysicsObject* const object = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    AddToCompositeCollisionBounds(mgr, object->GetTransformedCollisionBounds());
  }
  UpdateEntitiesInCompositeBounds(mgr);
  mHasBumpedWall = false;
  mDesiredMovementIsObstructed = false;
  AvoidCollisionClipping(mgr, dt);
}

CCollisionLogicGOC::~CCollisionLogicGOC() {}

void CCollisionLogicGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents(mgr)) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  CacheOptionalComponents();
  FindLinkedObjects(mgr.ObjectManager(), skIgnore, mIgnoredEntities);
  mEntitiesInCompositeBounds.reserve(
      static_cast< const SLdrCreatureRules& >(GetCreatureRulesGOC(mgr)->GetProperties()).xc_);
  if (!Properties< SLdrCollisionLogic >().x90_.empty()) {
    if (const CAnimationControllerGOC* const animation =
            FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), 0xbca078f7)) {
      mScaleNodeId = animation->GetAnimationController().GetChar().GetNodeId(Properties< SLdrCollisionLogic >().x90_,
                                                                             NAnim::EAttrSpace(3));
    }
  }
  if (mAvoidanceEnabled) {
    if (const CAnimationControllerGOC* const animation =
            FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), 0xbca078f7)) {
      const CChar& character = animation->GetAnimationController().GetChar();
      mClippingAvoidanceVolumes.reserve(Properties< SLdrCollisionLogic >().xb0_.size());
      for (const SLdrClippingAvoidanceJoint& joint : Properties< SLdrCollisionLogic >().xb0_) {
        mClippingAvoidanceVolumes.push_back(
            SClippingAvoidanceVolume(joint, character.GetNodeId(joint.x0_, NAnim::EAttrSpace(3)),
                                     CStringCRC32(CCRC32::CalculateOnString(joint.x0_.data(), 0xffffffff))));
      }
      if (Properties< SLdrCollisionLogic >().xd8_.get() != nullptr) {
        const rstl::auto_ptr< ICollisionFilterType > type = ICollisionFilterType::BuildFromScriptData(
            InterfaceOf< SLdrICollisionFilterType >(Properties< SLdrCollisionLogic >().xd8_));
        mClippingAvoidanceFilter = type->BuildFilter();
      }
    }
  }
  SetInitialCollisionMaterials(mgr);
  ConnectFunctors(mgr);
  AddAnimationUserEventHandlers(mgr);
  Reset(mgr);
}

bool CCollisionLogicGOC::CacheRequiredComponents(const CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  const CDynamicActorCollisionGOC* const collision =
      FindComponent< CDynamicActorCollisionGOC >(mgr, entity, 0x21c57d2b);
  mPhysicsComponentId = collision != nullptr ? collision->GetUniqueId() : kInvalidUniqueId;
  mCreatureRulesId = entity.GetFirstComponentByComponentType(EGOComponentType(0x4a8d8e14));
  return collision != nullptr && mCreatureRulesId != kInvalidUniqueId;
}

void CCollisionLogicGOC::CacheOptionalComponents() {
  const CEntityGOC& entity = *EntityGOC();
  mAnimationControllerId = entity.GetFirstComponentByComponentType(EGOComponentType(0xbca078f7));
  mMovementId = entity.GetFirstComponentByComponentType(EGOComponentType(0xa60a6693));
}

CCreatureRulesGOC* CCollisionLogicGOC::GetCreatureRulesGOC(const CStateManager& mgr) const {
  return const_cast< CCreatureRulesGOC* >(
      CCreatureRulesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureRulesId)));
}

void CCollisionLogicGOC::SetInitialCollisionMaterials(CStateManager& mgr) {
  if (!Properties< SLdrCollisionLogic >().xff_) {
    return;
  }
  CAnimationControllerGOC* const animation =
      FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), 0xbca078f7);
  if (animation == nullptr) {
    return;
  }
  CChar& character = animation->AnimationController().GetChar();
  if (int(Properties< SLdrCollisionLogic >().mMaterialType.mMaterialTypeEnum) != -1) {
    character.SetCurrentMaterial(Properties< SLdrCollisionLogic >().mMaterialType.mMaterialTypeEnum);
  }
  if (int(Properties< SLdrCollisionLogic >().mWorldType.mWorldTypeEnum) != -1) {
    character.SetCurrentWorld(Properties< SLdrCollisionLogic >().mWorldType.mWorldTypeEnum);
  }
}

void CCollisionLogicGOC::ConnectFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, 0x7db10f4c)) {
    reset->ConnectReset(
        TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >(this, &CCollisionLogicGOC::Reset));
  }
  if (CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), 0x81519976)) {
    health->ConnectDieScriptAction(TFunctorR< void, CStateManager& >(this, &CCollisionLogicGOC::HandleDie));
    health->ConnectDieInstantlyScriptAction(
        TFunctorR< void, CStateManager& >(this, &CCollisionLogicGOC::HandleDieInstantly));
  }
  if (CLiquidInhabitantGOC* const inhabitant = FindComponent< CLiquidInhabitantGOC >(mgr, entity, 0x3449a5df)) {
    mInLiquidStateChangeSlot = inhabitant->AddInLiquidStateChangeCallback(
        TFunctorR< void, CStateManager&, const CLiquidVolumeDataWrapper&, const bool >(
            this, &CCollisionLogicGOC::InLiquidStateChange));
  }
  if (CFSMControllerGOC* const machine = FindComponent< CFSMControllerGOC >(mgr, entity, 0x8f6c4769)) {
    machine->ConnectConnectFSM(CFSMControllerGOC::TConnectFSMCallback(this, &CCollisionLogicGOC::ConnectFSM),
                               CFSMControllerGOC::kCFP_Normal);
  }
}

void CCollisionLogicGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  typedef CAnimationUserEventRouter::THandler THandler;
  CAnimationUserEventRouter* const router = NEntityUtils::AnimUserEventRouterFromEntity(mgr, *EntityGOC());
  if (router == nullptr) {
    return;
  }
  router->AddHandler(20037, THandler(this, &CCollisionLogicGOC::HandleAllowCollisionHitEffect));
  router->AddHandler(20038, THandler(this, &CCollisionLogicGOC::HandleDisableCollisionClippingAvoidance));
  router->AddHandler(20002, THandler(this, &CCollisionLogicGOC::HandleDisableAllCollision));
  router->AddHandler(20003, THandler(this, &CCollisionLogicGOC::HandleDisableCollision));
  router->AddHandler(20056, THandler(this, &CCollisionLogicGOC::HandleDisableCollisionAndTouch));
  router->AddHandler(20005, THandler(this, &CCollisionLogicGOC::HandleDisableInteractionsWithPlayer));
  router->AddHandler(20006, THandler(this, &CCollisionLogicGOC::HandleDisableInteractionsWithAI));
  router->AddHandler(20007, THandler(this, &CCollisionLogicGOC::HandleDisableInteractionsWithProjectiles));
  router->AddHandler(20074, THandler(this, &CCollisionLogicGOC::HandleDisableBaseCollision));
  router->AddHandler(20010, THandler(this, &CCollisionLogicGOC::HandleUseAlternateContactRule));
  router->AddHandler(20011, THandler(this, &CCollisionLogicGOC::HandleUseAlternateContactRule));
  router->AddHandler(20012, THandler(this, &CCollisionLogicGOC::HandleUseAlternateContactRule));
  router->AddHandler(20013, THandler(this, &CCollisionLogicGOC::HandleUseAlternateContactRule));
  router->AddHandler(20014, THandler(this, &CCollisionLogicGOC::HandleUseAlternateContactRule));
  router->AddHandler(20019, THandler(this, &CCollisionLogicGOC::HandleRestoreDefaultContactRule));
}

void CCollisionLogicGOC::Reset(CStateManager& mgr) {
  mTouchDisabled = false;
  mHasBumpedWall = false;
  mDesiredMovementIsObstructed = false;
  x457_ = true;
  mCanInteractWithPlayers = true;
  mCanInteractWithAI = Properties< SLdrCollisionLogic >().x30_.xd_;
  mCanInteractWithProjectiles = Properties< SLdrCollisionLogic >().x30_.x10_;
  mCanReactOnWorldContact = false;
  x45c_ = false;
  mAvoidanceEnabled = Properties< SLdrCollisionLogic >().x100_;
  mCompositeBounds = MakeInvertedBox();
  mEntitiesInCompositeBounds.clear();
  mSavedCollisionFilter = rstl::rc_ptr< ICollisionFilter >();
  SetInitialCollisionMaterials(mgr);
  CDynamicActorCollisionGOC* const collision = GetPhysicsComponent(mgr);
  collision->SetCollisionMaterial(mgr, mCollisionMaterial);
  collision->SetCollisionFilter(mgr, mCollisionFilter);
  if (CPhysicsObject* const object = collision->PhysicsObject(mgr)) {
    object->Stop();
    object->State().SetCanBeRidden(Properties< SLdrCollisionLogic >().xfd_);
    object->State().SetLastCollisionInfo(CCollisionInfoList());
  }
  InitializeCollisionResultFilter(mgr);
  SelectContactRuleSet(mgr, 0);
  mRuleStack.Reset();
  mClippingAvoidanceContributions.clear();
  mClippingAvoidance = SClippingAvoidanceContribution::None();
  x44c_ = Properties< SLdrCollisionLogic >().xe8_;
  ResetDesiredMovementThresholdCosine();
}

void CCollisionLogicGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  entity.GetArea()->AfterThink().Connect(mAfterThinkSlot);
  if (CDynamicActorCollisionGOC* const collision =
          FindComponent< CDynamicActorCollisionGOC >(mgr, entity, 0x21c57d2b)) {
    mPostPhysicsUpdateSlot = collision->AddPostUpdateCallback(
        TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const float >(
            this, &CCollisionLogicGOC::PostPhysicsUpdate));
    mCollidedWithSlot = collision->AddCollidedWithCallback(
        TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const CCollisionInfoList& >(
            this, &CCollisionLogicGOC::CollidedWith));
  }
  mAfterThinkSlot.SetActive(IsReallyActive());
}

void CCollisionLogicGOC::PostPhysicsUpdate(CStateManager& mgr, CDynamicActorCollisionGOC& collision, float dt) {
  mCompositeBounds = CAABox::skInvertedBox;
}

void CCollisionLogicGOC::SetFunctorsActive(bool active) { mAfterThinkSlot.SetActive(active); }

NGeneration::EResetResult CCollisionLogicGOC::ResetForGeneration(CStateManager& mgr,
                                                                 const NGeneration::SGenerateOptions& options) {
  if (CacheRequiredComponents(mgr)) {
    CacheOptionalComponents();
    FindLinkedObjects(mgr.ObjectManager(), skIgnore, mIgnoredEntities);
    SetInitialCollisionMaterials(mgr);
    Reset(mgr);
  } else {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  }
  return NGeneration::EResetResult(0);
}

void CCollisionLogicGOC::InitializeCollisionResultFilter(CStateManager& mgr) {
  CDynamicActorCollisionGOC* const collision = GetPhysicsComponent(mgr);
  CPhysicsObject* const object = collision->PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  rstl::vector< rstl::rc_ptr< IPhysicsCollisionResultFilter > > filters;
  filters.reserve(2);
  if (static_cast< const SLdrDynamicActorCollision& >(collision->GetProperties()).x66_) {
    filters.push_back(rstl::rc_ptr< IPhysicsCollisionResultFilter >(NEW CPhysicsPlayerJumpThroughFilter()));
  }
  if (!mIgnoredEntities.empty()) {
    filters.push_back(rstl::rc_ptr< IPhysicsCollisionResultFilter >(NEW CPhysicsUserCallbackCollisionResultFilter(
        CPhysicsUserCallbackCollisionResultFilter::callback(this, &CCollisionLogicGOC::CollisionResultCallback),
        &mgr)));
  }
  if (!filters.empty()) {
    object->State().SetCollisionResultFilter(
        rstl::rc_ptr< IPhysicsCollisionResultFilter >(NEW CPhysicsMultiFilter(filters)));
  }
}

void CCollisionLogicGOC::SelectContactRuleSet(CStateManager& mgr, uint index) {
  mContactRuleSet = RuleSetOf(Properties< SLdrCollisionLogic >(), index, *EntityGOC());
  GetCreatureRulesGOC(mgr)->ResetParameters();
}

void CCollisionLogicGOC::ResetDesiredMovementThresholdCosine() {
  mDesiredMovementThresholdCosine = skDesiredMovementThresholdCosine;
}

void CCollisionLogicGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) { Reset(mgr); }

CDynamicActorCollisionGOC* CCollisionLogicGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return const_cast< CDynamicActorCollisionGOC* >(
      CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsComponentId)));
}

void CCollisionLogicGOC::AddToCompositeCollisionBounds(CStateManager& mgr, const CAABox& bounds) {
  const CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), 0x81519976);
  if (health == nullptr || !health->IsDead()) {
    mCompositeBounds.AccumulateBounds(bounds.GetMinPoint());
    mCompositeBounds.AccumulateBounds(bounds.GetMaxPoint());
  }
}

void CCollisionLogicGOC::UpdateEntitiesInCompositeBounds(CStateManager& mgr) {
  if (mEntitiesInCompositeBounds.empty()) {
    return;
  }
  if (mCompositeBounds.Invalid()) {
    mEntitiesInCompositeBounds.clear();
    return;
  }
  for (rstl::vector< TUniqueId >::iterator it = mEntitiesInCompositeBounds.begin();
       it != mEntitiesInCompositeBounds.end();) {
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(*it);
    const CActorInteractionGOC* const interaction =
        component != nullptr && component->EntityGOC() != nullptr
            ? FindComponent< CActorInteractionGOC >(mgr, *component->EntityGOC(), 0xc7b43da6)
            : nullptr;
    if (interaction != nullptr && interaction->IsValidForCompositeBoundsCheck(mgr, mCompositeBounds)) {
      ++it;
    } else {
      it = mEntitiesInCompositeBounds.erase(it);
    }
  }
}

void CCollisionLogicGOC::AddToInsideCompositeBoundsList(const CStateManager& mgr, const TUniqueId& id) {
  if (ContactIsValid(id) && NContactUtils::IsValidForCompositeBoundsInclusion(mgr, id) &&
      mEntitiesInCompositeBounds.size() < mEntitiesInCompositeBounds.capacity()) {
    mEntitiesInCompositeBounds.push_back(id);
  }
}

void CCollisionLogicGOC::SetEnableCollisionHitEffect(const CStringCRC32& name, bool enable) {
  for (SClippingAvoidanceVolume& volume : mClippingAvoidanceVolumes) {
    if (volume.mName == name) {
      volume.x30_ = enable;
      return;
    }
  }
}

CCreatureMovementGOC* CCollisionLogicGOC::GetMovementComponent(const CStateManager& mgr) const {
  return const_cast< CCreatureMovementGOC* >(
      CCreatureMovementGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mMovementId)));
}

bool CCollisionLogicGOC::ShouldTouch(const CStateManager& mgr, ITouchableGOC& self, ITouchableGOC& other) {
  const bool isPlayer = other.EntityGOC()->IsPlayer();
  const bool ignored = IsInIgnoreEntityIdList(other.GetEntityUniqueId());
  const CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), 0x81519976);
  bool dead = false;
  if (health != nullptr) {
    dead = health->IsDead();
    if (!Properties< SLdrCollisionLogic >().xfe_) {
      dead = health->IsDying() || health->IsDead();
    }
  }
  return !ignored && !dead && !mTouchDisabled && (!isPlayer || mCanInteractWithPlayers);
}

bool CCollisionLogicGOC::IsInIgnoreEntityIdList(TUniqueId id) const {
  return rstl::find(mIgnoredEntities.begin(), mIgnoredEntities.end(), id) != mIgnoredEntities.end();
}

bool CCollisionLogicGOC::ShouldUseContactZoneResult(const ITouchableGOC& other) {
  if (ContactIsValid(other.GetEntityUniqueId())) {
    return true;
  }
  const bool result = x45c_;
  x45c_ = false;
  return result;
}

bool CCollisionLogicGOC::ContactIsValid(const TUniqueId& id) const {
  return rstl::find(mEntitiesInCompositeBounds.begin(), mEntitiesInCompositeBounds.end(), id) ==
         mEntitiesInCompositeBounds.end();
}

void CCollisionLogicGOC::SetCollisionMaterials(CStateManager& mgr, const CDynamicActorCollisionGOC& collision,
                                               const CCollisionInfoList& list) {
  const TPhysicsObjectId id = collision.GetPhysicsObject(mgr)->GetId();
  NCollisionMaterial::EMaterialType material = NCollisionMaterial::kMT_None;
  NCollisionMaterial::EWorldType world = NCollisionMaterial::kWT_None;
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& contact = impact.GetOtherContact(id);
    if (NCollisionUtils::is_floor(contact.GetMaterial(), contact.GetNormal())) {
      material = contact.GetMaterial().GetMaterialType();
      world = contact.GetMaterial().GetWorldType();
    }
  }
  CAnimationControllerGOC* const animation =
      FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), 0xbca078f7);
  if (animation == nullptr) {
    return;
  }
  CChar& character = animation->AnimationController().GetChar();
  if (material != NCollisionMaterial::kMT_None) {
    character.SetCurrentMaterial(material);
  }
  if (world != NCollisionMaterial::kWT_None) {
    character.SetCurrentWorld(world);
  }
}

void CCollisionLogicGOC::ConnectSetCollisionState(
    const TFunctorR< void, CStateManager&, const NActorCollision::ECollisionState >& callback) {
  NContainerUtils::make_room(mSetCollisionState, mSetCollisionState.size() + 1);
  mSetCollisionState.push_back(callback);
}

inline void CCollisionLogicGOC::NotifySetCollisionState(CStateManager& mgr, NActorCollision::ECollisionState state) {
  for (const TSetCollisionStateCallback& callback : mSetCollisionState) {
    callback(mgr, state);
  }
}

void CCollisionLogicGOC::SetCollisionState(CStateManager& mgr, NActorCollision::ECollisionState state) {
  SetBaseCollisionState(mgr, state);
  NotifySetCollisionState(mgr, state);
}

void CCollisionLogicGOC::SetBaseCollisionState(CStateManager& mgr, NActorCollision::ECollisionState state) {
  switch (state) {
  case NActorCollision::kCS_Disabled:
    SetSolidToNone(mgr);
    break;
  case NActorCollision::kCS_Enabled:
    RestoreCollisionMaterial(mgr);
    RestoreDefaultCollisionFilter(mgr);
    break;
  }
}

void CCollisionLogicGOC::SetSolidToNone(CStateManager& mgr) {
  RemoveMaterial(mgr, NCollisionMaterial::kCF_AllInteraction);
  SetSingleExcludeFilter(mgr, NCollisionMaterial::ECollisionFilter(0x20000d));
}

void CCollisionLogicGOC::RestoreCollisionMaterial(CStateManager& mgr) {
  GetPhysicsComponent(mgr)->SetCollisionMaterial(mgr, mCollisionMaterial);
}

void CCollisionLogicGOC::RestoreDefaultCollisionFilter(CStateManager& mgr) {
  GetPhysicsComponent(mgr)->SetCollisionFilter(mgr, mCollisionFilter);
  mBaseCollisionFilter = mCollisionFilter;
}

void CCollisionLogicGOC::SetCollisionAndTouchState(CStateManager& mgr, NActorCollision::ECollisionState state) {
  SetCollisionState(mgr, state);
  mTouchDisabled = state == NActorCollision::kCS_Disabled;
}

inline void CCollisionLogicGOC::ReplaceCollisionFilter(CStateManager& mgr, CDynamicActorCollisionGOC& collision,
                                                       uint include, uint exclude) {
  mBaseCollisionFilter = NCollisionFilterUtils::build_include_exclude_collision_filter(include, exclude);
  collision.SetCollisionFilter(mgr, mBaseCollisionFilter);
}

void CCollisionLogicGOC::SetSingleIncludeFilter(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter) {
  CDynamicActorCollisionGOC& collision = *GetPhysicsComponent(mgr);
  if (collision.GetCollisionFilter(mgr) != mBaseCollisionFilter.get()) {
    return;
  }
  const uint include = mBaseCollisionFilter->GetInclude().GetFilters().GetValue();
  if ((filter & ~include) != 0) {
    ReplaceCollisionFilter(mgr, collision, include | filter,
                           mBaseCollisionFilter->GetExclude().GetFilters().GetValue());
  }
}

void CCollisionLogicGOC::ClearSingleIncludeFilter(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter) {
  CDynamicActorCollisionGOC& collision = *GetPhysicsComponent(mgr);
  if (collision.GetCollisionFilter(mgr) != mBaseCollisionFilter.get()) {
    return;
  }
  const uint include = mBaseCollisionFilter->GetInclude().GetFilters().GetValue();
  if ((include & filter) != 0) {
    ReplaceCollisionFilter(mgr, collision, include & ~filter,
                           mBaseCollisionFilter->GetExclude().GetFilters().GetValue());
  }
}

void CCollisionLogicGOC::SetSingleExcludeFilter(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter) {
  CDynamicActorCollisionGOC& collision = *GetPhysicsComponent(mgr);
  if (collision.GetCollisionFilter(mgr) != mBaseCollisionFilter.get()) {
    return;
  }
  const uint exclude = mBaseCollisionFilter->GetExclude().GetFilters().GetValue();
  if ((filter & ~exclude) != 0) {
    ReplaceCollisionFilter(mgr, collision, mBaseCollisionFilter->GetInclude().GetFilters().GetValue(),
                           exclude | filter);
  }
}

void CCollisionLogicGOC::ClearSingleExcludeFilter(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter) {
  CDynamicActorCollisionGOC& collision = *GetPhysicsComponent(mgr);
  if (collision.GetCollisionFilter(mgr) != mBaseCollisionFilter.get()) {
    return;
  }
  const uint exclude = mBaseCollisionFilter->GetExclude().GetFilters().GetValue();
  if ((exclude & filter) != 0) {
    ReplaceCollisionFilter(mgr, collision, mBaseCollisionFilter->GetInclude().GetFilters().GetValue(),
                           exclude & ~filter);
  }
}

void CCollisionLogicGOC::ConnectIsAllCollisionEnabled(const TFunctorR< const bool >& callback) {
  NContainerUtils::make_room(mIsAllCollisionEnabled, mIsAllCollisionEnabled.size() + 1);
  mIsAllCollisionEnabled.push_back(callback);
}

bool CCollisionLogicGOC::IsAllCollisionEnabled() const {
  if (!IsBaseCollisionEnabled()) {
    return false;
  }
  for (const TIsAllCollisionEnabledCallback& callback : mIsAllCollisionEnabled) {
    if (!callback()) {
      return false;
    }
  }
  return true;
}

bool CCollisionLogicGOC::IsBaseCollisionEnabled() const { return mSavedCollisionFilter.get() == nullptr; }

void CCollisionLogicGOC::DisableAvoidance(CStateManager& mgr) { ++mAvoidanceDisabledCount; }

void CCollisionLogicGOC::EnableAvoidance(CStateManager& mgr) { --mAvoidanceDisabledCount; }

bool CCollisionLogicGOC::GetAvoidanceDisabled(CStateManager& mgr) const { return mAvoidanceDisabledCount > 0; }

void CCollisionLogicGOC::DisableInteraction(CStateManager& mgr) {
  CDynamicActorCollisionGOC& collision = *GetPhysicsComponent(mgr);
  CCollisionMaterial material = collision.GetCollisionMaterial(mgr);
  material.RemoveBehaviors(0x20);
  material.RemoveFilters(NCollisionMaterial::kCF_Player);
  collision.SetCollisionMaterial(mgr, material);
  SetCollisionAndTouchState(mgr, NActorCollision::kCS_Disabled);
}

inline CPhysicsObject* CCollisionLogicGOC::PhysicsObject(CStateManager& mgr) const {
  return GetPhysicsComponent(mgr)->PhysicsObject(mgr);
}

void CCollisionLogicGOC::DisableAllCollision(CStateManager& mgr) {
  CPhysicsObject* const object = PhysicsObject(mgr);
  if (object != nullptr && mSavedCollisionFilter.get() == nullptr) {
    mSavedCollisionFilter = object->GetState().GetCollisionFilter();
    object->State().SetCollisionFilter(mgr.PhysicsWorld()->GetDefaultFilter());
  }
}

void CCollisionLogicGOC::EnableAllCollision(CStateManager& mgr) {
  CPhysicsObject* const object = PhysicsObject(mgr);
  if (object != nullptr && mSavedCollisionFilter.get() != nullptr) {
    object->State().SetCollisionFilter(mSavedCollisionFilter);
    mSavedCollisionFilter = rstl::rc_ptr< ICollisionFilter >();
  }
}

rstl::single_ptr< ISlot > CCollisionLogicGOC::ConnectForceObjectCallback(
    TFunctorR< void, CStateManager&, const TUniqueId& > callback) {
  return mForceObject.Connect(callback);
}

void CCollisionLogicGOC::NotifyForceObject(CStateManager& mgr, TUniqueId id) const { mForceObject.Send(mgr, id); }

void CCollisionLogicGOC::SetCanInteractWithPlayers(CStateManager& mgr, bool can) {
  if (mCanInteractWithPlayers != can) {
    mCanInteractWithPlayers = can;
    if (can) {
      AddMaterial(mgr, NCollisionMaterial::kCF_Player);
    } else {
      RemoveMaterial(mgr, NCollisionMaterial::kCF_Player);
    }
  }
}

void CCollisionLogicGOC::SetCanInteractWithAI(CStateManager& mgr, bool can) {
  if (mCanInteractWithAI != can) {
    mCanInteractWithAI = can;
    if (can) {
      AddMaterial(mgr, NCollisionMaterial::kCF_AI);
    } else {
      RemoveMaterial(mgr, NCollisionMaterial::kCF_AI);
    }
  }
}

void CCollisionLogicGOC::SetCanInteractWithProjectiles(CStateManager& mgr, bool can) {
  if (mCanInteractWithProjectiles != can) {
    mCanInteractWithProjectiles = can;
    if (can) {
      AddMaterial(mgr, NCollisionMaterial::kCF_Projectile);
    } else {
      RemoveMaterial(mgr, NCollisionMaterial::kCF_Projectile);
    }
  }
}

void CCollisionLogicGOC::AddMaterial(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter) {
  CDynamicActorCollisionGOC& collision = *GetPhysicsComponent(mgr);
  CCollisionMaterial material = collision.GetCollisionMaterial(mgr);
  material.AddFilters(filter);
  collision.SetCollisionMaterial(mgr, material);
}

void CCollisionLogicGOC::RemoveMaterial(CStateManager& mgr, NCollisionMaterial::ECollisionFilter filter) {
  CDynamicActorCollisionGOC& collision = *GetPhysicsComponent(mgr);
  CCollisionMaterial material = collision.GetCollisionMaterial(mgr);
  material.RemoveFilters(filter);
  collision.SetCollisionMaterial(mgr, material);
}

void CCollisionLogicGOC::ConnectApplyDamage(const TApplyDamageCallback& callback, EApplyDamagePriority priority) {
  NContainerUtils::make_room(mApplyDamage, mApplyDamage.size() + 1);
  mApplyDamage.push_back(CSortedFunctor< TApplyDamageCallback >(priority, callback));
  rstl::sort(mApplyDamage.begin(), mApplyDamage.end());
}

void CCollisionLogicGOC::ConnectBuildExternalClippingAvoidanceVolume(
    const TFunctorR< rstl::vector< SClippingAvoidanceVolume >&, CStateManager& >& callback) {
  NContainerUtils::make_room(mBuildExternalClippingAvoidanceVolumes, mBuildExternalClippingAvoidanceVolumes.size() + 1);
  mBuildExternalClippingAvoidanceVolumes.push_back(callback);
}

void CCollisionLogicGOC::TryAddAvoidClippingImpulseContribution(const SClippingAvoidanceContribution& contribution) {
  if (close_enough(contribution.mImpulse, CVector3f::skZeroVector, 0.0001f)) {
    return;
  }
  for (SClippingAvoidanceContribution& other : mClippingAvoidanceContributions) {
    if (CVector3f::IsAngleBetweenLessThanUsingCos(contribution.mImpulse, other.mImpulse, skSameDirectionCosine)) {
      if (contribution.mImpulse.MagSquared() > other.mImpulse.MagSquared()) {
        other = contribution;
      }
      return;
    }
  }
  mClippingAvoidanceContributions.push_back(contribution);
}

void CCollisionLogicGOC::CollisionResultCallback(const TPhysicsObjectId& id, const CCollisionInfoList& in,
                                                 CCollisionInfoList& out, const CPhysicsMotionState& state,
                                                 void* const user) {
  for (CCollisionInfoList::infos::const_iterator it = in.GetInfos().begin(); it != in.GetInfos().end(); ++it) {
    const CCollisionInfo& info = *it;
    if (!(info.GetImpact(in, 0).GetOtherContact(id).GetMaterial().GetFilters() & 0x10) && info.GetImpactCount() > 0) {
      const CGameObjectComponent* const component = static_cast< CStateManager* >(user)->ObjectManager().GetComponentById(
          info.GetImpact(in, 0).GetOtherContact(id).GetScriptObjectId());
      const CEntityGOC* const entity =
          CEntityGOC::CastToConstPtr(component != nullptr ? component->EntityGOC() : nullptr);
      if (entity != nullptr && IsInIgnoreEntityIdList(entity->GetUniqueId())) {
        continue;
      }
    }
    NPhysicsUtils::copy_collision_info(in, info, out);
  }
}

bool CCollisionLogicGOC::IsOnGround(CStateManager& mgr, const CFSMProperties& properties) const {
  return GetPhysicsComponent(mgr)->GetFramesInAir() == 0;
}

bool CCollisionLogicGOC::HasBumpedWall(CStateManager& mgr, const CFSMProperties& properties) const {
  return mHasBumpedWall;
}

bool CCollisionLogicGOC::DesiredMovementIsObstructed(CStateManager& mgr, const CFSMProperties& properties) const {
  return mDesiredMovementIsObstructed;
}

void CCollisionLogicGOC::DisableCollision(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  SetCollisionState(mgr, NActorCollision::kCS_Disabled);
}

void CCollisionLogicGOC::EnableCollision(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  SetCollisionState(mgr, NActorCollision::kCS_Enabled);
}

void CCollisionLogicGOC::DisableBaseCollision(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  SetBaseCollisionState(mgr, NActorCollision::kCS_Disabled);
}

void CCollisionLogicGOC::EnableBaseCollision(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  SetBaseCollisionState(mgr, NActorCollision::kCS_Enabled);
}

void CCollisionLogicGOC::DisableInteraction(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  DisableInteraction(mgr);
}

void CCollisionLogicGOC::SetIncludeFilter(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data =
          SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    SetSingleIncludeFilter(mgr, skFilters[data->mParameter.GetValue()]);
  }
}

void CCollisionLogicGOC::ClearIncludeFilter(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data =
          SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    ClearSingleIncludeFilter(mgr, skFilters[data->mParameter.GetValue()]);
  }
}

void CCollisionLogicGOC::SetCanReactOnWorldContact(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithIntegerData* const data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    mCanReactOnWorldContact = data->xc_ != 0;
  }
}

void CCollisionLogicGOC::SetDesiredMovementThresholdCosine(CStateManager& mgr, const CFSMProperties& properties,
                                                           float dt) {
  if (const SLdrFSMEditorFunctionWithReal32Data* const data =
          SLdrFSMEditorFunctionWithReal32Data::GetProperties(properties)) {
    mDesiredMovementThresholdCosine = data->xc_;
  }
}

void CCollisionLogicGOC::ResetDesiredMovementThresholdCosine(CStateManager& mgr, const CFSMProperties& properties,
                                                             float dt) {
  ResetDesiredMovementThresholdCosine();
}

CAnimationControllerGOC* CCollisionLogicGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return const_cast< CAnimationControllerGOC* >(
      CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId)));
}

void CCollisionLogicGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("IsOnGround"), SFSMTriggerConnection::TCallback(this, &CCollisionLogicGOC::IsOnGround)},
      {FSM_NAME("HasBumpedWall"), SFSMTriggerConnection::TCallback(this, &CCollisionLogicGOC::HasBumpedWall)},
      {FSM_NAME("DesiredMovementIsObstructed"),
       SFSMTriggerConnection::TCallback(this, &CCollisionLogicGOC::DesiredMovementIsObstructed)},
  };
  machine.ConnectTriggers(triggers, sizeof(triggers) / sizeof(triggers[0]));
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("DisableCollision"), SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::DisableCollision)},
      {FSM_NAME("EnableCollision"), SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::EnableCollision)},
      {FSM_NAME("DisableBaseCollision"),
       SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::DisableBaseCollision)},
      {FSM_NAME("EnableBaseCollision"),
       SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::EnableBaseCollision)},
      {FSM_NAME("DisableInteraction"),
       SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::DisableInteraction)},
      {FSM_NAME("SetIncludeFilter"), SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::SetIncludeFilter)},
      {FSM_NAME("ClearIncludeFilter"),
       SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::ClearIncludeFilter)},
      {FSM_NAME("SetCanReactOnWorldContact"),
       SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::SetCanReactOnWorldContact)},
      {FSM_NAME("SetDesiredMovementThresholdCosine"),
       SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::SetDesiredMovementThresholdCosine)},
      {FSM_NAME("ResetDesiredMovementThresholdCosine"),
       SFSMFunctionConnection::TCallback(this, &CCollisionLogicGOC::ResetDesiredMovementThresholdCosine)},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCollisionLogicGOC::HandleAllowCollisionHitEffect(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetEnableCollisionHitEffect(CStringCRC32(notify.GetNameCRC()), notify.GetValue() == 1);
}

void CCollisionLogicGOC::HandleDisableCollisionClippingAvoidance(CStateManager& mgr, const CAnimUserNotify& notify) {
  mAvoidanceEnabled = notify.GetValue() == 1 ? false : Properties< SLdrCollisionLogic >().x100_;
}

void CCollisionLogicGOC::HandleDisableAllCollision(CStateManager& mgr, const CAnimUserNotify& notify) {
  if (notify.GetValue() == 2) {
    EnableAllCollision(mgr);
  } else {
    DisableAllCollision(mgr);
  }
}

void CCollisionLogicGOC::HandleDisableCollision(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetCollisionState(mgr, notify.GetValue() == 2 ? NActorCollision::kCS_Enabled : NActorCollision::kCS_Disabled);
}

void CCollisionLogicGOC::HandleDisableCollisionAndTouch(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetCollisionAndTouchState(mgr,
                            notify.GetValue() == 2 ? NActorCollision::kCS_Enabled : NActorCollision::kCS_Disabled);
}

void CCollisionLogicGOC::HandleDisableInteractionsWithPlayer(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetCanInteractWithPlayers(mgr, notify.GetValue() == 2);
}

void CCollisionLogicGOC::HandleDisableInteractionsWithAI(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetCanInteractWithAI(mgr, notify.GetValue() == 2 && Properties< SLdrCollisionLogic >().x30_.xd_);
}

void CCollisionLogicGOC::HandleDisableInteractionsWithProjectiles(CStateManager& mgr,
                                                                  const CAnimUserNotify& notify) {
  SetCanInteractWithProjectiles(mgr, notify.GetValue() == 2 && Properties< SLdrCollisionLogic >().x30_.x10_);
}

void CCollisionLogicGOC::HandleDisableBaseCollision(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetBaseCollisionState(mgr, notify.GetValue() == 2 ? NActorCollision::kCS_Enabled : NActorCollision::kCS_Disabled);
}

void CCollisionLogicGOC::HandleUseAlternateContactRule(CStateManager& mgr, const CAnimUserNotify& notify) {
  uint index = notify.GetType() - 20009;
  switch (notify.GetValue()) {
  case 0:
    mRuleStack.SetBaseRuleset(index);
    break;
  case 1:
    mRuleStack.PushRuleset(index);
    break;
  case 2: {
    const CRuleStack::SPopped popped = mRuleStack.TryPopRuleset(index);
    if (!popped.mValid) {
      return;
    }
    index = popped.mId;
    break;
  }
  default:
    return;
  }
  SelectContactRuleSet(mgr, index);
}

void CCollisionLogicGOC::HandleRestoreDefaultContactRule(CStateManager& mgr, const CAnimUserNotify& notify) {
  mRuleStack.SetBaseRuleset(0);
  SelectContactRuleSet(mgr, 0);
}

COMPONENT_CONSTRUCT(CCollisionLogicGOC)
COMPONENT_SIZE(CCollisionLogicGOC)

void CCollisionLogicGOC::CollidedWith(CStateManager& mgr, CDynamicActorCollisionGOC& collision,
                                      const CCollisionInfoList& list) {
  if (const CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), 0x81519976)) {
    if (health->IsDead()) {
      return;
    }
  }
  SetCollisionMaterials(mgr, collision, list);
  const TPhysicsObjectId id = collision.GetPhysicsObject(mgr)->GetId();
  const CVector3f movement = GetMovementDirection(mgr, *EntityGOC());
  ITouchableGOC* touchable = nullptr;
  const CCollisionImpact* wall = nullptr;
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    const CCollisionContact& contact = impact.GetOtherContact(id);
    if (CVector3f::Dot(movement, contact.GetNormal()) < mDesiredMovementThresholdCosine &&
        (collision.GetFramesInAir() != 0 ||
         NContactUtils::IsContactAboveStepupHeight(mgr, contact, list, collision)) &&
        (x457_ ||
         !mgr.GetObjectManager().GetComponentById(contact.GetScriptObjectId())->EntityGOC()->HasAnyFlag(0x100))) {
      mDesiredMovementIsObstructed = true;
    }
    ITouchableGOC* const other = OtherTouchableOf(mgr, contact);
    if (other != nullptr) {
      if (touchable == nullptr) {
        touchable = other;
      }
    } else if (NCollisionUtils::is_wall(contact.GetMaterial(), contact.GetNormal()) &&
               CVector3f::Dot(movement, contact.GetNormal()) < skWallCosine &&
               (collision.GetFramesInAir() != 0 ||
                NContactUtils::IsContactAboveStepupHeight(mgr, contact, list, collision))) {
      const CGameObjectComponent* const component =
          mgr.GetObjectManager().GetComponentById(contact.GetScriptObjectId());
      if (component == nullptr || component->EntityGOC() == nullptr ||
          NContactUtils::IsValidForWorldInteraction(mgr, component->EntityGOC())) {
        mHasBumpedWall = true;
        wall = &impact;
        break;
      }
    }
  }
  if (touchable != nullptr) {
    if (mContactRuleSet.valid()) {
      const CRuleSet& rules = ***mContactRuleSet;
      ResolveContact(mgr, rules,
                     GetCreatureRulesGOC(mgr)->BuildRuleParametersForEntityInteraction(
                         mgr, *touchable->EntityGOC(), *EntityGOC(), touchable, nullptr, kCC_Entity,
                         CCreatureRulesGOC::EUseContactZoneResult(1)));
    }
    return;
  }
  if (!mCanReactOnWorldContact || list.GetImpacts().size() <= 0 || !mContactRuleSet.valid()) {
    return;
  }
  const CCreatureMovementGOC* const movementComponent = GetMovementComponent(mgr);
  if (movementComponent == nullptr) {
    return;
  }
  CEntityGOC* const other = EntityOf(mgr, list.GetImpact(0).GetOtherContact(id));
  if (!NContactUtils::IsValidForWorldInteraction(mgr, other)) {
    return;
  }
  const CCollisionImpact& impact = wall != nullptr ? *wall : list.GetImpact(0);
  const CVector3f& point = impact.GetContact(id).GetCollisionPoint(list);
  if (const CPhysicsObject* const object = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    const CRuleSet& rules = ***mContactRuleSet;
    ResolveContact(mgr, rules,
                   GetCreatureRulesGOC(mgr)->BuildRuleParametersForWorldInteraction(mgr, point, other, *EntityGOC(),
                                                                                    *object, movementComponent));
  }
}

CContactResultsManager::SRuleResults
CCollisionLogicGOC::ResolveContact(CStateManager& mgr, const CRuleSet& rules,
                                   const CCreatureRulesGOC::SRuleParameters& parameters) {
  CContactResultsManager::SRuleResults results =
      GetCreatureRulesGOC(mgr)->ResolveRulesForContact(mgr, rules, parameters);
  if (!results.mFirst.IsNone() && (results.mFirst.GetTypes().GetBits() & 4) == 0) {
    AddToInsideCompositeBoundsList(mgr, parameters.GetOtherEntityId());
  }
  return results;
}

void CCollisionLogicGOC::ResolveCollisionContact(CStateManager& mgr, const TPhysicsObjectId& id, ITouchableGOC& self,
                                                 const CCollisionInfoList& list, const CRuleSet& rules) {
  if (const CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), 0x81519976)) {
    if (health->IsDead()) {
      return;
    }
  }
  bool touchesSelf = false;
  for (const CCollisionImpact& impact : list.GetImpacts()) {
    if (ITouchableGOC* const touchable = OtherTouchableOf(mgr, impact.GetOtherContact(id))) {
      if (self.GetEntityUniqueId() != touchable->GetEntityUniqueId()) {
        ResolveContact(mgr, rules,
                       GetCreatureRulesGOC(mgr)->BuildRuleParametersForEntityInteraction(
                           mgr, *touchable->EntityGOC(), *EntityGOC(), touchable, &self, kCC_Entity,
                           CCreatureRulesGOC::EUseContactZoneResult(1)));
        return;
      }
      touchesSelf = true;
    }
  }
  if (list.GetImpacts().size() <= 0 || touchesSelf) {
    return;
  }
  CEntityGOC* const other = EntityOf(mgr, list.GetImpact(0).GetOtherContact(id));
  if (!NContactUtils::IsValidForWorldInteraction(mgr, other) ||
      (other != nullptr && other->GetUniqueId() == GetEntityUniqueId())) {
    return;
  }
  const CVector3f& point = list.GetImpact(0).GetContact(id).GetCollisionPoint(list);
  if (const CPhysicsObject* const object = GetPhysicsComponent(mgr)->GetPhysicsObject(mgr)) {
    ResolveContact(mgr, rules,
                   GetCreatureRulesGOC(mgr)->BuildRuleParametersForWorldInteraction(
                       mgr, point, other, *EntityGOC(), *object, GetMovementComponent(mgr)));
  }
}

void CCollisionLogicGOC::InLiquidStateChange(CStateManager& mgr, const CLiquidVolumeDataWrapper&, bool) {
  if (const CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), 0x81519976)) {
    if (health->IsDead()) {
      return;
    }
  }
  if (mContactRuleSet.valid()) {
    const CRuleSet& rules = ***mContactRuleSet;
    ResolveContact(mgr, rules, GetCreatureRulesGOC(mgr)->BuildRuleParametersForLiquidInteraction(mgr, *EntityGOC()));
  }
}

CContactResultsManager::SRuleResults CCollisionLogicGOC::Touch(CStateManager& mgr, ITouchableGOC& self,
                                                               ITouchableGOC& other, const CRuleSet& rules) {
  CContactResultsManager::SRuleResults results;
  if (ShouldTouch(mgr, self, other)) {
    const bool useContactZoneResult = ShouldUseContactZoneResult(other);
    results = ResolveContact(mgr, rules,
                             GetCreatureRulesGOC(mgr)->BuildRuleParametersForEntityInteraction(
                                 mgr, *other.EntityGOC(), *self.EntityGOC(), &other, &self, EContactContext(1),
                                 CCreatureRulesGOC::EUseContactZoneResult(useContactZoneResult)));
  }
  return results;
}

void CCollisionLogicGOC::ApplyDamage(
    CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info, CDamageResult& result,
    rstl::growable_reserved_vector< CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32 >& ids) {
  for (const CSortedFunctor< TApplyDamageCallback >& callback : mApplyDamage) {
    if (callback.GetFunctor()(mgr, parms, info, result, ids)) {
      return;
    }
  }
  ApplyDamageDirectly(mgr, parms, info, result);
}

void CCollisionLogicGOC::ApplyDamageDirectly(CStateManager& mgr, const NDamageUtil::SDamageParameters& parms,
                                             const CDamageInfo& info, CDamageResult& result) {
  if (mContactRuleSet.valid()) {
    GetCreatureRulesGOC(mgr)->ApplyDamage(mgr, ***mContactRuleSet, parms, info, result);
  }
}

void CCollisionLogicGOC::HandleDie(CStateManager& mgr) {
  if (mContactRuleSet.valid()) {
    GetCreatureRulesGOC(mgr)->ResolveRulesForScripting(mgr, ***mContactRuleSet,
                                                       CCreatureRulesGOC::SRuleParameters::kSA_Unknown0);
  }
}

void CCollisionLogicGOC::HandleDieInstantly(CStateManager& mgr) {
  if (mContactRuleSet.valid()) {
    GetCreatureRulesGOC(mgr)->ResolveRulesForScripting(mgr, ***mContactRuleSet,
                                                       CCreatureRulesGOC::SRuleParameters::EScriptAction(1));
  }
}

void CCollisionLogicGOC::NotifyHitCollisionEffect(CStateManager& mgr, uint effect, const CTransform4f& transform) {
  static const NScriptMsg::EScriptEvent skEvents[] = {skHitEffect0, skHitEffect1, skHitEffect2, skHitEffect3,
                                                      skHitEffect4};
  QueueScriptMsgs(skEvents[effect], mgr, NScriptMsg::SOriginator(GetUniqueId(), transform));
}

void CCollisionLogicGOC::AvoidCollisionClipping(CStateManager& mgr, float dt) {
  mClippingAvoidanceContributions.clear();
  mClippingAvoidance = SClippingAvoidanceContribution::None();
  if (!mAvoidanceEnabled || mAvoidanceDisabledCount > 0 || !(dt > 0.f) || mClippingAvoidanceFilter.get() == nullptr) {
    return;
  }
  CDynamicActorCollisionGOC* const collision = GetPhysicsComponent(mgr);
  CPhysicsObject* const object = collision->PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  CAnimationControllerGOC* const animation =
      FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), 0xbca078f7);
  if (animation == nullptr) {
    return;
  }
  const CPhysicsMotionState next = object->PredictMotionState(*mgr.PhysicsWorld(), dt);
  const CVector3f movement = next.GetTranslation() - object->GetState().GetTranslation();
  if (movement.GetX() != 0.f || movement.GetY() != 0.f || movement.GetZ() != 0.f) {
    AvoidCollisionClipping(mgr, dt, *collision, *animation, movement, mClippingAvoidanceVolumes);
    for (const TBuildVolumeCallback& build : mBuildExternalClippingAvoidanceVolumes) {
      AvoidCollisionClipping(mgr, dt, *collision, *animation, movement, build(mgr));
    }
  }
  const SLdrCollisionLogic& properties = Properties< SLdrCollisionLogic >();
  if (mClippingAvoidanceContributions.empty()) {
    x44c_ -= properties.xf0_ * dt;
    x44c_ = CMath::FastMax(properties.xe8_, x44c_);
    return;
  }

  // Together they push no harder than allowed, which changes slowly.
  CVector3f sum = CVector3f::skZeroVector;
  float largest = 0.f;
  for (const SClippingAvoidanceContribution& contribution : mClippingAvoidanceContributions) {
    sum += contribution.mImpulse;
    const float size = contribution.mImpulse.MagSquared();
    if (size > largest) {
      mClippingAvoidance = contribution;
      largest = size;
    }
  }
  float most = properties.xec_;
  rstl::optional_object< CVector3f > steering;
  if (const CCreatureMovementGOC* const creatureMovement = GetMovementComponent(mgr)) {
    steering = creatureMovement->GetSteeringDirection();
  }
  if (steering.valid() && properties.x101_ && !close_enough(*steering, CVector3f::skZeroVector, 0.0001f)) {
    const CVector2f away(-sum.GetX(), -sum.GetZ());
    const CVector2f wanted(steering->GetX(), steering->GetZ());
    if (CVector2f::IsAngleBetweenLessThan(wanted, away, CRelAngle::FromRadians(properties.xf4_ * 0.017453292f))) {
      most = properties.xf8_;
    }
  }
  const float difference = most - x44c_;
  const float step = properties.xf0_ * dt;
  const float changed = x44c_ + (difference >= 0.f ? step : -step);
  x44c_ = difference >= 0.f ? CMath::FastMin(changed, most) : CMath::FastMax(changed, most);
  if (sum.MagSquared() > most * most) {
    sum = most * sum.AsNormalized();
  }
  mClippingAvoidance.mImpulse = sum;
  object->State().AddMomentumlessImpulse(object->GetState().GetMass() * sum);

  if (!close_enough(CVector2f(movement.GetX(), movement.GetZ()), svector2_Identity, 0.0001f)) {
    const CVector3f direction = GetMovementDirection(mgr, *EntityGOC());
    if (CVector3f::IsAngleBetweenLessThanUsingCos(-sum, direction,
                                                  __builtin_fabsf(mDesiredMovementThresholdCosine))) {
      mDesiredMovementIsObstructed = true;
    }
    if (CVector3f::IsAngleBetweenLessThanUsingCos(-sum, direction, __builtin_fabsf(skWallCosine))) {
      mHasBumpedWall = true;
    }
  }
}

void CCollisionLogicGOC::AvoidCollisionClipping(CStateManager& mgr, float dt, CDynamicActorCollisionGOC& collision,
                                                CAnimationControllerGOC& animation, const CVector3f& movement,
                                                rstl::vector< SClippingAvoidanceVolume >& volumes) {
  CPhysicsObject* const object = collision.PhysicsObject(mgr);
  if (object == nullptr) {
    return;
  }
  CChar& character = animation.AnimationController().GetChar();
  const CTransform4f scale = CTransform4f::Scale(EntityGOC()->Placement().mScale);
  const float lowest = object->GetTransformedCollisionBounds().GetCenterBottom().GetY() + 1.5f;
  for (SClippingAvoidanceVolume& volume : volumes) {
    if (!volume.mProperties->x98_ && !volume.x30_) {
      continue;
    }
    const CGameObjectComponent* const component = mgr.GetObjectManager().GetComponentById(volume.mEntityId);
    const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    if (entity == nullptr && volume.mNodeId == -1) {
      continue;
    }
    CTransform4f xf;
    if (entity == nullptr) {
      xf = character.GetTransform(volume.mNodeId);
    } else {
      xf = entity->Placement().mTransform;
      if (volume.mNodeId != -1) {
        if (const CChar* const other = NEntityUtils::GetCharacterFromEntity(mgr, *entity)) {
          xf = other->GetTransform(volume.mNodeId);
        }
      }
    }

    // From the middle of the object, but not lower than a step, to where the joint is going to be.
    const CVector3f end = xf * (scale * volume.mProperties->x18_) + movement;
    const CVector3f center = object->GetTransformedCollisionBounds().GetCenterPoint();
    const CVector3f start(center.GetX(), CMath::FastMax(lowest, end.GetY()), center.GetZ());
    const CVector3f toEnd = end - start;
    const float length = toEnd.Magnitude();
    const float inverse = 1.f / length;
    const CUnitVector3f direction(inverse * toEnd.GetX(), inverse * toEnd.GetY(), inverse * toEnd.GetZ());
    const float radius = volume.mProperties->x90_ * EntityGOC()->Placement().mScale.GetZ();
    float distance = length;
    CCollisionInfoList list;
    if (NPhysicsCollision::GetSweptCollision(*mgr.PhysicsWorld(), CSphere(start, radius), *mClippingAvoidanceFilter,
                                             direction, distance, list) == NCollisionRayCast::kRR_Miss) {
      continue;
    }
    const CVector3f point = start + (distance + radius) * direction;
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      const CCollisionContact& contact = impact.GetOtherContact(kInvalidPhysicsObjectId);
      if (!NCollisionUtils::is_wall(contact.GetMaterial(), contact.GetNormal())) {
        continue;
      }
      if (volume.mProperties->x98_ && NContactUtils::IsContactAboveStepupHeight(mgr, contact, list, collision)) {
        const float speed = CMath::FastMax(0.f, (length - distance + 1.1920929e-07f) / dt);
        const SClippingAvoidanceContribution contribution = {contact.GetNormal() * speed, point,
                                                             contact.GetPhysicsObjectId(), contact.GetMaterial(),
                                                             volume.mProperties->x99_};
        TryAddAvoidClippingImpulseContribution(contribution);
      }
      if (volume.x30_) {
        const CVector3f place = contact.GetCollisionPoint(list);
        const CTransform4f effectXf =
            CTransform4f::LookAt(place, place + contact.GetNormal(), CVector3f::skUpVector, 1.9073486e-06f);
        if (volume.mProperties->x9b_) {
          if (!volume.mEffectId.valid()) {
            volume.mEffectId = character.GetEffectId(volume.mProperties->x78_);
          }
          if (volume.mEffectId.valid()) {
            const int material = contact.GetMaterial().GetMaterialType();
            if (volume.mCoords.get() == nullptr) {
              CCoords* const coords = NEW CCoords;
              coords->mScale = CVector3f::skOneVector;
              coords->mTranslation = CVector3f::skZeroVector;
              volume.mCoords.operator=< CCoords >(rstl::strong_ptr< CCoords >(coords)); // moved, not copied
            }
            volume.mCoords->mRotation = CQuaternion::FromMatrix(effectXf);
            volume.mCoords->mTranslation = place;
            character.PlayOneShotEffect(*volume.mEffectId, false, &volume.mCoords, &material);
          }
        }
        if (volume.mProperties->x9a_) {
          rstl::optional_object< CModelLightingData > lighting;
          if (volume.mProperties->mExplosionData.x33_) {
            lighting = NLightLoaders::build_model_lighting_data(volume.mProperties->mModelLightingData);
          }
          CExplosionGOC::CreateExplosion(mgr, EntityGOC()->GetUniqueId(), EntityGOC()->GetAreaId(), effectXf,
                                         CVector3f::skOneVector, volume.mProperties->mExplosionData, lighting,
                                         kInvalidUniqueId);
        }
        NotifyHitCollisionEffect(mgr, volume.mProperties->x94_ - 1, effectXf);
        volume.x30_ = false;
      }
      break;
    }
    if (mClippingAvoidanceContributions.size() == mClippingAvoidanceContributions.capacity()) {
      break;
    }
  }
}
