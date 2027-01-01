#pragma once

#include "MetroidPrime/CContactResultsManager.hpp"
#include "MetroidPrime/CCreatureRulesActions.hpp"
#include "MetroidPrime/CCreatureRulesConditions.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/ICreatureComponentGOC.hpp"
#include "MetroidPrime/NContactUtils.hpp"
#include "MetroidPrime/NDamageUtil.hpp"
#include "MetroidPrime/NResetObject.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class ITouchableGOC;
class CDamageResult;
class CActorInteractionGOC;
class CAnimUserNotify;
class CCreatureMovementGOC;
class CCreatureRuleSetData;
class CFSMProperties;
class CFiniteStateMachineInstance;
class CPhysicsObject;
class CTakeDamageGOC;
struct SLdrScriptDataRuleConditionPayload;

// How two came to touch. The names of the values are guesses.
enum EContactContext : int { kCC_Entity, kCC_Unknown1, kCC_ScriptedDamage, kCC_Damage, kCC_Liquid };

namespace NCreaturePasDefs {
enum EActionType : int;
}

class CCreatureRulesGOC : public ICreatureComponentGOC {
public:
  COMPONENT_CASTS(CCreatureRulesGOC);

  enum EConditionType : int { kCT_Self, kCT_Other }; // whose conditions; the names are guesses
  enum EUseContactZoneResult : int { kUCZR_No, kUCZR_Yes };

  // What the rules are asked about: who touched whom, where and with what. The names of the fields are guesses.
  struct SRuleParameters {
    enum EScriptAction : int { kSA_None = -1, kSA_Unknown0 }; // guess

    // Both sides' zones: where each is hit, for the reaction and for the rules (which is which is a guess).
    SRuleParameters(CStateManager& mgr, CEntityGOC& other, CEntityGOC& self, NContactUtils::EContactZone zone0,
                    NContactUtils::EContactZone zone1, NContactUtils::EContactZone zone2,
                    NContactUtils::EContactZone zone3, EContactContext context, bool x318,
                    const rstl::optional_object< CDamageInfo >& otherDamage,
                    const rstl::optional_object< CDamageInfo >& selfDamage, TUniqueId x30c, TUniqueId x310, float x314);
    // Without damage; the game inlines this one.
    inline SRuleParameters(CStateManager& mgr, CEntityGOC* other, CEntityGOC* self, EScriptAction action,
                           NContactUtils::EContactZone zone0, NContactUtils::EContactZone zone1,
                           NContactUtils::EContactZone zone2, NContactUtils::EContactZone zone3,
                           EContactContext context)
    : mOther(other)
    , mSelf(self)
    , mOtherTakeDamage(nullptr)
    , mSelfTakeDamage(nullptr)
    , mOtherInteraction(nullptr)
    , mSelfInteraction(nullptr)
    , mScriptAction(action)
    , mZones{zone0, zone1, zone2, zone3}
    , x2fc_(-1)
    , mContext(context)
    , mOtherOriginatorId(kInvalidUniqueId)
    , mSelfOriginatorId(kInvalidUniqueId)
    , x30c_(kInvalidUniqueId)
    , x310_(kInvalidUniqueId)
    , x314_(0.f)
    , x318_(false) {
      ResolveTypeGOCs(mgr);
    }

    // For damage; the game inlines it too, and looks for the components afterwards.
    inline SRuleParameters(CEntityGOC* other, CEntityGOC* self, NContactUtils::EContactZone zone0,
                           NContactUtils::EContactZone zone1, NContactUtils::EContactZone zone2,
                           NContactUtils::EContactZone zone3, const CDamageInfo& damage,
                           const NDamageUtil::SDamageParameters& parms)
    : mOtherDamage(damage)
    , x2a8_(parms)
    , mOther(other)
    , mSelf(self)
    , mOtherTakeDamage(nullptr)
    , mSelfTakeDamage(nullptr)
    , mOtherInteraction(nullptr)
    , mSelfInteraction(nullptr)
    , mScriptAction(kSA_None)
    , mZones{zone0, zone1, zone2, zone3}
    , x2fc_(-1)
    , mContext(kCC_Damage)
    , mOtherOriginatorId(kInvalidUniqueId)
    , mSelfOriginatorId(kInvalidUniqueId)
    , x30c_(kInvalidUniqueId)
    , x310_(kInvalidUniqueId)
    , x314_(0.f)
    , x318_(false) {}

