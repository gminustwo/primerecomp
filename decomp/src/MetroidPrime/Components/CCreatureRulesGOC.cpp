#include "MetroidPrime/Components/CCreatureRulesGOC.hpp"

#include "Kyoto/Animation/CAnimNotify.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CloseEnough.hpp"
#include "Kyoto/Physics/CPhysicsObject.hpp"
#include "MetroidPrime/CRuleAction.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/CTouchManager.hpp"
#include "MetroidPrime/Cameras/NCameraData.hpp"
#include "MetroidPrime/Components/CActorInteractionGOC.hpp"
#include "MetroidPrime/Components/CAnimationControllerGOC.hpp"
#include "MetroidPrime/Components/CAnimationMountRiderGOC.hpp"
#include "MetroidPrime/Components/CCharacterPrimitivesGOC.hpp"
#include "MetroidPrime/Components/CCollisionLogicGOC.hpp"
#include "MetroidPrime/Components/CCreatureAmbushBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureArmorGOC.hpp"
#include "MetroidPrime/Components/CCreatureHealthGOC.hpp"
#include "MetroidPrime/Components/CCreatureHitReactionBehaviorGOC.hpp"
#include "MetroidPrime/Components/CCreatureMovementGOC.hpp"
#include "MetroidPrime/Components/CCreatureSpawnBehaviorGOC.hpp"
#include "MetroidPrime/Components/CFSMControllerGOC.hpp"
#include "MetroidPrime/Components/CLiquidInhabitantGOC.hpp"
#include "MetroidPrime/Components/CResetObjectGOC.hpp"
#include "MetroidPrime/Components/CRuleSetManagerGOC.hpp"
#include "MetroidPrime/Components/CTakeDamageGOC.hpp"
#include "MetroidPrime/Components/CTouchableTriggerGOC.hpp"
#include "MetroidPrime/Components/CreatureComponentTypes.hpp"
#include "MetroidPrime/Components/IProjectileGOC.hpp"
#include "MetroidPrime/Components/ITouchableGOC.hpp"
#include "MetroidPrime/FSM/CFiniteStateMachineInstance.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorFunctionWithPASEnum.hpp"
#include "MetroidPrime/FSM/SLdrFSMEditorTriggerWithPASEnum.hpp"
#include "MetroidPrime/FindComponent.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NCreatureUtils.hpp"
#include "MetroidPrime/NEntityUtils.hpp"
#include "MetroidPrime/NRulesUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureRuleSetData.hpp"
#include "MetroidPrime/ScriptLoader/SLdrCreatureRules.hpp"
#include "MetroidPrime/ScriptLoader/SLdrDataEnumValueEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntEventCriteria.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScriptDataRuleConditionPayload.hpp"
#include "MetroidPrime/Typedefs/ActorModuleData/CCreatureRuleSetData.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_more.hpp"

static const uint kAnimationControllerType = 0xbca078f7;
static const uint kTakeDamageType = 0xbde4ab05;
static const uint kActorInteractionType = 0xc7b43da6;

static const int kUE_SetRuleCondition = 0x4e47; // the name is a guess

// The contact type each action of a creature answers, by EActionType.
static const EContactType skActionContactTypes[] = {
    EContactType(14), EContactType(27), EContactType(4),  EContactType(10), EContactType(18), EContactType(0),
    EContactType(28), EContactType(8),  EContactType(1),  EContactType(19), EContactType(23), EContactType(24),
    EContactType(11), EContactType(7),  EContactType(12), EContactType(5),  EContactType(31), EContactType(33),
};
static const uint skActionTypeCount = sizeof(skActionContactTypes) / sizeof(skActionContactTypes[0]);

// The zones that count for a touch, for the world and for the front and back.
static const NContactUtils::TContactZones skTouchZones(0x7f);
static const NContactUtils::TContactZones skWorldZones(0x1e);
static const NContactUtils::TContactZones skFrontBackZones(0x18);
static const NScriptMsg::EScriptEvent skSE_ContactedByAttackType = {0x1d5dc566};
static const NScriptMsg::EScriptEvent skSE_RuleEvent = {0x6f31009a};
static const CDamageInfo skNoDamage;
static const ETypedefInterfaceType skDataEnumCriteria = ETypedefInterfaceType(0xa62a133d);
static const ETypedefInterfaceType skIntCriteria = ETypedefInterfaceType(0x0ceae520);
static const uint kTouchableInterface = 0x3f069be4;
static const uint kCreatureAmbushBehaviorType = 0x6b3cdb28;
static const uint skRuleEventCount = 21;

// The names of the conditions, by EConditionType: the entity's own and another's.
static const uint skConditionNames[2][19] = {
    {'IHON', 'IDIE', 'IFLY', 'ISWM', 'IHSL', 'IIWV', 'IKNB', 'IBMP', 'IHRL', 'IBUR', 'IBPO', 'SJUG', 'IDOR', 'ISPA', 'ITSP',
     'ISTN', 'IARM', 'IAOV', 'IAWC'},
    {'OHON', 'ODIE', 'OFLY', 'OSWM', 'OHSL', 'OIWV', 'OKNB', 'OBMP', 'OHRL', 'OBUR', 'OCBP', 'OJUG', 'ODOR', 'OSPA', 'OTSP',
     'OSTN', 'OARM', 'OIOV', 'OIWC'},
};
// For damage: that it breaks a shield, that it is blocked, that there is an attack, and its type.
static const uint skDamageConditionNames[2][4] = {{'SAKB', 'SKBL', 'IATK', 'SATI'}, {'OAKB', 'OKBL', 'OATK', 'OATI'}};
static const uint skDamageSourceNames[] = {'ODMN', 'ODEL', 'ODSA', 'ODPL', 'ODBD', 'ODEN', 'ODDF'};

static inline void SetCondition(CCreatureRulesConditions& conditions, uint name, bool value) {
  conditions.CCreatureRulesConditions::SetCondition(name, CRuleValue(value));
}

static void SetDamageConditions(IRulesConditions& conditions, const CDamageDescriptor& damage,
                                CCreatureRulesGOC::EConditionType type, uint attackType) {
  const uint* const names = skDamageConditionNames[type];
  if (type == CCreatureRulesGOC::kCT_Other) {
    conditions.SetCondition('OIRD', CRuleValue((damage.GetSourceFlags() & 4) != 0));
    conditions.SetCondition('ODIK', CRuleValue((damage.GetSourceFlags() & 1) != 0));
    conditions.SetCondition('ODIF', CRuleValue((damage.GetSourceFlags() & 8) != 0));
    const uint source = uint(damage.GetDamageSource());
    if (source < sizeof(skDamageSourceNames) / sizeof(skDamageSourceNames[0])) {
      conditions.SetCondition(skDamageSourceNames[source], CRuleValue(true));
      conditions.SetCondition('ODAI', CRuleValue(source < 2));
    }
    const uint types = damage.GetDamageTypes().GetBits();
    conditions.SetCondition('ODPH', CRuleValue((types & 1) != 0));
    conditions.SetCondition('ODFI', CRuleValue((types & 2) != 0));
    conditions.SetCondition('ODIC', CRuleValue((types & 4) != 0));
    conditions.SetCondition('ODLI', CRuleValue((types & 8) != 0));
    conditions.SetCondition('ODLA', CRuleValue((types & 16) != 0));
  }
  CRuleValue attack;
  const bool attacks = !(damage.GetWeaponType() == CDataEnumValue::Invalid()) ||
                       (conditions.GetCondition(names[2], attack) && attack.GetBool());
  conditions.SetCondition(names[2], CRuleValue(attacks));
  if (attackType != uint(-1)) {
    conditions.SetCondition(attackType, CRuleValue(true));
    conditions.SetCondition(names[3], CRuleValue(CRuleValue::kT_FourCC, attackType));
  }
  if ((damage.GetSourceFlags() & 0x10) != 0) {
    conditions.SetCondition(names[0], CRuleValue(true));
  }
  if ((damage.GetSourceFlags() & 0x20) != 0) {
    conditions.SetCondition(names[1], CRuleValue(true));
  }
}

