#include "MetroidPrime/Components/CCharacterPrimitivesGOC.hpp"

#include "Collision/CCollisionInfoList.hpp"
#include "Collision/ICollisionFilter.hpp"
#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Animation/CChar.hpp"
#include "Kyoto/CCRC32.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CRandom16.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "Kyoto/Physics/CPhysicsState.hpp"
#include "MetroidPrime/CAnimationUserEventRouter.hpp"
#include "MetroidPrime/CDamageResult.hpp"
#include "MetroidPrime/CDamageVulnerability.hpp"
#include "MetroidPrime/CGameArchitectureSupport.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CCharacterPrimitivesCollisionGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"
#include "MetroidPrime/Components/CDynamicActorCollisionGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/CTouchSetGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/IPhysicsGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithIntegerData.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/NCollisionFilterUtils.hpp"
#include "MetroidPrime/NContactUtils.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NPlayerUtils.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitive.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCharacterPrimitives.hpp"
#include "rstl/new.hpp"

// Only this file has it in the game; it moves the info.
namespace rstl {
template <>
[[gnu::noinline]] void optional_object< CDamageInfo, false >::assign(CDamageInfo&& item) {
  if (mValid) {
    (**this).MoveFrom(move(item));
  } else {
    ::new (static_cast< void* >(mData)) CDamageInfo(move(item));
    mValid = true;
  }
}
} // namespace rstl

typedef CCharacterPrimitiveSetsManager CManager;

// The name is a guess.
static const rstl::optional_object< TLockedToken< CRuleSet > > skNoRuleSet;
static const float skTowardShapeCosine = -0.70710677f; // of 135 degrees; this name too

COMPONENT_CASTS_SOURCE(CCharacterPrimitivesGOC, 0x6548cfcc)

COMPONENT_TYPE_SOURCE(CCharacterPrimitivesGOC, 0x6548cfcc)

COMPONENT_INTERFACE_SOURCE(CCharacterPrimitivesGOC, 0x6548cfcc)

CCharacterPrimitivesGOC::CCharacterPrimitiveInfo::CCharacterPrimitiveInfo(const CGameObjectComponent& owner,
                                                                          const CObjectId& area, uchar set,
                                                                          TUniqueId touchSetId,
                                                                          const SLdrCharacterPrimitive& properties)
: mAreaAssetId(area)
, mSet(set)
, mName(CCRC32::CalculateOnString(properties.x0_.data(), 0xffffffff))
, mTouchSetId(touchSetId)
, mProperties(&properties)
, mRuleSet(skNoRuleSet)
, mRuleStack(owner) {
  if (!properties.mRuleSetData.x0_.empty()) {
    SelectContactRuleSet(0);
  }
  if (!properties.x188_.empty()) {
    SelectDamageInfo(0);
  }
}

void CCharacterPrimitivesGOC::CCharacterPrimitiveInfo::SelectContactRuleSet(uint index) {
  const CObjectId id = mProperties->mRuleSetData.x0_[index];
  if (id != gkInvalidAssetId) {
    mRuleSet.assign(
        TLockedToken< CRuleSet >(gpResourceStore->GetObj(CObjectTag('RSTC', id, mAreaAssetId, nullptr))));
  } else {
    mRuleSet = skNoRuleSet;
  }
}

void CCharacterPrimitivesGOC::CCharacterPrimitiveInfo::SelectDamageInfo(uint index) {
  mDamageInfo.assign(CDamageInfo(mProperties->x188_[index]));
}

void CCharacterPrimitivesGOC::CCharacterPrimitiveInfo::Reset() {
  mRuleStack.Reset();
  if (!mProperties->mRuleSetData.x0_.empty()) {
    SelectContactRuleSet(0);
  }
  if (!mProperties->x188_.empty()) {
    SelectDamageInfo(0);
  }
}

int CCharacterPrimitivesGOC::CCharacterPrimitiveInfo::GetNumberOfContactRuleSets() const {
  return mProperties->mRuleSetData.x0_.size();
}

rstl::optional_object< CDamageInfo > CCharacterPrimitivesGOC::CCharacterPrimitiveInfo::GetOptionalDamageInfo() const {
  return mDamageInfo;
}

CCharacterPrimitivesGOC::CCharacterPrimitivesGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mAfterThinkSlot(*this, &CCharacterPrimitivesGOC::AfterThink)
, mPhysicsComponentId(kInvalidUniqueId)
, mCollisionLogicId(kInvalidUniqueId)
, mRenderId(kInvalidUniqueId)
, mAnimationControllerId(kInvalidUniqueId)
, mCreatureRulesId(kInvalidUniqueId) {}

CCharacterPrimitivesGOC::~CCharacterPrimitivesGOC() {}

void CCharacterPrimitivesGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CCharacterPrimitivesGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mManager->Shutdown(mgr);
  mAfterThinkSlot.Disconnect();
  mPostPhysicsSlot.reset(nullptr);
  mCollidedWithSlots.clear();
}

void CCharacterPrimitivesGOC::AfterThink(CStateManager& mgr, float dt) {
  const CDynamicActorCollisionGOC* const collision = GetPhysicsComponent(mgr);
  // With one that is active the touches follow after the physics.
  const CCharacterPrimitiveSet::ECollisionInteraction interaction =
      collision != nullptr && collision->IsReallyActive() ? CCharacterPrimitiveSet::kCI_CollisionOnly
                                                          : CCharacterPrimitiveSet::kCI_TouchAndCollision;
  mManager->Update(mgr, dt, interaction);
}

void CCharacterPrimitivesGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return;
  }
  CacheOptionalComponents();
  const uint count = Properties< SLdrCharacterPrimitives >().x8_.size();
  CChar* const chr = const_cast< CChar* >(GetCharacter(mgr));
  mManager.reset(NEW CManager(nullptr, *EntityGOC(), *chr));
  mManager->ReserveNumberOfPrimitiveSets(count);
  mInfos.reserve(count);
  CreatePrimitiveSets(mgr);
  ConnectFunctors(mgr);
  AddAnimationUserEventHandlers(mgr);
}