    TUniqueId GetOtherEntityId() const;
    TUniqueId GetSelfEntityId() const;
    void ResolveTypeGOCs(CStateManager& mgr);

    rstl::optional_object< CDamageInfo > mOtherDamage;
    rstl::optional_object< CDamageInfo > mSelfDamage;
    rstl::optional_object< NDamageUtil::SDamageParameters > x2a8_;
    CEntityGOC* mOther;
    CEntityGOC* mSelf;
    CTakeDamageGOC* mOtherTakeDamage;
    CTakeDamageGOC* mSelfTakeDamage;
    CActorInteractionGOC* mOtherInteraction;
    CActorInteractionGOC* mSelfInteraction;
    EScriptAction mScriptAction;
    NContactUtils::EContactZone mZones[4];
    int x2fc_;
    EContactContext mContext;
    TUniqueId mOtherOriginatorId;
    TUniqueId mSelfOriginatorId;
    TUniqueId x30c_;
    TUniqueId x310_;
    float x314_;
    bool x318_;
  };
  CHECK_SIZEOF(SRuleParameters, 0x320);

  typedef TFunctorR< const NContactUtils::EContactZone, const CStateManager&, const CEntityGOC&, const CEntityGOC& >
      TSelfContactZoneCallback;
  typedef TFunctorR< void, CStateManager&, const TUniqueId, const CDamageInfo& > TAppliedDamageCallback;
  typedef TFunctorR< void, const CStateManager&, const CVector3f&, const TUniqueId, const NContactUtils::EContactZone,
                     const CDamageInfo& >
      TKnockbackCallback;
  typedef TFunctorR< const bool, const CStateManager& > TQuestionCallback;
  typedef TFunctorR< void, const TUniqueId > TShouldEvadeCallback;
  typedef TFunctorR< void, CStateManager&, const TUniqueId& > TGrappleCallback;
  typedef TFunctorR< void, CStateManager&, const CContactResult&, const CContactResult& > TControlBeamCallback;
  typedef TFunctorR< void, CStateManager&, const CContactResult& > TAnyContactCallback;
  typedef TFunctorR< void, const CStateManager&, CCreatureRulesConditions&, const EConditionType > TSetConditionsCallback;
  typedef TFunctorR< const NContactUtils::EContactZone, const CStateManager&, const TUniqueId,
                     const NContactUtils::EContactZone, const CDamageDescriptor& >
      TContactZoneCallback;