COMPONENT_CASTS_SOURCE(CCreatureRulesGOC, 0x4a8d8e14)

CCreatureRulesGOC::CCreatureRulesGOC(SGOComponentInfo& info)
: ICreatureComponentGOC(info)
, mThinkSlot(*this, &CCreatureRulesGOC::Think)
, mAfterTouchSlot(*this, &CCreatureRulesGOC::AfterTouch)
, mRuleSetData(nullptr)
, mContactResults(uint(Properties< SLdrCreatureRules >().xc_))
, mResult(CContactResult::None())
, x2e0_(0)
, mContactZone(NContactUtils::kCZ_Unknown0)
, x2e8_(0)
, mCalculateSelfContactZone()
, mCalculateHitReactContactZone()
, mCalculateKnockBackContactZone()
, mCalculateBumpReactContactZone()
, mCalculateHurlContactZone()
, mCalculateIceDamageContactZone() {
  mIgnored.reserve(uint(Properties< SLdrCreatureRules >().xc_));
}

CCreatureRulesGOC::~CCreatureRulesGOC() {}

COMPONENT_TYPE_SOURCE(CCreatureRulesGOC, 0x4a8d8e14)

void CCreatureRulesGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x9d3fe83d:
    OnAction_SetScriptDataRuleCondition(mgr, msg, PayloadOf< SLdrScriptDataRuleConditionPayload >(msg));
    break;
  }
}

void CCreatureRulesGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
  mAfterTouchSlot.SetActive(IsReallyActive());
}

void CCreatureRulesGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  EntityGOC()->GetArea()->AfterTouch().Connect(mAfterTouchSlot);
}

void CCreatureRulesGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
  mAfterTouchSlot.Disconnect();
  mProcessContactSlot = rstl::single_ptr< ISlot >();
}

void CCreatureRulesGOC::OnAction_SetScriptDataRuleCondition(CStateManager& mgr, const CScriptMsg& msg,
                                                            const SLdrScriptDataRuleConditionPayload& payload) {
  if (IsReallyActive()) {
    SetScriptDataCondition(mgr, payload.x8_, payload.xc_);
  }
}

TUniqueId CCreatureRulesGOC::SRuleParameters::GetOtherEntityId() const {
  return mOther != nullptr ? mOther->GetUniqueId() : kInvalidUniqueId;
}

TUniqueId CCreatureRulesGOC::SRuleParameters::GetSelfEntityId() const {
  return mSelf != nullptr ? mSelf->GetUniqueId() : kInvalidUniqueId;
}

void CCreatureRulesGOC::SRuleParameters::ResolveTypeGOCs(CStateManager& mgr) {
  if (mOther != nullptr) {
    mOtherTakeDamage = FindComponent< CTakeDamageGOC >(mgr, *mOther, kTakeDamageType);
    mOtherInteraction = FindComponent< CActorInteractionGOC >(mgr, *mOther, kActorInteractionType);
    mOtherOriginatorId = NRulesUtils::get_damage_originator_id(mgr, mOther);
  }
  if (mSelf != nullptr) {
    mSelfTakeDamage = FindComponent< CTakeDamageGOC >(mgr, *mSelf, kTakeDamageType);
    mSelfInteraction = FindComponent< CActorInteractionGOC >(mgr, *mSelf, kActorInteractionType);
    mSelfOriginatorId = NRulesUtils::get_damage_originator_id(mgr, mSelf);
  }
}

CCreatureRulesGOC::SRuleParameters::SRuleParameters(
    CStateManager& mgr, CEntityGOC& other, CEntityGOC& self, NContactUtils::EContactZone zone0,
    NContactUtils::EContactZone zone1, NContactUtils::EContactZone zone2, NContactUtils::EContactZone zone3,
    EContactContext context, bool x318, const rstl::optional_object< CDamageInfo >& otherDamage,
    const rstl::optional_object< CDamageInfo >& selfDamage, TUniqueId x30c, TUniqueId x310, float x314)
: mOtherDamage(otherDamage)
, mSelfDamage(selfDamage)
, mOther(&other)
, mSelf(&self)
, mOtherTakeDamage(nullptr)
, mSelfTakeDamage(nullptr)
, mOtherInteraction(nullptr)
, mSelfInteraction(nullptr)
, mScriptAction(kSA_None)
, mZones{zone0, zone1, zone2, zone3}
, x2fc_(-1)
, mContext(context)
, mOtherOriginatorId(kInvalidUniqueId)
, mSelfOriginatorId(kInvalidUniqueId)
, x30c_(x30c)
, x310_(x310)
, x314_(x314)
, x318_(x318) {
  ResolveTypeGOCs(mgr);
}

void CCreatureRulesGOC::Think(CStateManager& mgr, float dt) { UpdateContactRuleIgnoreList(dt); }

void CCreatureRulesGOC::AfterTouch(CStateManager& mgr) {
  mContactResults.ExecuteResults(
      mgr, CContactResultsManager::TResultCallback(this, &CCreatureRulesGOC::OnProcessedContact));
}

const CRuleSetEvaluator::EActionResult CCreatureRulesGOC::RunAction(const CRuleAction& action) {
  return mActions.UpdateActionIfPresent(action);
}

NGeneration::EResetResult CCreatureRulesGOC::ResetForGeneration(CStateManager& mgr,
                                                                const NGeneration::SGenerateOptions& options) {
  Reset(mgr, NResetObject::SResetContext(0));
  return NGeneration::EResetResult(0);
}

void CCreatureRulesGOC::Reset(CStateManager& mgr, const NResetObject::SResetContext& context) {
  mIgnored.clear();
  ResetParameters();
  for (CRuleValue& value : mScriptDataConditions) {
    value = CRuleValue(false);
  }
}

void CCreatureRulesGOC::SetScriptDataCondition(const CStateManager& mgr, const CStringCRC32& name, bool value) {
  for (int i = 0; i < mScriptDataConditions.size(); ++i) {
    if (mRuleSetData->GetRuleConditionName(i) == name) {
      mScriptDataConditions[i] = CRuleValue(value);
      return;
    }
  }
}

bool CCreatureRulesGOC::GetScriptDataConditionValue(const CStringCRC32& name, CRuleValue& out) const {
  for (int i = 0; i < mScriptDataConditions.size(); ++i) {
    if (mRuleSetData->GetRuleConditionName(i) == name) {
      out = mScriptDataConditions[i];
      return true;
    }
  }
  return false;
}

bool CCreatureRulesGOC::IsContactRuleExecutionAllowed(TUniqueId id) const { return !IsIgnoringContactRules(id); }

bool CCreatureRulesGOC::AddToContactRuleIgnoreList(TUniqueId id, float time) {
  if (__builtin_fabsf(time) < 0.00001f || id == kInvalidUniqueId || IsIgnoringContactRules(id)) {
    return true;
  }
  if (mIgnored.size() < mIgnored.capacity()) {
    mIgnored.push_back(SIgnored(id, time));
    return true;
  }
  return false;
}

void CCreatureRulesGOC::RemoveFromContactRuleIgnoreList(TUniqueId id) {
  for (rstl::vector< SIgnored >::iterator it = mIgnored.begin(); it != mIgnored.end(); ++it) {
    if (it->mId == id) {
      mIgnored.erase(it);
      return;
    }
  }
}

bool CCreatureRulesGOC::IsIgnoringContactRules(TUniqueId id) const {
  for (const SIgnored& ignored : mIgnored) {
    if (ignored.mId == id) {
      return true;
    }
  }
  return false;
}

void CCreatureRulesGOC::UpdateContactRuleIgnoreList(float dt) {
  for (rstl::vector< SIgnored >::iterator it = mIgnored.begin(); it != mIgnored.end();) {
    if (it->mId != kInvalidUniqueId) {
      const float left = it->mTime - dt;
      it->mTime = 0.f - left >= 0.f ? 0.f : left;
      if (it->mTime == 0.f) {
        it->mId = kInvalidUniqueId;
      }
    }
    if (it->mId == kInvalidUniqueId) {
      it = mIgnored.erase(it);
    } else {
      ++it;
    }
  }
}