bool CCharacterPrimitivesGOC::CacheRequiredComponents() {
  const CEntityGOC& entity = *EntityGOC();
  mAnimationControllerId = entity.GetFirstComponentByComponentType(EGOComponentType(0xbca078f7));
  if (mAnimationControllerId != kInvalidUniqueId) {
    return true;
  }
  mRenderId = entity.GetFirstComponentByComponentType(EGOComponentType(0xdf31ec16));
  return mRenderId != kInvalidUniqueId;
}

void CCharacterPrimitivesGOC::CacheOptionalComponents() {
  const CEntityGOC& entity = *EntityGOC();
  mPhysicsComponentId = entity.GetFirstComponentByComponentType(EGOComponentType(0x21c57d2b));
  mCollisionLogicId = entity.GetFirstComponentByComponentType(EGOComponentType(0x4368e960));
  mCreatureRulesId = entity.GetFirstComponentByComponentType(EGOComponentType(0x4a8d8e14));
}

void CCharacterPrimitivesGOC::ConnectFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CDynamicActorCollisionGOC* const collision = GetPhysicsComponent(mgr)) {
    mPostPhysicsSlot = collision->AddPostUpdateCallback(
        TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const float >(
            this, &CCharacterPrimitivesGOC::PostPhysicsUpdate));
    if (HasPrimitivesWithCollisionMaterialAndFilterInheritance()) {
      collision->ConnectCollisionMaterialChangedFunctor(TFunctorR< void, CStateManager&, const CCollisionMaterial& >(
          this, &CCharacterPrimitivesGOC::OnCollisionMaterialChanged));
      collision->ConnectCollisionFilterChangedFunctor(
          TFunctorR< void, CStateManager&, const rstl::rc_ptr< ICollisionFilter >& >(
              this, &CCharacterPrimitivesGOC::OnCollisionFilterChanged));
    }
  }
  if (CCollisionLogicGOC* const logic = GetCollisionLogicGOC(mgr)) {
    logic->ConnectSetCollisionState(TFunctorR< void, CStateManager&, const NActorCollision::ECollisionState >(
        this, &CCharacterPrimitivesGOC::SetCollisionState));
    logic->ConnectIsAllCollisionEnabled(TFunctorR< const bool >(
        this, &CCharacterPrimitivesGOC::IsAllCollisionEnabled));
    logic->ConnectApplyDamage(CCollisionLogicGOC::TApplyDamageCallback(
                                  this, &CCharacterPrimitivesGOC::ApplyDamageToPrimitiveSets),
                              CCollisionLogicGOC::EApplyDamagePriority(0));
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, 0x7db10f4c)) {
    reset->ConnectReset(TFunctorR< void, CStateManager&, const NResetObject::SResetContext& >(
        this, &CCharacterPrimitivesGOC::Reset));
  }
  if (CFSMControllerGOC* const machine = FindComponent< CFSMControllerGOC >(mgr, entity, 0x8f6c4769)) {
    machine->ConnectConnectFSM(CFSMControllerGOC::TConnectFSMCallback(this, &CCharacterPrimitivesGOC::ConnectFSM),
                               CFSMControllerGOC::kCFP_Normal);
  }
}

void CCharacterPrimitivesGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  typedef CAnimationUserEventRouter::THandler THandler;
  CAnimationUserEventRouter* const router = NEntityUtils::AnimUserEventRouterFromEntity(mgr, *EntityGOC());
  if (router == nullptr) {
    return;
  }
  router->AddHandler(30100, THandler(this, &CCharacterPrimitivesGOC::HandleUseRuleSet));
  router->AddHandler(30101, THandler(this, &CCharacterPrimitivesGOC::HandleUseRuleSet));
  router->AddHandler(30102, THandler(this, &CCharacterPrimitivesGOC::HandleUseRuleSet));
  router->AddHandler(30103, THandler(this, &CCharacterPrimitivesGOC::HandleUseRuleSet));
  router->AddHandler(30104, THandler(this, &CCharacterPrimitivesGOC::HandleUseRuleSet));
  router->AddHandler(31200, THandler(this, &CCharacterPrimitivesGOC::HandleUseDamageInfo));
  router->AddHandler(31201, THandler(this, &CCharacterPrimitivesGOC::HandleUseDamageInfo));
  router->AddHandler(31202, THandler(this, &CCharacterPrimitivesGOC::HandleUseDamageInfo));
  router->AddHandler(31203, THandler(this, &CCharacterPrimitivesGOC::HandleUseDamageInfo));
  router->AddHandler(31204, THandler(this, &CCharacterPrimitivesGOC::HandleUseDamageInfo));
  router->AddHandler(31229, THandler(this, &CCharacterPrimitivesGOC::HandleUseDamageInfo));
  router->AddHandler(31010, THandler(this, &CCharacterPrimitivesGOC::HandleUseIgnoreList));
  router->AddHandler(20140, THandler(this, &CCharacterPrimitivesGOC::HandleEnablePrimitiveSet));
  router->AddHandler(20110, THandler(this, &CCharacterPrimitivesGOC::HandleDisablePrimitiveSet));
}

void CCharacterPrimitivesGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->AfterThink().Connect(mAfterThinkSlot);
  mAfterThinkSlot.SetActive(IsReallyActive());
}

void CCharacterPrimitivesGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  mAfterThinkSlot.SetActive(active);
  if (active) {
    if (CDynamicActorCollisionGOC* const collision = GetPhysicsComponent(mgr)) {
      mPostPhysicsSlot = collision->AddPostUpdateCallback(
          TFunctorR< void, CStateManager&, CDynamicActorCollisionGOC&, const float >(
              this,
              &CCharacterPrimitivesGOC::PostPhysicsUpdate));
    }
    mManager->Resume(mgr);
  } else {
    mManager->Suspend(mgr);
    mPostPhysicsSlot.reset(nullptr);
  }
}