  CCreatureRulesGOC(SGOComponentInfo& info);
  ~CCreatureRulesGOC() override;
  EGOComponentType GetComponentType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_SetScriptDataRuleCondition(CStateManager& mgr, const CScriptMsg& msg, const SLdrScriptDataRuleConditionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterTouch(CStateManager& mgr);
  void Think(CStateManager& mgr, float dt);

  SRuleParameters BuildRuleParametersForLiquidInteraction(CStateManager& mgr, CEntityGOC& self) const;
  SRuleParameters BuildRuleParametersForEntityInteraction(CStateManager& mgr, CEntityGOC& other, CEntityGOC& self,
                                                          const ITouchableGOC* otherTouchable,
                                                          const ITouchableGOC* selfTouchable, EContactContext context,
                                                          EUseContactZoneResult useContactZoneResult) const;
  SRuleParameters BuildRuleParametersForWorldInteraction(CStateManager& mgr, const CVector3f& position,
                                                         CEntityGOC* other, CEntityGOC& self,
                                                         const CPhysicsObject& object,
                                                         const CCreatureMovementGOC* movement) const;
  CContactResultsManager::SRuleResults ResolveRulesForScripting(CStateManager& mgr, const CRuleSet& rules,
                                                                SRuleParameters::EScriptAction action);
  CContactResultsManager::SRuleResults ResolveRulesForContact(CStateManager& mgr, const CRuleSet& rules,
                                                              const SRuleParameters& parameters);
  CContactResultsManager::SRuleResults ApplyDamage(CStateManager& mgr, const CRuleSet& rules,
                                                   const NDamageUtil::SDamageParameters& parms,
                                                   const CDamageInfo& info, CDamageResult& result);
  void PreviewContactResult(const CStateManager& mgr, const CRuleSet& rules, const SRuleParameters& parameters,
                            CContactResult& other, CContactResult& self);

  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void ResetParameters();
  void ResetResults();
  void ResetCachedResults(CStateManager& mgr);
  void SetScriptDataCondition(const CStateManager& mgr, const CStringCRC32& name, bool value);
  bool GetScriptDataConditionValue(const CStringCRC32& name, CRuleValue& out) const;

  // For a while, nothing that touches it with one of these ids counts.
  bool AddToContactRuleIgnoreList(TUniqueId id, float time); // whether it is in there now
  void RemoveFromContactRuleIgnoreList(TUniqueId id);
  bool IsIgnoringContactRules(TUniqueId id) const;
  bool IsContactRuleExecutionAllowed(TUniqueId id) const;

  void OverrideDamageInfo(const CDamageInfo& info);
  void AddContactResult(const CContactResult& result);
  bool HasActionRequest(NCreaturePasDefs::EActionType type) const;
  bool HasAnyHitReactionRequest() const;
  void ConsumeActionType(NCreaturePasDefs::EActionType type);
  uint GetPassedRuleIndex() const;
  bool IsAttacking(const CStateManager& mgr) const;
  bool CausesBump(const CStateManager& mgr) const;
  bool AllowingPerfectTimingAttacks() const;
  // Those of the entity itself, or those that another one's rules ask for.
  void UpdateConditions(const CStateManager& mgr, const CEntityGOC& entity, CCreatureRulesConditions& conditions,
                        EConditionType type) const;

  void ConnectCalculateSelfContactZoneFunctor(const TSelfContactZoneCallback& callback);
  void DisconnectCalculateSelfContactZoneFunctor();
  void ConnectAppliedDamage(const TAppliedDamageCallback& callback);
  void ConnectKnockbackReaction(const TKnockbackCallback& callback);
  void ConnectShouldCauseBump(const TQuestionCallback& callback);
  void ConnectIsAttackingFunctor(const TQuestionCallback& callback);
  void ConnectNotifyShouldEvadeId(const TShouldEvadeCallback& callback);
  void ConnectGrappleReaction(const TGrappleCallback& callback);
  void ConnectControlBeamReaction(const TControlBeamCallback& callback);
  void ConnectProcessAnyContact(const TAnyContactCallback& callback);
  void ConnectSetRuleConditions(const TSetConditionsCallback& callback);
  void ConnectCalculateKnockBackContactZone(const TContactZoneCallback& callback);
  void ConnectCalculateHitReactContactZone(const TContactZoneCallback& callback);
  void ConnectCalculateIceDamageContactZone(const TContactZoneCallback& callback);
  void ConnectCalculateBumpReactContactZone(const TContactZoneCallback& callback);
  void ConnectCalculateHurlContactZone(const TContactZoneCallback& callback);

  // The game inlines these; the names are guesses.
  inline const CContactResult& GetContactResult() const { return mResult; }
  inline NContactUtils::EContactZone GetContactZone() const { return mContactZone; }

  void NotifyAppliedDamage(CStateManager& mgr, TUniqueId id, const CDamageInfo& damage);

private:
  struct SIgnored {
    TUniqueId mId;
    float mTime;

    inline SIgnored(TUniqueId id, float time) : mId(id), mTime(time) {}
    inline bool operator==(TUniqueId id) const { return mId == id; }
  };

  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void HandleSetCondition(CStateManager& mgr, const CAnimUserNotify& notify);
  void ConnectFunctors(CStateManager& mgr);
  // The game inlines these three; the names are guesses.
  inline void FindSelfContact(const SRuleParameters& parameters, CContactResult& self);
  inline void FindSelfAndOtherContact(const CRuleSet& rules, const SRuleParameters& parameters, CContactResult& other,
                                      CContactResult& self);
  inline void SetSelfZoneConditions();
  CContactResultsManager::SRuleResults ExecuteRuleSet(CStateManager& mgr, const CRuleSet& rules, const SRuleParameters& parameters);
  void ApplyRules(const CRuleSet& rules, const NDamageUtil::SDamageParameters& parms);
  const CContactResult ProcessContact(CStateManager& mgr, const CContactResult& a, const CContactResult& b);
  void NotifyContactedByAttackType(CStateManager& mgr, const CContactResult& result);
  void UpdateConditions(const CStateManager& mgr, const SRuleParameters& parameters);
  void PreviewContactResultFromContact(const CStateManager& mgr, const CRuleSet& rules,
                                       const SRuleParameters& parameters, CContactResult& other, CContactResult& self);
  void CalculateContactResultFromEntityContact(const CStateManager& mgr, const CRuleSet& rules,
                                               const SRuleParameters& parameters, CContactResult& other,
                                               CContactResult& self);
  void PreviewContactResultFromScriptedDamage(const CStateManager& mgr, const CRuleSet& rules,
                                              const SRuleParameters& parameters, CContactResult& other,
                                              CContactResult& self);
  void CalculateKnockbackDirection(const CStateManager& mgr, TUniqueId id, const CDamageInfo& damage);
  const CRuleSetEvaluator::EActionResult RunAction(const CRuleAction& action);
  void UpdateContactRuleIgnoreList(float dt);
  void OnProcessedContact(CStateManager& mgr, const CContactResultsManager::SRuleResults& results);
  void NotifyControlBeamReaction(CStateManager& mgr, const CContactResult& a, const CContactResult& b);
  void CalculateKnockBackContactZone(const CStateManager& mgr, TUniqueId id, const CDamageInfo& damage);
  void CalculateHitReactContactZone(const CStateManager& mgr, TUniqueId id, const CDamageInfo& damage);
  void CalculateBumpReactContactZone(const CStateManager& mgr, TUniqueId id, const CDamageInfo& damage);
  void CalculateHurlReactContactZone(const CStateManager& mgr, TUniqueId id, const CDamageInfo& damage);
  void CalculateIceDamageContactZone(const CStateManager& mgr, TUniqueId id, const CDamageInfo& damage);
  void NotifyShouldEvadeId(TUniqueId id);
  void NotifyGrappleReaction(CStateManager& mgr, TUniqueId id);
  void NotifyProcessAnyContact(CStateManager& mgr, const CContactResult& result);
  void HandleFSMUpdateCompleted(CStateManager& mgr, float dt);

  void ConnectFSM(CFiniteStateMachineInstance& machine);
  bool HasActionRequest(CStateManager& mgr, const CFSMProperties& properties) const;
  bool HasAnyHitReactionRequest(CStateManager& mgr, const CFSMProperties& properties) const;
  bool OtherAttackTypeIs(CStateManager& mgr, const CFSMProperties& properties) const;
  bool IsAttacking(CStateManager& mgr, const CFSMProperties& properties) const;
  void ConsumeActionRequest(CStateManager& mgr, const CFSMProperties& properties, float dt);

  inline void CallZoneFunctor(const TContactZoneCallback& callback, const CStateManager& mgr, TUniqueId id,
                              const CDamageInfo& damage);

  TFrameSignal::slot mThinkSlot;
  TStateSignal::slot mAfterTouchSlot;
  rstl::single_ptr< ISlot > mProcessContactSlot;
  const CCreatureRuleSetData* mRuleSetData; // the rule set manager's
  CRuleSetEvaluator mEvaluator;
  CCreatureRulesConditions mConditions;
  CCreatureRulesActions mActions;
  rstl::vector< CRuleValue > mScriptDataConditions; // one for each of the rule set data's
  CContactResultsManager mContactResults;
  rstl::vector< SIgnored > mIgnored;
  CContactResult mResult; // everything since the state machine was last updated
  int x2e0_;
  NContactUtils::EContactZone mContactZone;
  uint x2e8_;
  TSelfContactZoneCallback mCalculateSelfContactZone;
  rstl::vector< TAppliedDamageCallback > mAppliedDamage;
  rstl::vector< TKnockbackCallback > mKnockbackReaction;
  rstl::vector< TQuestionCallback > mShouldCauseBump;
  rstl::vector< TQuestionCallback > mIsAttacking;
  rstl::vector< TShouldEvadeCallback > mShouldEvade;
  rstl::vector< TGrappleCallback > mGrappleReaction;
  rstl::vector< TControlBeamCallback > mControlBeamReaction;
  rstl::vector< TAnyContactCallback > mProcessAnyContact;
  rstl::vector< TSetConditionsCallback > mSetRuleConditions;
  TContactZoneCallback mCalculateHitReactContactZone;
  TContactZoneCallback mCalculateKnockBackContactZone;
  TContactZoneCallback mCalculateBumpReactContactZone;
  TContactZoneCallback mCalculateHurlContactZone;
  TContactZoneCallback mCalculateIceDamageContactZone;
};
CHECK_SIZEOF(CCreatureRulesGOC, 0x440);