void CCreatureRulesGOC::ResetParameters() {
  mConditions.ClearConditions();
  mActions.Clear();
  ResetResults();
  mContactResults.Reset();
  x2e0_ = 0;
  mContactZone = NContactUtils::kCZ_Unknown0;
  x2e8_ = 0;
}

void CCreatureRulesGOC::ResetResults() { mResult = CContactResult::None(); }

void CCreatureRulesGOC::ResetCachedResults(CStateManager& mgr) { ResetResults(); }

void CCreatureRulesGOC::HandleFSMUpdateCompleted(CStateManager& mgr, float dt) { ResetResults(); }

void CCreatureRulesGOC::OverrideDamageInfo(const CDamageInfo& info) { mResult.SetDamageInfo(info); }

void CCreatureRulesGOC::AddContactResult(const CContactResult& result) {
  if (mResult.IsNone()) {
    mResult = result;
  } else {
    mResult.MergeContactResult(result);
  }
}

bool CCreatureRulesGOC::HasActionRequest(NCreaturePasDefs::EActionType type) const {
  return uint(type) < skActionTypeCount && mResult.mTypes.Has(skActionContactTypes[type]);
}

bool CCreatureRulesGOC::HasAnyHitReactionRequest() const {
  return (mResult.mTypes.GetBits() & CContactResult::skHitReactionRequest.GetBits()) != 0;
}

void CCreatureRulesGOC::ConsumeActionType(NCreaturePasDefs::EActionType type) {
  if (uint(type) < skActionTypeCount && int(type) != 5) {
    mResult.mTypes.Set(skActionContactTypes[type], false);
  }
}

uint CCreatureRulesGOC::GetPassedRuleIndex() const { return uint(mEvaluator.GetPassedRule()); }

bool CCreatureRulesGOC::IsAttacking(const CStateManager& mgr) const {
  for (const TQuestionCallback& callback : mIsAttacking) {
    if (callback(mgr)) {
      return true;
    }
  }
  return false;
}

bool CCreatureRulesGOC::CausesBump(const CStateManager& mgr) const {
  for (const TQuestionCallback& callback : mShouldCauseBump) {
    if (callback(mgr)) {
      return true;
    }
  }
  return false;
}

void CCreatureRulesGOC::OnProcessedContact(CStateManager& mgr, const CContactResultsManager::SRuleResults& results) {}

void CCreatureRulesGOC::NotifyControlBeamReaction(CStateManager& mgr, const CContactResult& a,
                                                  const CContactResult& b) {
  for (const TControlBeamCallback& callback : mControlBeamReaction) {
    callback(mgr, a, b);
  }
}

void CCreatureRulesGOC::NotifyShouldEvadeId(TUniqueId id) {
  for (const TShouldEvadeCallback& callback : mShouldEvade) {
    callback(id);
  }
}

void CCreatureRulesGOC::NotifyAppliedDamage(CStateManager& mgr, TUniqueId id, const CDamageInfo& damage) {
  for (const TAppliedDamageCallback& callback : mAppliedDamage) {
    callback(mgr, id, damage);
  }
}

void CCreatureRulesGOC::NotifyGrappleReaction(CStateManager& mgr, TUniqueId id) {
  for (const TGrappleCallback& callback : mGrappleReaction) {
    callback(mgr, id);
  }
}

void CCreatureRulesGOC::NotifyProcessAnyContact(CStateManager& mgr, const CContactResult& result) {
  for (const TAnyContactCallback& callback : mProcessAnyContact) {
    callback(mgr, result);
  }
}

inline void CCreatureRulesGOC::CallZoneFunctor(const TContactZoneCallback& callback, const CStateManager& mgr,
                                               TUniqueId id, const CDamageInfo& damage) {
  if (callback) {
    const TUniqueId originator = damage.GetOriginatorId();
    mContactZone = callback(mgr, originator != kInvalidUniqueId ? originator : id, mContactZone, damage);
  }
}

void CCreatureRulesGOC::CalculateKnockBackContactZone(const CStateManager& mgr, TUniqueId id,
                                                      const CDamageInfo& damage) {
  CallZoneFunctor(mCalculateKnockBackContactZone, mgr, id, damage);
}

void CCreatureRulesGOC::CalculateHitReactContactZone(const CStateManager& mgr, TUniqueId id,
                                                     const CDamageInfo& damage) {
  CallZoneFunctor(mCalculateHitReactContactZone, mgr, id, damage);
}

void CCreatureRulesGOC::CalculateBumpReactContactZone(const CStateManager& mgr, TUniqueId id,
                                                      const CDamageInfo& damage) {
  CallZoneFunctor(mCalculateBumpReactContactZone, mgr, id, damage);
}

void CCreatureRulesGOC::CalculateHurlReactContactZone(const CStateManager& mgr, TUniqueId id,
                                                      const CDamageInfo& damage) {
  CallZoneFunctor(mCalculateHurlContactZone, mgr, id, damage);
}

void CCreatureRulesGOC::CalculateIceDamageContactZone(const CStateManager& mgr, TUniqueId id,
                                                      const CDamageInfo& damage) {
  CallZoneFunctor(mCalculateIceDamageContactZone, mgr, id, damage);
}

void CCreatureRulesGOC::ConnectCalculateSelfContactZoneFunctor(const TSelfContactZoneCallback& callback) {
  mCalculateSelfContactZone = callback;
}

void CCreatureRulesGOC::DisconnectCalculateSelfContactZoneFunctor() {
  mCalculateSelfContactZone = TSelfContactZoneCallback();
}

void CCreatureRulesGOC::ConnectAppliedDamage(const TAppliedDamageCallback& callback) {
  rstl::reserve_more(mAppliedDamage, 1);
  mAppliedDamage.push_back(callback);
}

void CCreatureRulesGOC::ConnectKnockbackReaction(const TKnockbackCallback& callback) {
  rstl::reserve_more(mKnockbackReaction, 1);
  mKnockbackReaction.push_back(callback);
}

void CCreatureRulesGOC::ConnectShouldCauseBump(const TQuestionCallback& callback) {
  rstl::reserve_more(mShouldCauseBump, 1);
  mShouldCauseBump.push_back(callback);
}

void CCreatureRulesGOC::ConnectIsAttackingFunctor(const TQuestionCallback& callback) {
  rstl::reserve_more(mIsAttacking, 1);
  mIsAttacking.push_back(callback);
}

void CCreatureRulesGOC::ConnectNotifyShouldEvadeId(const TShouldEvadeCallback& callback) {
  rstl::reserve_more(mShouldEvade, 1);
  mShouldEvade.push_back(callback);
}

void CCreatureRulesGOC::ConnectGrappleReaction(const TGrappleCallback& callback) {
  rstl::reserve_more(mGrappleReaction, 1);
  mGrappleReaction.push_back(callback);
}

void CCreatureRulesGOC::ConnectControlBeamReaction(const TControlBeamCallback& callback) {
  rstl::reserve_more(mControlBeamReaction, 1);
  mControlBeamReaction.push_back(callback);
}

void CCreatureRulesGOC::ConnectProcessAnyContact(const TAnyContactCallback& callback) {
  rstl::reserve_more(mProcessAnyContact, 1);
  mProcessAnyContact.push_back(callback);
}

void CCreatureRulesGOC::ConnectSetRuleConditions(const TSetConditionsCallback& callback) {
  rstl::reserve_more(mSetRuleConditions, 1);
  mSetRuleConditions.push_back(callback);
}

void CCreatureRulesGOC::ConnectCalculateKnockBackContactZone(const TContactZoneCallback& callback) {
  mCalculateKnockBackContactZone = callback;
}

void CCreatureRulesGOC::ConnectCalculateHitReactContactZone(const TContactZoneCallback& callback) {
  mCalculateHitReactContactZone = callback;
}

void CCreatureRulesGOC::ConnectCalculateIceDamageContactZone(const TContactZoneCallback& callback) {
  mCalculateIceDamageContactZone = callback;
}

void CCreatureRulesGOC::ConnectCalculateBumpReactContactZone(const TContactZoneCallback& callback) {
  mCalculateBumpReactContactZone = callback;
}