void CCharacterPrimitivesGOC::PostPhysicsUpdate(CStateManager& mgr, CDynamicActorCollisionGOC& collision, float dt) {
  if (collision.IsReallyActive()) {
    mManager->Update(mgr, dt, CCharacterPrimitiveSet::kCI_TouchOnly);
    mManager->PostPhysicsUpdate(mgr, dt);
  }
}

NGeneration::EResetResult CCharacterPrimitivesGOC::ResetForGeneration(CStateManager& mgr,
                                                                      const NGeneration::SGenerateOptions& options) {
  if (!CacheRequiredComponents()) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
    return NGeneration::EResetResult(0);
  }
  CacheOptionalComponents();
  ResetPrimitivesToDefaultSettings(mgr);
  return NGeneration::EResetResult(0);
}

void CCharacterPrimitivesGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  ResetPrimitivesToDefaultSettings(mgr);
}

void CCharacterPrimitivesGOC::ResetPrimitivesToDefaultSettings(CStateManager& mgr) {
  for (CCharacterPrimitiveInfo& info : mInfos) {
    const uchar set = info.GetSet();
    if (info.GetProperties().x1f0_) {
      mManager->ActivateSet(mgr, set);
    } else {
      mManager->DeactivateSet(mgr, set);
    }
    mManager->SetCanBeRidden(mgr, set, info.GetProperties().x1f2_);
    mManager->SetIgnoreListEnabled(set, false);
    info.Reset();
  }
}

void CCharacterPrimitivesGOC::CreatePrimitiveSets(CStateManager& mgr) {
  const TSLdrVector< SLdrCharacterPrimitive >& primitives = Properties< SLdrCharacterPrimitives >().x8_;
  mCollidedWithSlots.reserve(primitives.size());
  const_cast< CChar* >(GetCharacter(mgr))->BuildPose();
  for (const SLdrCharacterPrimitive& primitive : primitives) {
    if (primitive.x0_.empty()) {
      continue;
    }
    const CCharacterPrimitiveSet::ECollisionInteraction interaction =
        CCharacterPrimitiveSet::ECollisionInteraction(primitive.x1d8_);
    const rstl::optional_object< float, true > ignoreTime =
        primitive.x1f3_ ? rstl::optional_object< float, true >(primitive.x1e4_) : rstl::optional_object< float, true >();
    const uchar set =
        mManager->AddPrimitiveSet(mgr, primitive.x0_, interaction, primitive.mCommonTouchData,
                                  CCharacterPrimitiveSet::EIgnoreListMode(primitive.mIgnoreListMode), primitive.mIgnoreOtherEntityTime,
                                  ignoreTime, CCharacterPrimitiveSet::ECanBeRidden(primitive.x1f2_), primitive.x110_);
    if (set == CManager::kNoSet) {
      continue;
    }
    ITouchableGOC* touchSet = mManager->TouchSetGOC(set);
    if (touchSet != nullptr && touchSet->GetInterfaceType() != EComponentInterfaceType(0x3f069be4)) {
      touchSet = nullptr;
    }
    const TUniqueId touchSetId = touchSet != nullptr ? touchSet->GetUniqueId() : kInvalidUniqueId;
    mInfos.push_back(CCharacterPrimitiveInfo(*this, EntityGOC()->GetAreaAssetId(), set, touchSetId, primitive));
    mInfoOfSet.insert(rstl::pair< uchar, uint >(set, uint(mInfos.size() - 1)));

    mManager->ConnectBoundsUpdatedCallback(
        set, TFunctorR< void, CStateManager&, const CAABox& >(this, &CCharacterPrimitivesGOC::AddToCompositeBounds));
    mManager->ConnectTouchCallback(
        set, TFunctorR< void, CStateManager&, const uchar, ITouchableGOC&, ITouchableGOC& >(
                 this, &CCharacterPrimitivesGOC::Touch));
    mManager->ConnectApplyDamageCallback(
        set, TFunctorR< void, CStateManager&, const uchar, const NDamageUtil::SDamageParameters&, const CDamageInfo&,
                        CDamageResult& >(this, &CCharacterPrimitivesGOC::ApplyDamageCallbackFromPrimitiveSet));
    mManager->ConnectGetOptionalDamageInfoFunctor(
        set, TFunctorR< const rstl::optional_object< CDamageInfo >, const uint >(
                 this, &CCharacterPrimitivesGOC::GetOptionalDamageInfo));
    if (!primitive.x188_.empty()) {
      touchSet->SelfTouchTags().TrySetBitValue(mgr.TouchManager()->GetApplyDamageTag(), true);
      touchSet->TouchedByTagsOnOther().TrySetBitValue(mgr.TouchManager()->GetDamageTag(), true);
    }
    if (interaction != CCharacterPrimitiveSet::kCI_TouchOnly) {
      CManager& manager = *mManager;
      if (!primitive.x1f1_) {
        CCollisionMaterial material = NCollisionFilterUtils::build_collision_material(primitive.x128_);
        if (primitive.x1f7_) {
          material.SetMaterialType(NCollisionMaterial::EMaterialType(primitive.mMaterialTypeEnum));
        }
        manager.SetCollisionMaterial(mgr, set, material);
        manager.SetCollisionFilter(mgr, set,
                                   NCollisionFilterUtils::build_collision_filter(primitive.x16a_, primitive.x13e_,
                                                                                 primitive.x178_, primitive.x154_));
      } else if (const CDynamicActorCollisionGOC* const collision = GetPhysicsComponent(mgr)) {
        const CPhysicsState& state = collision->GetPhysicsObject(mgr)->GetState();
        manager.SetCollisionMaterial(mgr, set, state.GetCollisionMaterial());
        manager.SetCollisionFilter(mgr, set, state.GetCollisionFilter());
      }
      mManager->ConnectCollidedWithCallback(
          set, TFunctorR< void, CStateManager&, const uchar, const TPhysicsObjectId&, ITouchableGOC&,
                          const CCollisionInfoList& >(this, &CCharacterPrimitivesGOC::CollidedWith));
      if (CCharacterPrimitivesCollisionGOC* const collision = mManager->CollisionGOC(set)) {
        mCollidedWithSlots.push_back(collision->AddCollidedWithCallback(
            TFunctorR< void, CStateManager&, CCharacterPrimitivesCollisionGOC&, const CCollisionInfoList& >(
                mManager.get(), &CManager::CollidedWith)));
      }
    }
    if (primitive.x1f0_) {
      mManager->ActivateSet(mgr, set);
    } else {
      mManager->DeactivateSet(mgr, set);
    }
  }
  if (!EntityGOC()->IsReallyActive()) {
    mManager->Suspend(mgr);
  }
}