void CCreatureRulesGOC::ConnectCalculateHurlContactZone(const TContactZoneCallback& callback) {
  mCalculateHurlContactZone = callback;
}

bool CCreatureRulesGOC::HasActionRequest(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties);
  return data != nullptr && HasActionRequest(NCreaturePasDefs::EActionType(data->mParameter.GetValue()));
}

bool CCreatureRulesGOC::HasAnyHitReactionRequest(CStateManager& mgr, const CFSMProperties& properties) const {
  return HasAnyHitReactionRequest();
}

bool CCreatureRulesGOC::OtherAttackTypeIs(CStateManager& mgr, const CFSMProperties& properties) const {
  const SLdrFSMEditorTriggerWithPASEnum* const data = SLdrFSMEditorTriggerWithPASEnum::GetProperties(properties);
  if (data == nullptr) {
    return false;
  }
  const CDataEnumValue& type = NCreatureUtils::attack_type_data_enum_from_pasdef_enum(
      NCreaturePasDefs::EAttackType(data->mParameter.GetValue()));
  return type.IsValid() && type == mResult.mDamageInfo.GetWeaponType();
}

bool CCreatureRulesGOC::IsAttacking(CStateManager& mgr, const CFSMProperties& properties) const {
  return IsAttacking(mgr);
}

void CCreatureRulesGOC::ConsumeActionRequest(CStateManager& mgr, const CFSMProperties& properties, float dt) {
  if (const SLdrFSMEditorFunctionWithPASEnum* const data = SLdrFSMEditorFunctionWithPASEnum::GetProperties(properties)) {
    ConsumeActionType(NCreaturePasDefs::EActionType(data->mParameter.GetValue()));
  }
}

void CCreatureRulesGOC::AddAnimationUserEventHandlers(CStateManager& mgr) {
  if (CAnimationControllerGOC* const controller =
          FindComponent< CAnimationControllerGOC >(mgr, *EntityGOC(), kAnimationControllerType)) {
    controller->UserEventRouter().AddHandler(
        kUE_SetRuleCondition, CAnimationUserEventRouter::THandler(this, &CCreatureRulesGOC::HandleSetCondition));
  }
}

void CCreatureRulesGOC::HandleSetCondition(CStateManager& mgr, const CAnimUserNotify& notify) {
  SetScriptDataCondition(mgr, CStringCRC32(notify.GetNameCRC()), notify.GetValue() == 1);
}

CCreatureRulesGOC::SRuleParameters
CCreatureRulesGOC::BuildRuleParametersForLiquidInteraction(CStateManager& mgr, CEntityGOC& self) const {
  return SRuleParameters(mgr, nullptr, &self, SRuleParameters::kSA_Unknown0, NContactUtils::kCZ_Unknown0,
                         NContactUtils::kCZ_Unknown0, NContactUtils::kCZ_Unknown0, NContactUtils::kCZ_Unknown0,
                         kCC_Liquid);
}

// What the rules come to for one side: whom it touched, with whose damage.
static inline void SetContact(CContactResult& contact, bool none, TContactTypes types, TUniqueId id, TUniqueId originator,
                              const rstl::optional_object< CDamageInfo >& damage,
                              const rstl::optional_object< CDamageInfo >& answer, TUniqueId x178) {
  if (types.GetBits() == 1) {
    if (none) {
      contact = CContactResult::FromIdFlags(id, TContactTypes(1), x178);
    }
    return;
  }
  contact.MoveFrom(CContactResult(
      NRulesUtils::get_modified_damage_info(types, originator, damage.valid() ? *damage : skNoDamage), types, id,
      answer.valid() ? answer->GetWeaponType() : CDataEnumValue::Invalid(), x178));
}

inline void CCreatureRulesGOC::FindSelfContact(const SRuleParameters& parameters, CContactResult& self) {
  SetContact(self, mActions.HasNoneResult(), mActions.GetSelfContactType(), parameters.GetOtherEntityId(),
             parameters.mOtherOriginatorId, parameters.mOtherDamage, parameters.mSelfDamage, parameters.x310_);
}

inline void CCreatureRulesGOC::FindSelfAndOtherContact(const CRuleSet& rules, const SRuleParameters& parameters,
                                                       CContactResult& other, CContactResult& self) {
  ApplyRules(rules, NDamageUtil::SDamageParameters(kInvalidUniqueId, kInvalidUniqueId,
                                                   NDamageUtil::SDamageParameters::kK_Direct));
  if (mEvaluator.GetPassedRule() == -1) {
    return;
  }
  const TContactTypes selfTypes = mActions.GetSelfContactType();
  const TContactTypes otherTypes = mActions.GetOtherContactType();
  SetContact(self, mActions.HasNoneResult(), selfTypes, parameters.GetOtherEntityId(), parameters.mOtherOriginatorId,
             parameters.mOtherDamage, parameters.mSelfDamage, parameters.x310_);
  SetContact(other, mActions.HasNoneResult(), otherTypes, parameters.GetSelfEntityId(), parameters.mSelfOriginatorId,
             parameters.mSelfDamage, parameters.mOtherDamage, parameters.x310_);
}

inline void CCreatureRulesGOC::SetSelfZoneConditions() {
  SetCondition(mConditions, 'IHTO', x2e0_ == NContactUtils::kCZ_Unknown1);
  SetCondition(mConditions, 'IHUN', x2e0_ == NContactUtils::kCZ_Unknown2);
  SetCondition(mConditions, 'IHFR', x2e0_ == NContactUtils::kCZ_Unknown3);
  SetCondition(mConditions, 'IHFS', x2e8_ == uint(NContactUtils::kCZ_Unknown3));
  SetCondition(mConditions, 'IHBA', x2e0_ == NContactUtils::kCZ_Unknown4);
  SetCondition(mConditions, 'IHBS', x2e8_ == uint(NContactUtils::kCZ_Unknown4));
  SetCondition(mConditions, 'IHLE', x2e0_ == NContactUtils::kCZ_Unknown5);
  SetCondition(mConditions, 'IHRT', x2e0_ == NContactUtils::kCZ_Unknown6);
}

void CCreatureRulesGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  ConnectFunctors(mgr);
  AddAnimationUserEventHandlers(mgr);
}

void CCreatureRulesGOC::ConnectFunctors(CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  if (CTakeDamageGOC* const takeDamage = FindComponent< CTakeDamageGOC >(mgr, entity, kTakeDamageType)) {
    mProcessContactSlot =
        takeDamage->ContactManager().ProcessContactSignal().Connect({this, &CCreatureRulesGOC::ProcessContact});
  }
  if (CResetObjectGOC* const reset = FindComponent< CResetObjectGOC >(mgr, entity, kGOC_ResetObject)) {
    reset->ConnectReset({this, &CCreatureRulesGOC::Reset});
  }
  if (CFSMControllerGOC* const controller = FindComponent< CFSMControllerGOC >(mgr, entity, kGOC_FSMController)) {
    controller->ConnectConnectFSM({this, &CCreatureRulesGOC::ConnectFSM}, CFSMControllerGOC::EConnectFSMPriority(1));
  }
  if (CAnimationControllerGOC* const animation =
          FindComponent< CAnimationControllerGOC >(mgr, entity, kAnimationControllerType)) {
    animation->ConnectAnimationFSMUpdateCompleted({this, &CCreatureRulesGOC::HandleFSMUpdateCompleted});
  }
}

void CCreatureRulesGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  ICreatureComponentGOC::AreaEntitiesLoaded(mgr);
  const CRuleSetManagerGOC* const manager = CRuleSetManagerGOC::CastToConstPtr(
      mgr.ObjectManager().GetComponentById(mgr.GameData()->GetRuleSetManagerId()));
  if (manager == nullptr) {
    mgr.ObjectManager().DeleteEntityRequest(*this);
  } else {
    const CCreatureRuleSetData& data = manager->GetRuleSetData();
    mConditions.Initialize(data.GetScriptData());
    mRuleSetData = &data;
    const SLdrCreatureRuleSetData& script = data.GetScriptData();
    mScriptDataConditions.reserve(ulong(long(script.mRuleConditions.size())));
    for (int i = 0; i < script.mRuleConditions.size(); ++i) {
      mScriptDataConditions.push_back(CRuleValue(false));
    }
  }
  mActions.Initialize();
  mEvaluator.ConnectRunAction(CRuleSetEvaluator::TRunActionCallback(this, &CCreatureRulesGOC::RunAction));
}

CCreatureRulesGOC::SRuleParameters CCreatureRulesGOC::BuildRuleParametersForEntityInteraction(
    CStateManager& mgr, CEntityGOC& other, CEntityGOC& self, const ITouchableGOC* otherTouchable,
    const ITouchableGOC* selfTouchable, EContactContext context, EUseContactZoneResult useContactZoneResult) const {
  const NContactUtils::EContactZone zone0 =
      useContactZoneResult == kUCZR_Yes
          ? NContactUtils::GetContactZone(mgr, other, self, NContactUtils::kUTB_No, skTouchZones,
                                          rstl::optional_object< CTransform4f >())
          : NContactUtils::kCZ_Unknown0;
  const NContactUtils::EContactZone zone2 =
      mCalculateSelfContactZone ? mCalculateSelfContactZone(mgr, self, other)
                                : NContactUtils::GetAnimationContactZone(mgr, self, other, NContactUtils::kUTB_No,
                                                                         rstl::optional_object< CTransform4f >());
  const NContactUtils::EContactZone zone1 =
      useContactZoneResult == kUCZR_Yes
          ? NContactUtils::GetContactZone(mgr, self, other, NContactUtils::kUTB_No, skTouchZones,
                                          rstl::optional_object< CTransform4f >())
          : NContactUtils::kCZ_Unknown0;
  const NContactUtils::EContactZone zone3 =
      useContactZoneResult == kUCZR_Yes
          ? NContactUtils::GetContactZone(mgr, self, other, NContactUtils::kUTB_No, skFrontBackZones,
                                          rstl::optional_object< CTransform4f >())
          : NContactUtils::kCZ_Unknown0;
  const bool damages =
      otherTouchable != nullptr && otherTouchable->GetSelfTouchTags().IsBitSet(mgr.TouchManager()->GetDamageTag());
  return SRuleParameters(
      mgr, *other.EntityGOC(), *self.EntityGOC(), zone0, zone1, zone2, zone3, context, damages,
      otherTouchable != nullptr ? otherTouchable->GetOptionalDamageInfo() : rstl::optional_object< CDamageInfo >(),
      selfTouchable != nullptr ? selfTouchable->GetOptionalDamageInfo() : rstl::optional_object< CDamageInfo >(),
      otherTouchable != nullptr ? otherTouchable->GetUniqueId() : kInvalidUniqueId,
      selfTouchable != nullptr ? selfTouchable->GetUniqueId() : kInvalidUniqueId,
      otherTouchable != nullptr ? otherTouchable->GetIgnoreEntityOnContactTime() : 0.f);
}

CCreatureRulesGOC::SRuleParameters CCreatureRulesGOC::BuildRuleParametersForWorldInteraction(
    CStateManager& mgr, const CVector3f& position, CEntityGOC* other, CEntityGOC& self, const CPhysicsObject& object,
    const CCreatureMovementGOC* movement) const {
  const NContactUtils::EContactZone zone = NContactUtils::CalculateContactZone(
      mgr, position, movement, object.GetTransform(), object.GetTransformedCollisionBounds(), skWorldZones);
  return SRuleParameters(mgr, other, &self, SRuleParameters::kSA_Unknown0, NContactUtils::kCZ_Unknown0, zone, zone, zone,
                         kCC_Entity);
}

CContactResultsManager::SRuleResults CCreatureRulesGOC::ResolveRulesForContact(CStateManager& mgr, const CRuleSet& rules,
                                                                               const SRuleParameters& parameters) {
  CContactResultsManager::SRuleResults results;
  if (IsIgnoringContactRules(parameters.x30c_) || IsIgnoringContactRules(parameters.GetOtherEntityId())) {
    return results;
  }
  results = ExecuteRuleSet(mgr, rules, parameters);
  if (!results.mSecond.IsNone() || !results.mFirst.IsNone()) {
    mContactResults.Add(mgr, results);
    if (parameters.x30c_ != kInvalidUniqueId) {
      AddToContactRuleIgnoreList(parameters.x30c_, Properties< SLdrCreatureRules >().x8_);
    }
    if (parameters.x30c_ == kInvalidUniqueId || parameters.x314_ > 0.f) {
      AddToContactRuleIgnoreList(parameters.GetOtherEntityId(),
                                 CMath::FastMax(parameters.x314_, Properties< SLdrCreatureRules >().x8_));
    }
  }
  if (results.mFirst.IsNone()) {
    return results;
  }
  if ((results.mFirst.GetTypes().GetBits() & 0x200000) == 0) {
    const CGameObjectComponent* const other = mgr.ObjectManager().GetComponentById(parameters.GetOtherEntityId());
    const CEntityGOC* const entity = other != nullptr ? other->EntityGOC() : nullptr;
    if (entity == nullptr) {
      return results;
    }
    const TUniqueId touchable =
        entity->GetFirstComponentByInterfaceType(mgr.GetObjectManager(), EComponentInterfaceType(kTouchableInterface));
    if (CTouchableTriggerGOC::CastToConstPtr(mgr.ObjectManager().GetComponentById(touchable)) == nullptr) {
      return results;
    }
  }
  RemoveFromContactRuleIgnoreList(parameters.x30c_);
  RemoveFromContactRuleIgnoreList(parameters.GetOtherEntityId());
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(parameters.x310_);
  if (component != nullptr && component->GetInterfaceType() == EComponentInterfaceType(kTouchableInterface)) {
    ITouchableGOC* const touchable = static_cast< ITouchableGOC* >(component);
    touchable->RemoveFromIgnoreList(parameters.x30c_);
    touchable->RemoveFromIgnoreList(parameters.GetOtherEntityId());
  }
  return results;
}

CContactResultsManager::SRuleResults CCreatureRulesGOC::ExecuteRuleSet(CStateManager& mgr, const CRuleSet& rules,
                                                                       const SRuleParameters& parameters) {
  CContactResult first = CContactResult::None();
  CContactResult second = CContactResult::None();
  PreviewContactResult(mgr, rules, parameters, first, second);
  return CContactResultsManager::SRuleResults(first, parameters.GetOtherEntityId(), second, parameters.GetSelfEntityId(),
                                              rules.GetId(), mEvaluator.GetPassedRule());
}

CContactResultsManager::SRuleResults CCreatureRulesGOC::ResolveRulesForScripting(CStateManager& mgr, const CRuleSet& rules,
                                                                                 SRuleParameters::EScriptAction action) {
  const SRuleParameters parameters(mgr, nullptr, EntityGOC(), action, NContactUtils::kCZ_Unknown0,
                                   NContactUtils::kCZ_Unknown0, NContactUtils::kCZ_Unknown0, NContactUtils::kCZ_Unknown0,
                                   kCC_ScriptedDamage);
  const CContactResultsManager::SRuleResults results = ExecuteRuleSet(mgr, rules, parameters);
  mContactResults.Add(mgr, results);
  return results;
}