void CCharacterPrimitivesGOC::Touch(CStateManager& mgr, uchar set, ITouchableGOC& self, ITouchableGOC& other) {
  const CCharacterPrimitiveInfo* const info = GetCharacterPrimitiveInfo(set);
  if (info == nullptr) {
    return;
  }
  CCollisionLogicGOC* const logic = GetCollisionLogicGOC(mgr);
  const rstl::optional_object< TLockedToken< CRuleSet > >& rules = GetOptionalRuleSetForInteraction(mgr, *info, other);
  if (rules.valid()) {
    const CRuleSet& ruleSet = ***rules;
    CContactResultsManager::SRuleResults results;
    if (logic != nullptr) {
      results = logic->Touch(mgr, self, other, ruleSet);
    } else {
      CCreatureRulesGOC* const creatureRules = GetCreatureRulesComponent(mgr);
      results = creatureRules->ResolveRulesForContact(
          mgr, ruleSet,
          creatureRules->BuildRuleParametersForEntityInteraction(mgr, *other.EntityGOC(), *self.EntityGOC(), &other,
                                                                 &self, EContactContext(1),
                                                                 CCreatureRulesGOC::EUseContactZoneResult(1)));
    }
    if (mManager->IsIgnoreListEnabled(set) && !results.mFirst.GetTypes().Has(EContactType(21))) {
      mManager->AddToIgnoreList(set, other.GetEntityUniqueId());
    }
  }
  if (logic != nullptr && info->GetProperties().x1f4_ && !logic->GetAvoidanceDisabled(mgr)) {
    ProcessClippingAvoidance(mgr, info, self, other);
  }
}

// Pushes what touched it out of the shape.
void CCharacterPrimitivesGOC::ProcessClippingAvoidance(CStateManager& mgr, const CCharacterPrimitiveInfo* info,
                                                       ITouchableGOC& self, ITouchableGOC& other) {
  const CEntityGOC& entity = *other.EntityGOC();
  const CCreatureMovementGOC* movement = nullptr;
  if (!info->GetProperties().x1f5_ || !entity.IsPlayer()) {
    if (!info->GetProperties().x1f6_ || !entity.HasAnyFlag(0x100)) {
      return;
    }
    movement = FindComponent< CCreatureMovementGOC >(mgr, entity, 0xa60a6693);
  }
  rstl::optional_object< CVector3f > direction;
  if (movement != nullptr) {
    direction = movement->GetSteeringDirection();
  }
  IPhysicsGOC* const physics = static_cast< IPhysicsGOC* >(mgr.ObjectManager().ComponentById(
      entity.GetFirstComponentByInterfaceType(mgr.ObjectManager(), EComponentInterfaceType(0xfbbdacd))));
  CPhysicsObject* const object = physics != nullptr ? physics->PhysicsObject(mgr) : nullptr;
  if (object == nullptr) {
    return;
  }
  const rstl::ncrc_ptr< IPrimitiveShapeData > shape =
      NTouchableUtils::GetFirstOverlappingShape(other.GetTouchBounds(mgr), self, CVector3f::skZeroVector);
  if (shape.get() == nullptr) {
    return;
  }
  const CTransform4f& xf = self.GetTouchableObjectTransform();
  const CVector3f& scale = self.GetTouchableObjectScale();
  const CVector3f center = NTouchableUtils::GetShapeCenter(
      *shape, NTouchableUtils::SShapeTransformData(xf, scale, CVector3f::skZeroVector));
  CPhysicsState& state = object->State();
  const CVector3f position = state.GetTranslation();
  CVector3f away(position.GetX() - center.GetX(), 0.f, position.GetZ() - center.GetZ());
  away.NormalizeOrZero();
  if (direction.valid() &&
      direction->GetX() * away.GetX() + direction->GetZ() * away.GetZ() < skTowardShapeCosine) {
    return; // it goes straight at it
  }
  const CVector3f velocity =
      entity.IsPlayer() ? NPlayerUtils::GetPlayerDesiredVelocity(entity, mgr)
                        : (state.GetTranslation() - state.GetPreviousTranslation()) *
                              FastReciprocalF(CGameArchitectureSupport::GetSimulationTimeStep());
  const float speed = velocity.Magnitude();
  const float minimum = info->GetProperties().x1e8_;
  state.AddMomentumlessImpulse((minimum - speed >= 0.f ? minimum : speed) * (state.GetMass() * away));
}