CContactResultsManager::SRuleResults CCreatureRulesGOC::ApplyDamage(CStateManager& mgr, const CRuleSet& rules,
                                                                    const NDamageUtil::SDamageParameters& parms,
                                                                    const CDamageInfo& info, CDamageResult& result) {
  mConditions.ClearConditions();
  mActions.Clear();
  SetCondition(mConditions, 'CIED', true);
  SetCondition(mConditions, 'OIRD', (info.GetSourceFlags() & 4) != 0);
  SetCondition(mConditions, 'RSIK', (info.GetSourceFlags() & 1) != 0);
  CEntityGOC* const self = EntityGOC();
  {
    CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(parms.mOriginatorId);
    CEntityGOC* const other = component != nullptr ? component->EntityGOC() : nullptr;
    if (other == nullptr) {
      UpdateConditions(mgr, *self, mConditions, kCT_Self);
    } else {
      const NContactUtils::EContactZone zone2 =
          mCalculateSelfContactZone ? mCalculateSelfContactZone(mgr, *other, *self)
                                    : NContactUtils::GetAnimationContactZone(mgr, *self, *other, NContactUtils::kUTB_Yes,
                                                                             rstl::optional_object< CTransform4f >());
      const NContactUtils::EContactZone zone0 = NContactUtils::GetContactZone(
          mgr, *other, *self, NContactUtils::kUTB_Yes, skTouchZones, rstl::optional_object< CTransform4f >());
      const NContactUtils::EContactZone zone1 = NContactUtils::GetContactZone(
          mgr, *self, *other, NContactUtils::kUTB_Yes, skTouchZones, rstl::optional_object< CTransform4f >());
      const NContactUtils::EContactZone zone3 = NContactUtils::GetFrontBackContactZone(
          mgr, *self, *other, NContactUtils::kUTB_Yes, rstl::optional_object< CTransform4f >());
      SRuleParameters parameters(other, self, zone0, zone1, zone2, zone3, info, parms);
      parameters.ResolveTypeGOCs(mgr);
      UpdateConditions(mgr, parameters);
    }
  }
  ApplyRules(rules, parms);
  if (mEvaluator.GetPassedRule() == -1) {
    return CContactResultsManager::SRuleResults();
  }
  if (parms.mKind == NDamageUtil::SDamageParameters::kK_Direct) {
    const uint offset = uint(mActions.GetScriptEventOffset());
    if (offset < skRuleEventCount) {
      const SConnectionRange connections = GetConnectionRange(skSE_RuleEvent, skIntCriteria);
      SConnectionRange::const_iterator connection = connections.begin();
      const SConnectionRange::const_iterator end = connections.end();
      for (; connection != end; ++connection) {
        if (static_cast< const SLdrIntEventCriteria& >(*connection->mCriteria).x8_ == offset) {
          QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(),
                                           NScriptMsg::SOriginator(GetUniqueId()));
        }
      }
    }
  }
  if (mActions.HasNoneResult()) {
    const CContactResult contact =
        CContactResult::FromIdFlags(parms.mOriginatorId, TContactTypes(1), kInvalidUniqueId);
    return CContactResultsManager::SRuleResults(CContactResult::None(), kInvalidUniqueId, contact, self->GetUniqueId(),
                                                rules.GetId(), mEvaluator.GetPassedRule());
  }
  const TContactTypes selfTypes = mActions.GetSelfContactType();
  const TContactTypes otherTypes = mActions.GetOtherContactType();
  if (selfTypes.GetBits() == 1 && otherTypes.GetBits() == 1) {
    return CContactResultsManager::SRuleResults();
  }
  const CGameObjectComponent* const component = mgr.ObjectManager().GetComponentById(parms.mOriginatorId);
  const CEntityGOC* const other = component != nullptr ? component->EntityGOC() : nullptr;
  TUniqueId projectileOriginator = kInvalidUniqueId;
  if (other != nullptr) {
    if (const IProjectileGOC* const projectile = NEntityUtils::GetProjectileGOC(mgr, *other)) {
      projectileOriginator = projectile->GetOriginatorEntityId();
    }
  }
  CContactResult selfContact(
      NRulesUtils::get_modified_damage_info(selfTypes, NRulesUtils::get_damage_originator_id(mgr, other), info), selfTypes,
      parms.mOriginatorId, CDataEnumValue::Invalid(), parms.mTargetId);
  selfContact.x16c_ = projectileOriginator;
  if (!selfContact.IsNone()) {
    result = {self->GetUniqueId(), CDamageResult::kR_None, 0.f};
    if ((selfContact.GetTypes().GetBits() & 0x30040) != 0) {
      if (const CCharacterPrimitivesGOC* const primitives =
              FindComponent< CCharacterPrimitivesGOC >(mgr, *self, kGOC_CharacterPrimitives)) {
        result = primitives->GetDamageResult(mgr, info, parms.mTargetId);
      }
      if (result.mResult == CDamageResult::kR_None) {
        if (const CCreatureHealthGOC* const health =
                FindComponent< CCreatureHealthGOC >(mgr, *self, kGOC_CreatureHealth)) {
          result = health->GetDamageResult(mgr, selfContact.mDamageInfo, rstl::optional_object< CDamageResult >());
        }
      }
    } else if ((selfContact.GetTypes().GetBits() & 0x140000000) != 0) {
      if (const CCreatureArmorGOC* const armor = FindComponent< CCreatureArmorGOC >(mgr, *self, kGOC_CreatureArmor)) {
        if (armor->GetArmor() > 0.f && (selfContact.GetTypes().GetBits() & 0x100000000) != 0) {
          result = {armor->GetEntityUniqueId(), CDamageResult::kR_NowDead, armor->GetArmor()};
        } else {
          result = armor->GetDamageResult(mgr, selfContact.mDamageInfo);
        }
      }
    }
    if (result.mResult != CDamageResult::kR_None) {
      selfContact.x150_ = result;
    }
    NCameraData::determine_combat_screen_shake(mgr, selfContact.mDamageInfo, result);
  }
  CContactResult otherContact(
      NRulesUtils::get_modified_damage_info(otherTypes, NRulesUtils::get_damage_originator_id(mgr, self), CDamageInfo()),
      otherTypes, self->GetUniqueId(), info.GetWeaponType(), kInvalidUniqueId);
  if ((otherContact.GetTypes().GetBits() & 0x8000) != 0) {
    result.mResult = CDamageResult::EResult(1);
  }
  const CContactResultsManager::SRuleResults results(otherContact, parms.mOriginatorId, selfContact, self->GetUniqueId(),
                                                     rules.GetId(), mEvaluator.GetPassedRule());
  if (parms.mKind == NDamageUtil::SDamageParameters::kK_Direct) {
    mContactResults.Add(mgr, results);
  }
  return results;
}

void CCreatureRulesGOC::UpdateConditions(const CStateManager& mgr, const SRuleParameters& parameters) {
  SetCondition(mConditions, 'CITO', parameters.mContext == kCC_Unknown1);
  SetCondition(mConditions, 'CICO', parameters.mContext == kCC_Entity);
  SetCondition(mConditions, 'CISC', parameters.mContext == kCC_ScriptedDamage);
  SetCondition(mConditions, 'CIWS', parameters.mContext == kCC_Liquid);
  SetCondition(mConditions, 'OISW', parameters.mScriptAction == SRuleParameters::kSA_Unknown0);
  SetCondition(mConditions, 'RSIK', parameters.x2fc_ == 1);
  SetCondition(mConditions, 'RSKI', parameters.x2fc_ == 0);
  if (parameters.mOther != nullptr && parameters.mSelf != nullptr) {
    const NContactUtils::EContactZone zone = parameters.mZones[0];
    x2e0_ = parameters.mZones[1];
    mContactZone = parameters.mZones[2];
    x2e8_ = parameters.mZones[3];
    SetCondition(mConditions, 'OHTO', zone == NContactUtils::kCZ_Unknown1);
    SetCondition(mConditions, 'OHUN', zone == NContactUtils::kCZ_Unknown2);
    SetCondition(mConditions, 'OHFR', zone == NContactUtils::kCZ_Unknown3);
    SetCondition(mConditions, 'OHBA', zone == NContactUtils::kCZ_Unknown4);
    SetCondition(mConditions, 'OHLT', zone == NContactUtils::kCZ_Unknown5);
    SetCondition(mConditions, 'OHRT', zone == NContactUtils::kCZ_Unknown6);
    SetSelfZoneConditions();
    if (const CCharacterPrimitivesGOC* const primitives =
            FindComponent< CCharacterPrimitivesGOC >(mgr, *EntityGOC(), kGOC_CharacterPrimitives)) {
      SetCondition(mConditions, 'OIIG', primitives->IsInIgnoreList(0xff, parameters.mOther->GetUniqueId()));
    }
  } else if (parameters.mScriptAction == SRuleParameters::kSA_Unknown0) {
    x2e0_ = parameters.mZones[1];
    mContactZone = parameters.mZones[2];
    x2e8_ = parameters.mZones[3];
    SetSelfZoneConditions();
  } else {
    x2e0_ = 0;
    mContactZone = NContactUtils::kCZ_Unknown0;
    x2e8_ = 0;
  }
  if (parameters.mOtherInteraction != nullptr) {
    parameters.mOtherInteraction->UpdateConditions(mgr, *parameters.mSelf, mConditions);
  }
  SetCondition(mConditions, 'OTDM', parameters.x318_ && parameters.mOtherTakeDamage != nullptr);
  if (parameters.mOtherDamage.valid()) {
    const CDamageInfo& damage = *parameters.mOtherDamage;
    CDamageResult::EResult result = CDamageResult::kR_None;
    if (parameters.x2a8_.valid()) {
      if (const CCharacterPrimitivesGOC* const primitives =
              FindComponent< CCharacterPrimitivesGOC >(mgr, *EntityGOC(), kGOC_CharacterPrimitives)) {
        result = primitives->GetDamageResult(mgr, damage, parameters.x2a8_->mTargetId).mResult;
      }
    }
    if (result == CDamageResult::kR_None) {
      if (const CCreatureHealthGOC* const health =
              FindComponent< CCreatureHealthGOC >(mgr, *EntityGOC(), kGOC_CreatureHealth)) {
        if (health->CanReflect(damage)) {
          result = CDamageResult::EResult(1);
        } else if (health->IsHurtBy(damage)) {
          result = health->GetDamageResult(mgr, damage, rstl::optional_object< CDamageResult >()).mResult;
        }
      }
    }
    const bool kills = result == CDamageResult::kR_NowDead || result == CDamageResult::kR_Killed || int(result) == 6;
    SetCondition(mConditions, 'OTDD', result == CDamageResult::kR_Damaged || kills);
    SetCondition(mConditions, 'ODKI', kills);
    SetCondition(mConditions, 'ODIR', int(result) == 1);
    if (const CCreatureArmorGOC* const armor =
            FindComponent< CCreatureArmorGOC >(mgr, *EntityGOC(), kGOC_CreatureArmor)) {
      if (armor->IsHurtBy(damage)) {
        SetCondition(mConditions, 'OTDA', true);
      }
      if (armor->DamageWillDestroyArmor(damage)) {
        SetCondition(mConditions, 'ODDA', true);
      }
    }
    SetDamageConditions(mConditions, damage, kCT_Other, mRuleSetData->GetOtherAttackType4CC(damage.GetWeaponType()));
  }
  if (parameters.mSelfDamage.valid()) {
    SetDamageConditions(mConditions, *parameters.mSelfDamage, kCT_Self,
                        mRuleSetData->GetSelfAttackType4CC(parameters.mSelfDamage->GetWeaponType()));
  } else {
    SetCondition(mConditions, 'IATK', IsAttacking(mgr));
  }
  UpdateConditions(mgr, *parameters.mSelf, mConditions, kCT_Self);
}

void CCreatureRulesGOC::UpdateConditions(const CStateManager& mgr, const CEntityGOC& entity,
                                         CCreatureRulesConditions& conditions, EConditionType type) const {
  const uint* const names = skConditionNames[type];
  IRulesConditions& out = conditions;
  if (const CCreatureHealthGOC* const health =
          FindComponent< CCreatureHealthGOC >(mgr, entity, kGOC_CreatureHealth)) {
    out.SetCondition(names[1], CRuleValue(health->IsDying()));
    out.SetCondition(names[0], CRuleValue(health->GetHealthAsInt() == 1));
    out.SetCondition(names[6], CRuleValue(health->IsInKnockback()));
    out.SetCondition(names[7], CRuleValue(health->GetX102c()));
    out.SetCondition(names[8], CRuleValue(health->GetX102d()));
    out.SetCondition(names[11], CRuleValue(0));
    out.SetCondition(names[15], CRuleValue(health->GetX1032()));
  }
  if (const CCreatureMovementGOC* const movement =
          FindComponent< CCreatureMovementGOC >(mgr, entity, kGOC_CreatureMovement)) {
    out.SetCondition(names[2], CRuleValue(int(movement->GetMovementContext()) == 2 && !movement->IsGravityEnabled(mgr)));
    out.SetCondition(names[3], CRuleValue(int(movement->GetMovementContext()) == 3));
    out.SetCondition(names[9], CRuleValue(int(movement->GetMovementContext()) == 4));
    out.SetCondition(names[18], CRuleValue(int(movement->GetMovementContext()) == 5));
  }
  out.SetCondition(names[10], CRuleValue(CausesBump(mgr)));
  if (const CAnimationMountRiderGOC* const mount =
          FindComponent< CAnimationMountRiderGOC >(mgr, entity, kGOC_AnimationMountRider)) {
    out.SetCondition(names[4], CRuleValue(!mount->GetRiderIds().empty()));
  }
  if (const CLiquidInhabitantGOC* const liquid =
          FindComponent< CLiquidInhabitantGOC >(mgr, entity, kGOC_LiquidInhabitant)) {
    out.SetCondition(names[5], CRuleValue(liquid->IsInLiquid()));
  }
  if (const CCreatureAmbushBehaviorGOC* const ambush =
          FindComponent< CCreatureAmbushBehaviorGOC >(mgr, entity, kCreatureAmbushBehaviorType)) {
    out.SetCondition(names[12], CRuleValue(ambush->IsDormant()));
  }
  if (const CCreatureSpawnBehaviorGOC* const spawn =
          FindComponent< CCreatureSpawnBehaviorGOC >(mgr, entity, kGOC_CreatureSpawnBehavior)) {
    out.SetCondition(names[13], CRuleValue(spawn->IsInSpawn()));
  }
  if (const CCreatureArmorGOC* const armor =
          FindComponent< CCreatureArmorGOC >(mgr, entity, kGOC_CreatureArmor)) {
    out.SetCondition(names[16], CRuleValue(armor->GetArmor() > 0.f));
  }
  out.SetCondition(names[17], CRuleValue(NEntityUtils::IsOnScreenAndVisible(mgr, entity)));
  for (int i = 0; i < mScriptDataConditions.size(); ++i) {
    const uint name = mRuleSetData->GetRuleCondition4CC(i, type == kCT_Self);
    if (name != uint(-1)) {
      out.SetCondition(name, mScriptDataConditions[i]);
    }
  }
  for (const TSetConditionsCallback& callback : mSetRuleConditions) {
    callback(mgr, conditions, type);
  }
}

void CCreatureRulesGOC::ApplyRules(const CRuleSet& rules, const NDamageUtil::SDamageParameters& parms) {
  mEvaluator.Evaluate(rules, mConditions.GetConditionValueMap(), parms);
}

void CCreatureRulesGOC::PreviewContactResultFromContact(const CStateManager& mgr, const CRuleSet& rules,
                                                        const SRuleParameters& parameters, CContactResult& other,
                                                        CContactResult& self) {
  other = CContactResult::None();
  self = CContactResult::None();
  FindSelfAndOtherContact(rules, parameters, other, self);
}

void CCreatureRulesGOC::CalculateContactResultFromEntityContact(const CStateManager& mgr, const CRuleSet& rules,
                                                                const SRuleParameters& parameters,
                                                                CContactResult& other, CContactResult& self) {
  other = CContactResult::None();
  self = CContactResult::None();
  FindSelfAndOtherContact(rules, parameters, other, self);
}

void CCreatureRulesGOC::PreviewContactResultFromScriptedDamage(const CStateManager& mgr, const CRuleSet& rules,
                                                               const SRuleParameters& parameters, CContactResult& other,
                                                               CContactResult& self) {
  other = CContactResult::None();
  self = CContactResult::None();
  ApplyRules(rules, NDamageUtil::SDamageParameters(kInvalidUniqueId, kInvalidUniqueId,
                                                   NDamageUtil::SDamageParameters::kK_Direct));
  if (mEvaluator.GetPassedRule() != -1) {
    FindSelfContact(parameters, self);
  }
}