const bool CCharacterPrimitivesGOC::ApplyDamageToPrimitiveSets(
    CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info, CDamageResult& result,
    rstl::growable_reserved_vector< CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32 >& sets) {
  const uchar set = mManager->GetPrimitiveSetIdContainingPrimitive(parms.mTargetId);
  const CCharacterPrimitiveSet::SCharacterPrimitiveSetIds ids(parms.mTargetId, set);
  for (const CCharacterPrimitiveSet::SCharacterPrimitiveSetIds& done : sets) {
    if (done == ids) {
      return true;
    }
  }
  bool handled = false;
  bool hurts = false;
  if (set != CManager::kNoSet) {
    const rstl::optional_object< CDamageVulnerability > vulnerability = GetOptionalVulnerability(set);
    if (vulnerability.valid()) {
      hurts = vulnerability->GetResponseForDamage(info) != CDamageVulnerability::kR_Immune;
      handled = true;
    }
  }
  CTakeDamageGOC* const takeDamage = NDamageUtil::TakeDamage(mgr, *EntityGOC());
  if (takeDamage != nullptr && !handled) {
    hurts = takeDamage->IsHurtBy(mgr, info);
  }
  if (hurts) {
    const bool applied = mManager->ApplyDamage(mgr, parms, info, result, sets);
    handled |= applied;
    if (applied && takeDamage != nullptr) {
      if (parms.mKind == NDamageUtil::SDamageParameters::kK_Direct) {
        takeDamage->NotifyDamaged(mgr, parms.mOriginatorId, info, result);
      }
      return true;
    }
    return handled;
  }
  if (set != CManager::kNoSet) {
    sets.push_back(ids);
  }
  const CGameObjectComponent* const target = mgr.GetObjectManager().GetComponentById(parms.mTargetId);
  const bool touchable = target != nullptr && target->GetInterfaceType() == EComponentInterfaceType(0x3f069be4);
  const CContactResult contact = CContactResult::FromIdFlags(parms.mOriginatorId, TContactTypes(1ul << 5),
                                                             touchable ? parms.mTargetId : kInvalidUniqueId);
  GetCreatureRulesComponent(mgr)->AddContactResult(contact);
  return handled;
}

void CCharacterPrimitivesGOC::ApplyDamageCallbackFromPrimitiveSet(CStateManager& mgr, uchar set,
                                                                  const NDamageUtil::SDamageParameters& parms,
                                                                  const CDamageInfo& info, CDamageResult& result) {
  const rstl::optional_object< TLockedToken< CRuleSet > >& rules =
      GetOptionalContactRuleSet(mgr, GetCharacterPrimitiveInfo(set));
  if (rules.valid()) {
    GetCreatureRulesComponent(mgr)->ApplyDamage(mgr, ***rules, parms, info, result);
  } else if (CTakeDamageGOC* const takeDamage = FindComponent< CTakeDamageGOC >(mgr, *EntityGOC(), 0xbde4ab05)) {
    takeDamage->ApplyDamage(mgr, parms, info, result);
  }
}

rstl::optional_object< CDamageVulnerability > CCharacterPrimitivesGOC::GetOptionalVulnerability(uchar set) const {
  const CCharacterPrimitiveInfo* const info = GetCharacterPrimitiveInfo(set);
  if (info != nullptr && !info->GetProperties().x1b0_.empty()) {
    return CDamageVulnerability(info->GetProperties().x1b0_[0]);
  }
  return rstl::optional_object< CDamageVulnerability >();
}

rstl::optional_object< CDamageVulnerability > CCharacterPrimitivesGOC::GetOptionalVulnerability(TUniqueId id) const {
  const uchar set = mManager->GetPrimitiveSetIdContainingPrimitive(id);
  return set == CManager::kNoSet ? rstl::optional_object< CDamageVulnerability >() : GetOptionalVulnerability(set);
}

CDamageResult CCharacterPrimitivesGOC::GetDamageResult(const CStateManager& mgr, const CDamageInfo& info,
                                                       TUniqueId id) const {
  const rstl::optional_object< CDamageVulnerability > vulnerability = GetOptionalVulnerability(id);
  CDamageResult result = {kInvalidUniqueId, CDamageResult::kR_None, 0.f};
  if (!vulnerability.valid()) {
    return result;
  }
  if (!vulnerability->IsHurtBy(info)) {
    result.mResult = CDamageResult::EResult(1);
  } else {
    result.mDamage = vulnerability->GetDamageAmount(info);
    const CTakeDamageGOC* const takeDamage = FindComponent< CTakeDamageGOC >(mgr, *EntityGOC(), 0xbde4ab05);
    if (takeDamage == nullptr) {
      result.mResult = CDamageResult::kR_Damaged;
    } else if (!takeDamage->IsAlive(mgr)) {
      result.mResult = CDamageResult::kR_NoEffect;
    } else {
      result.mResult = takeDamage->GetRemainingHP(mgr) <= int(result.mDamage) ? CDamageResult::kR_Killed
                                                                              : CDamageResult::kR_Damaged;
    }
  }
  result.mTargetId = GetEntityUniqueId();
  return result;
}

bool CCharacterPrimitivesGOC::HasPrimitivesWithCollisionMaterialAndFilterInheritance() {
  for (const CCharacterPrimitiveInfo& info : mInfos) {
    if (info.GetProperties().x1f1_) {
      return true;
    }
  }
  return false;
}

const CCharacterPrimitivesGOC::CCharacterPrimitiveInfo*
CCharacterPrimitivesGOC::GetCharacterPrimitiveInfo(uchar set) const {
  const rstl::map< uchar, uint >::const_iterator it = mInfoOfSet.find(set);
  return it == mInfoOfSet.end() ? nullptr : mInfos.data() + it->second;
}

const CCharacterPrimitivesGOC::CCharacterPrimitiveInfo*
CCharacterPrimitivesGOC::GetCharacterPrimitiveInfo(const ITouchableGOC& touchable) const {
  for (rstl::map< uchar, uint >::const_iterator it = mInfoOfSet.begin(); it != mInfoOfSet.end(); ++it) {
    const CCharacterPrimitiveInfo* const info = GetCharacterPrimitiveInfo(it->first);
    if (info != nullptr && info->GetTouchSetId() == touchable.GetUniqueId()) {
      return info;
    }
  }
  return nullptr;
}

const CCharacterPrimitivesGOC::CCharacterPrimitiveInfo*
CCharacterPrimitivesGOC::GetCharacterPrimitiveInfo(TUniqueId id) const {
  const uchar set = mManager->GetPrimitiveSetIdContainingPrimitive(id);
  return set == CManager::kNoSet ? nullptr : GetCharacterPrimitiveInfo(set);
}