const CContactResult CCreatureRulesGOC::ProcessContact(CStateManager& mgr, const CContactResult& a,
                                                       const CContactResult& b) {
  const CGameObjectComponent* const component = mgr.ObjectManager().GetComponentById(a.x168_);
  const CEntityGOC* const other = component != nullptr ? component->EntityGOC() : nullptr;
  if ((a.GetTypes().GetBits() & (1ul << 34)) != 0) {
    NotifyControlBeamReaction(mgr, a, b);
    return a;
  }
  const CEntityGOC& entity = *EntityGOC();
  if (CCreatureArmorGOC* const armor = FindComponent< CCreatureArmorGOC >(mgr, entity, kGOC_CreatureArmor)) {
    armor->ApplyContactDamage(mgr, a);
  }
  bool alive = true;
  if (CCreatureHealthGOC* const health = FindComponent< CCreatureHealthGOC >(mgr, entity, kGOC_CreatureHealth)) {
    health->ApplyContactDamage(mgr, a, b);
    alive = !close_enough(health->GetHealth(), 0.f);
  }
  const ulong types = a.GetTypes().GetBits();
  if ((types & 0x218045d02) != 0) {
    if ((types & 0x40000) != 0 || (alive && (types & 0x1000) != 0)) {
      CalculateKnockBackContactZone(mgr, a.x168_, a.mDamageInfo);
    }
    if ((alive && (types & 0x800) != 0) || (a.GetTypes().GetBits() & 0x200004000) != 0) {
      CalculateHitReactContactZone(mgr, a.x168_, a.mDamageInfo);
    }
    if ((a.GetTypes().GetBits() & 0x20000000) != 0) {
      if (CCreatureHitReactionBehaviorGOC* const reaction =
              FindComponent< CCreatureHitReactionBehaviorGOC >(mgr, entity, kGOC_CreatureHitReactionBehavior)) {
        reaction->AddX228();
      }
    }
    if ((a.GetTypes().GetBits() & 2) != 0) {
      CalculateBumpReactContactZone(mgr, a.x168_, a.mDamageInfo);
    }
    if ((a.GetTypes().GetBits() & 0x400) != 0 || ((types & 0x1800) != 0 && !alive)) {
      CalculateHurlReactContactZone(mgr, a.x168_, a.mDamageInfo);
    }
    if ((a.GetTypes().GetBits() & 0x40) != 0 && !close_enough(a.mDamageInfo.GetDamageAmount()[2], 0.f)) {
      CalculateIceDamageContactZone(mgr, a.x168_, a.mDamageInfo);
    }
    CalculateKnockbackDirection(mgr, a.x168_, a.mDamageInfo);
  }
  if ((a.GetTypes().GetBits() & 0x880000) != 0) {
    NotifyShouldEvadeId(a.x168_);
  }
  if ((a.GetTypes().GetBits() & 8) != 0 && (other == nullptr || !other->HasAnyFlag(0x100))) {
    NotifyAppliedDamage(mgr, a.x168_, b.mDamageInfo);
  }
  if ((a.GetTypes().GetBits() & 0x4000000) != 0) {
    NotifyGrappleReaction(mgr, a.x168_);
  }
  if ((a.GetTypes().GetBits() & 0x2000000) != 0) {
    const CCollisionLogicGOC* const logic = FindComponent< CCollisionLogicGOC >(mgr, entity, kGOC_CollisionLogic);
    if (other != nullptr && logic != nullptr) {
      logic->NotifyForceObject(mgr, other->GetFirstComponentByInterfaceType(
                                        mgr.GetObjectManager(), EComponentInterfaceType(kTouchableInterface)));
    }
  }
  NotifyProcessAnyContact(mgr, a);
  NotifyContactedByAttackType(mgr, a);
  AddContactResult(a);
  return a;
}

void CCreatureRulesGOC::NotifyContactedByAttackType(CStateManager& mgr, const CContactResult& result) {
  if (result.IsNone() || !result.mDamageInfo.GetWeaponType().IsValid()) {
    return;
  }
  const NScriptMsg::SOriginator originator(GetUniqueId());
  const SConnectionRange connections = GetConnectionRange(skSE_ContactedByAttackType, skDataEnumCriteria);
  SConnectionRange::const_iterator connection = connections.begin();
  const SConnectionRange::const_iterator end = connections.end();
  for (; connection != end; ++connection) {
    if (static_cast< const SLdrDataEnumValueEventCriteria& >(*connection->mCriteria).x8_ ==
        result.mDamageInfo.GetWeaponType()) {
      QueueScriptMessagesForConnection(mgr, *connection, rstl::rc_ptr< const SLdrActionPayload >(), originator);
    }
  }
}

bool CCreatureRulesGOC::AllowingPerfectTimingAttacks() const {
  static const CStringCRC32 skAllow = CStringCRC32::CreateFromString("AllowPerfectTimingAttack");
  CRuleValue value;
  return GetScriptDataConditionValue(skAllow, value) && value.GetBool();
}

void CCreatureRulesGOC::PreviewContactResult(const CStateManager& mgr, const CRuleSet& rules,
                                             const SRuleParameters& parameters, CContactResult& other,
                                             CContactResult& self) {
  mConditions.ClearConditions();
  mActions.Clear();
  UpdateConditions(mgr, parameters);
  if (parameters.mContext == kCC_ScriptedDamage) {
    PreviewContactResultFromScriptedDamage(mgr, rules, parameters, other, self);
  } else if (parameters.mScriptAction == SRuleParameters::kSA_None) {
    PreviewContactResultFromContact(mgr, rules, parameters, other, self);
  } else {
    CalculateContactResultFromEntityContact(mgr, rules, parameters, other, self);
  }
}

void CCreatureRulesGOC::CalculateKnockbackDirection(const CStateManager& mgr, TUniqueId id,
                                                    const CDamageInfo& damage) {
  const CGameObjectComponent* const attacker = mgr.GetObjectManager().GetComponentByIdEvenIfInLimbo(id);
  const CVector3f direction = NRulesUtils::calculate_knockback_direction(
      mgr, attacker != nullptr ? attacker->EntityGOC() : nullptr, EntityGOC(), damage);
  for (const TKnockbackCallback& callback : mKnockbackReaction) {
    const TUniqueId originator = damage.GetOriginatorId();
    callback(mgr, direction, originator != kInvalidUniqueId ? originator : id, mContactZone, damage);
  }
}

void CCreatureRulesGOC::ConnectFSM(CFiniteStateMachineInstance& machine) {
  const SFSMTriggerConnection triggers[] = {
      {FSM_NAME("HasActionRequest"),
       SFSMTriggerConnection::TCallback(
           this, static_cast< bool (CCreatureRulesGOC::*)(CStateManager&, const CFSMProperties&) const >(
                     &CCreatureRulesGOC::HasActionRequest))},
      {FSM_NAME("HasAnyHitReactionRequest"),
       SFSMTriggerConnection::TCallback(
           this, static_cast< bool (CCreatureRulesGOC::*)(CStateManager&, const CFSMProperties&) const >(
                     &CCreatureRulesGOC::HasAnyHitReactionRequest))},
      {FSM_NAME("OtherAttackTypeIs"), SFSMTriggerConnection::TCallback(this, &CCreatureRulesGOC::OtherAttackTypeIs)},
      {FSM_NAME("Rules_IsAttacking"),
       SFSMTriggerConnection::TCallback(
           this, static_cast< bool (CCreatureRulesGOC::*)(CStateManager&, const CFSMProperties&) const >(
                     &CCreatureRulesGOC::IsAttacking))},
  };
  machine.ConnectTriggers(triggers, 4);
  const SFSMFunctionConnection functions[] = {
      {FSM_NAME("ConsumeActionRequest"),
       SFSMFunctionConnection::TCallback(this, &CCreatureRulesGOC::ConsumeActionRequest)},
  };
  machine.ConnectFunctions(functions, 1);
}

COMPONENT_CONSTRUCT(CCreatureRulesGOC)
COMPONENT_SIZE(CCreatureRulesGOC)