const CCharacterPrimitivesGOC::CCharacterPrimitiveInfo*
CCharacterPrimitivesGOC::GetCharacterPrimitiveInfo(TPhysicsObjectId id) const {
  const uchar set = mManager->GetPrimitiveSetIdForPhysicsObjectId(id);
  return set == CManager::kNoSet ? nullptr : GetCharacterPrimitiveInfo(set);
}

const rstl::optional_object< TLockedToken< CRuleSet > >&
CCharacterPrimitivesGOC::GetOptionalRuleSetForInteraction(const CStateManager& mgr, const CCharacterPrimitiveInfo& info,
                                                          const ITouchableGOC& other) const {
  const CCollisionLogicGOC* const logic = GetCollisionLogicGOC(mgr);
  if (logic != nullptr && logic->IsTouchDisabled()) {
    return skNoRuleSet;
  }
  return GetOptionalContactRuleSet(mgr, &info);
}

const rstl::optional_object< TLockedToken< CRuleSet > >&
CCharacterPrimitivesGOC::GetOptionalContactRuleSet(const CStateManager& mgr, const CCharacterPrimitiveInfo* info) const {
  if (info != nullptr && info->GetRuleSet().valid()) {
    return info->GetRuleSet();
  }
  const CCollisionLogicGOC* const logic = GetCollisionLogicGOC(mgr);
  return logic != nullptr ? logic->GetContactRuleSet() : skNoRuleSet;
}

const rstl::optional_object< TLockedToken< CRuleSet > >&
CCharacterPrimitivesGOC::GetOptionalContactRuleSet(const CStateManager& mgr, uchar set) const {
  return GetOptionalContactRuleSet(mgr, GetCharacterPrimitiveInfo(set));
}

void CCharacterPrimitivesGOC::CollidedWith(CStateManager& mgr, uchar set, const TPhysicsObjectId& id,
                                           ITouchableGOC& self, const CCollisionInfoList& list) {
  CCollisionLogicGOC* const logic = GetCollisionLogicGOC(mgr);
  const CCharacterPrimitiveInfo* const info = logic != nullptr ? GetCharacterPrimitiveInfo(set) : nullptr;
  if (info == nullptr) {
    return;
  }
  const rstl::optional_object< TLockedToken< CRuleSet > >& rules = GetOptionalContactRuleSet(mgr, info);
  if (!rules.valid()) {
    return;
  }
  logic->ResolveCollisionContact(mgr, id, self, list, ***rules);
  if (mManager->IsIgnoreListEnabled(set)) {
    for (const CCollisionImpact& impact : list.GetImpacts()) {
      if (const CGameObjectComponent* const other =
              NContactUtils::GetOtherTouchableGOC(mgr, impact.GetOtherContact(id))) {
        mManager->AddToIgnoreList(set, other->GetEntityUniqueId());
        return;
      }
    }
  }
}

const bool CCharacterPrimitivesGOC::IsAllCollisionEnabled() const {
  for (const CCharacterPrimitiveInfo& info : mInfos) {
    if (!mManager->IsSetActive(info.GetSet())) {
      return false;
    }
  }
  return true;
}

void CCharacterPrimitivesGOC::SetAllPrimitiveSetsActive(CStateManager& mgr, bool active) {
  for (int i = 0; i < mInfos.size(); ++i) {
    SetPrimitiveSetActive(mgr, uint(i), active);
  }
}

void CCharacterPrimitivesGOC::SetPrimitiveSetActive(CStateManager& mgr, uint index, bool active) {
  if (index < uint(mInfos.size())) {
    const uchar set = mInfos[index].GetSet();
    if (active) {
      mManager->ActivateSet(mgr, set);
    } else {
      mManager->DeactivateSet(mgr, set);
    }
  }
}

void CCharacterPrimitivesGOC::SetPrimitiveSetActive(CStateManager& mgr, const CStringCRC32& name, bool active) {
  const uchar set = mManager->GetPrimitiveSetIdByName(name);
  if (set != CManager::kNoSet) {
    if (active) {
      mManager->ActivateSet(mgr, set);
    } else {
      mManager->DeactivateSet(mgr, set);
    }
  }
}

uchar CCharacterPrimitivesGOC::GetPrimitiveSetIdByName(const CStringCRC32& name) const {
  return mManager->GetPrimitiveSetIdByName(name);
}

bool CCharacterPrimitivesGOC::IsPrimitiveSetActive(uchar set) const { return mManager->IsSetActive(set); }

bool CCharacterPrimitivesGOC::IsPrimitiveSetActive(const CStringCRC32& name) { return mManager->IsSetActive(name); }

void CCharacterPrimitivesGOC::EnableCharacterPrimitiveSet(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithIntegerData* const data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    SetPrimitiveSetActive(mgr, CStringCRC32(data->xc_), true);
  }
}

void CCharacterPrimitivesGOC::DisableCharacterPrimitiveSet(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithIntegerData* const data =
          SLdrFSMEditorFunctionWithIntegerData::GetProperties(properties)) {
    SetPrimitiveSetActive(mgr, CStringCRC32(data->xc_), false);
  }
}

void CCharacterPrimitivesGOC::SetPrimitiveSetIgnoreListEnabled(uint index, bool enabled) {
  if (index < uint(mInfos.size())) {
    mManager->SetIgnoreListEnabled(mInfos[index].GetSet(), enabled);
  }
}

void CCharacterPrimitivesGOC::SetPrimitiveSetIgnoreListEnabled(const CStringCRC32& name, bool enabled) {
  const uchar set = mManager->GetPrimitiveSetIdByName(name);
  if (set != CManager::kNoSet) {
    mManager->SetIgnoreListEnabled(set, enabled);
  }
}

bool CCharacterPrimitivesGOC::IsInIgnoreList(uchar set, TUniqueId id) const { return mManager->IsInIgnoreList(set, id); }

void CCharacterPrimitivesGOC::SetPrimitiveSetTargetEntityId(const CStringCRC32& name, TUniqueId id) {
  const uchar set = mManager->GetPrimitiveSetIdByName(name);
  if (set != CManager::kNoSet) {
    mManager->SetTargetEntityId(set, id);
  }
}

void CCharacterPrimitivesGOC::SetPrimitiveSetTargetEntityId(uchar set, TUniqueId id) {
  mManager->SetTargetEntityId(set, id);
}

const rstl::optional_object< CDamageInfo > CCharacterPrimitivesGOC::GetOptionalDamageInfo(uint index) const {
  if (index < uint(mInfos.size())) {
    return mInfos[index].GetDamageInfo();
  }
  return rstl::optional_object< CDamageInfo >();
}

void CCharacterPrimitivesGOC::ConnectGetOptionalDamageInfoFunctorOverride(
    uchar set, const TFunctorR< const rstl::optional_object< CDamageInfo >, const uint >& functor) {
  mManager->ConnectGetOptionalDamageInfoFunctor(set, functor);
}

CRuleStack* CCharacterPrimitivesGOC::RuleStack(uint index) { return &mInfos[index].RuleStack(); }

CRuleStack* CCharacterPrimitivesGOC::RuleStack(const CStringCRC32& name) {
  CCharacterPrimitiveInfo* const info = InfoByName(name);
  return info != nullptr ? &info->RuleStack() : nullptr;
}

int CCharacterPrimitivesGOC::GetCharacterPrimitiveSetIndexByName(const CStringCRC32& name) const {
  for (uint i = 0; i < uint(mInfos.size()); ++i) {
    if (mInfos[i].GetName() == name) {
      return int(i);
    }
  }
  return -1;
}

void CCharacterPrimitivesGOC::SelectRuleSet(uint index, uint ruleSet) { mInfos[index].SelectContactRuleSet(ruleSet); }

void CCharacterPrimitivesGOC::SelectRuleSet(const CStringCRC32& name, uint ruleSet) {
  if (CCharacterPrimitiveInfo* const info = InfoByName(name)) {
    info->SelectContactRuleSet(ruleSet);
  }
}

void CCharacterPrimitivesGOC::SelectDamageInfo(uint index, uint damageInfo) { mInfos[index].SelectDamageInfo(damageInfo); }

void CCharacterPrimitivesGOC::SelectDamageInfo(const CStringCRC32& name, uint damageInfo) {
  if (CCharacterPrimitiveInfo* const info = InfoByName(name)) {
    info->SelectDamageInfo(damageInfo);
  }
}

int CCharacterPrimitivesGOC::GetNumberOfRuleSets(uint index) const { return mInfos[index].GetNumberOfContactRuleSets(); }

int CCharacterPrimitivesGOC::GetNumberOfRuleSets(const CStringCRC32& name) const {
  const CCharacterPrimitiveInfo* const info = InfoByName(name);
  return info != nullptr ? info->GetNumberOfContactRuleSets() : 0;
}

int CCharacterPrimitivesGOC::GetNumberOfDamageInfos(const CStringCRC32& name) const {
  const CCharacterPrimitiveInfo* const info = InfoByName(name);
  return info != nullptr ? info->GetProperties().x188_.size() : 0;
}

bool CCharacterPrimitivesGOC::HasPrimitiveSetWithName(const CStringCRC32& name) const {
  return mManager->HasPrimitiveSetWithName(name);
}

const CTouchSetGOC* CCharacterPrimitivesGOC::GetPrimitiveSetTouchGOC(uint index) const {
  const CManager& manager = *mManager;
  return index < uint(mInfos.size()) ? manager.GetTouchSetGOC(mInfos[index].GetSet()) : nullptr;
}

CTouchSetGOC* CCharacterPrimitivesGOC::PrimitiveSetTouchGOC(uint index) {
  return index < uint(mInfos.size()) ? mManager->TouchSetGOC(mInfos[index].GetSet()) : nullptr;
}

const CPhysicsObject* CCharacterPrimitivesGOC::GetPrimitiveSetPhysicsObject(const CStateManager& mgr, uint index) const {
  return index < uint(mInfos.size()) ? mManager->GetPrimitiveSetPhysicsObject(mgr, mInfos[index].GetSet()) : nullptr;
}

CDynamicActorCollisionGOC* CCharacterPrimitivesGOC::GetPhysicsComponent(const CStateManager& mgr) const {
  return const_cast< CDynamicActorCollisionGOC* >(
      CDynamicActorCollisionGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mPhysicsComponentId)));
}

CCollisionLogicGOC* CCharacterPrimitivesGOC::GetCollisionLogicGOC(const CStateManager& mgr) const {
  return const_cast< CCollisionLogicGOC* >(
      CCollisionLogicGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCollisionLogicId)));
}

CRenderGOC* CCharacterPrimitivesGOC::GetRenderGOC(const CStateManager& mgr) const {
  return const_cast< CRenderGOC* >(CRenderGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mRenderId)));
}

CAnimationControllerGOC* CCharacterPrimitivesGOC::GetAnimationControllerGOC(const CStateManager& mgr) const {
  return const_cast< CAnimationControllerGOC* >(
      CAnimationControllerGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mAnimationControllerId)));
}

CCreatureRulesGOC* CCharacterPrimitivesGOC::GetCreatureRulesComponent(const CStateManager& mgr) const {
  return const_cast< CCreatureRulesGOC* >(
      CCreatureRulesGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mCreatureRulesId)));
}

const CChar* CCharacterPrimitivesGOC::GetCharacter(const CStateManager& mgr) const {
  if (const CAnimationControllerGOC* const animation = GetAnimationControllerGOC(mgr)) {
    return animation->GetCharacter();
  }
  return GetRenderGOC(mgr)->GetCharacter();
}

void CCharacterPrimitivesGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("EnableCharacterPrimitiveSet"),
       SFSMFunctionConnection::TCallback(
           this, &CCharacterPrimitivesGOC::EnableCharacterPrimitiveSet)},
      {FSM_NAME("DisableCharacterPrimitiveSet"),
       SFSMFunctionConnection::TCallback(
           this, &CCharacterPrimitivesGOC::DisableCharacterPrimitiveSet)},
  };
  machine.ConnectFunctions(functions, sizeof(functions) / sizeof(functions[0]));
}

void CCharacterPrimitivesGOC::OnCollisionMaterialChanged(CStateManager& mgr, const CCollisionMaterial& material) {
  for (const CCharacterPrimitiveInfo& info : mInfos) {
    if (info.GetProperties().x1f1_) {
      mManager->SetCollisionMaterial(mgr, info.GetSet(), material);
    }
  }
}

void CCharacterPrimitivesGOC::OnCollisionFilterChanged(CStateManager& mgr, const rstl::rc_ptr< ICollisionFilter >& filter) {
  for (const CCharacterPrimitiveInfo& info : mInfos) {
    if (info.GetProperties().x1f1_) {
      mManager->SetCollisionFilter(mgr, info.GetSet(), filter);
    }
  }
}

void CCharacterPrimitivesGOC::SetCollisionState(CStateManager& mgr, NActorCollision::ECollisionState state) {
  if (state == NActorCollision::ECollisionState(1)) {
    mManager->Resume(mgr);
  } else if (state == NActorCollision::ECollisionState(0)) {
    mManager->Suspend(mgr);
  }
}

void CCharacterPrimitivesGOC::AddToCompositeBounds(CStateManager& mgr, const CAABox& bounds) {
  if (CCollisionLogicGOC* const logic = GetCollisionLogicGOC(mgr)) {
    logic->AddToCompositeCollisionBounds(mgr, bounds);
  }
}

void CCharacterPrimitivesGOC::HandleUseRuleSet(CStateManager& mgr, const CAnimUserNotify& notify) {
  const CStringCRC32 name(notify.GetNameCRC());
  if (CRuleStack* const stack = RuleStack(name)) {
    const uint ruleSet = uint(notify.GetType() - 30099);
    switch (notify.GetValue()) {
    case 0:
      stack->SetBaseRuleset(ruleSet);
      SelectRuleSet(name, ruleSet);
      break;
    case 1:
      stack->PushRuleset(ruleSet);
      SelectRuleSet(name, ruleSet);
      break;
    case 2: {
      const CRuleStack::SPopped next = stack->TryPopRuleset(ruleSet);
      if (next.mValid) {
        SelectRuleSet(name, next.mId);
      }
      break;
    }
    }
  }
}

void CCharacterPrimitivesGOC::HandleUseDamageInfo(CStateManager& mgr, const CAnimUserNotify& notify) {
  const CStringCRC32 name(notify.GetNameCRC());
  SelectDamageInfo(name, notify.GetValue() == 1 ? GetDamageInfoIndexFromUserEvent(mgr, name, notify) : 0);
}

void CCharacterPrimitivesGOC::HandleUseIgnoreList(CStateManager& mgr, const CAnimUserNotify& notify) {
  const bool enabled = notify.GetValue() == 1;
  SetPrimitiveSetIgnoreListEnabled(CStringCRC32(notify.GetNameCRC()), enabled);
}

void CCharacterPrimitivesGOC::HandleEnablePrimitiveSet(CStateManager& mgr, const CAnimUserNotify& notify) {
  const bool active = notify.GetValue() == 1;
  SetPrimitiveSetActive(mgr, CStringCRC32(notify.GetNameCRC()), active);
}

void CCharacterPrimitivesGOC::HandleDisablePrimitiveSet(CStateManager& mgr, const CAnimUserNotify& notify) {
  const bool active = notify.GetValue() == 2;
  SetPrimitiveSetActive(mgr, CStringCRC32(notify.GetNameCRC()), active);
}

uint CCharacterPrimitivesGOC::GetDamageInfoIndexFromUserEvent(CStateManager& mgr, const CStringCRC32& name,
                                                              const CAnimUserNotify& notify) {
  if (notify.GetType() != 31229) {
    return uint(notify.GetType() - 31199);
  }
  const CCharacterPrimitiveInfo* const info = InfoByName(name); // one of them at random, by their weights
  if (info != nullptr && info->GetProperties().x188_.size() > 1) {
    const TSLdrVector< SLdrDamageInfo >& infos = info->GetProperties().x188_;
    int total = 0;
    for (const SLdrDamageInfo& damage : infos) {
      total += damage.xd0_;
    }
    if (total != 0) {
      CRandom16 random(EntityGOC()->GetArea()->Random().GetSeed());
      const int pick = random.RangeI(0, total - 1);
      int start = 0;
      for (int i = 0; i < infos.size(); ++i) {
        const int weight = infos[i].xd0_;
        if (pick >= start && pick < start + weight) {
          return uint(i);
        }
        start += weight;
      }
    }
  }
  return 0;
}

bool CCharacterPrimitivesGOC::ValidatePrimitiveSetName(const CStringCRC32& name) const {
  return mManager->HasPrimitiveSetWithName(name);
}

bool CCharacterPrimitivesGOC::ValidateRulesetScriptDataIndexForPrimitiveSet(const CStringCRC32& name, uint index) const {
  const CCharacterPrimitiveInfo* const info = InfoByName(name);
  return info != nullptr && index < uint(info->GetNumberOfContactRuleSets());
}

bool CCharacterPrimitivesGOC::ValidateDamageInfoScriptDataIndexForPrimitiveSet(const CStringCRC32& name,
                                                                               uint index) const {
  const CCharacterPrimitiveInfo* const info = InfoByName(name);
  return info != nullptr && index < uint(info->GetProperties().x188_.size());
}

COMPONENT_CONSTRUCT(CCharacterPrimitivesGOC)
COMPONENT_SIZE(CCharacterPrimitivesGOC)
