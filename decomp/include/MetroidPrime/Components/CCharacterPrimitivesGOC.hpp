#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CCharacterPrimitiveSetsManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CRuleSet.hpp"
#include "MetroidPrime/CRuleStack.hpp"
#include "MetroidPrime/Components/CCollisionLogicGOC.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/map.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAnimationControllerGOC;
class CAnimUserNotify;
class CCreatureRulesGOC;
class CDamageInfo;
class CDamageResult;
class CDamageVulnerability;
class CDynamicActorCollisionGOC;
class CFiniteStateMachineInstance;
class CFSMProperties;
class CRenderGOC;
struct SLdrCharacterPrimitive;
namespace NDamageUtil {
struct SDamageParameters;
}
namespace NResetObject {
class SResetContext;
}

// A character's own shapes, for touches, collisions and damage. Names of fields are guesses.
class CCharacterPrimitivesGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CCharacterPrimitivesGOC);

  // What belongs to one set of shapes.
  class CCharacterPrimitiveInfo {
  public:
    CCharacterPrimitiveInfo(const CGameObjectComponent& owner, const CObjectId& area, uchar set, TUniqueId touchSetId,
                            const SLdrCharacterPrimitive& properties);
    inline ~CCharacterPrimitiveInfo() {} // so it is only copied

    void SelectContactRuleSet(uint index);
    void SelectDamageInfo(uint index);
    void Reset();
    int GetNumberOfContactRuleSets() const;
    rstl::optional_object< CDamageInfo > GetOptionalDamageInfo() const;

    inline uchar GetSet() const { return mSet; }
    inline const CStringCRC32& GetName() const { return mName; }
    inline TUniqueId GetTouchSetId() const { return mTouchSetId; }
    inline const SLdrCharacterPrimitive& GetProperties() const { return *mProperties; }
    inline const rstl::optional_object< TLockedToken< CRuleSet > >& GetRuleSet() const { return mRuleSet; }
    inline CRuleStack& RuleStack() { return mRuleStack; }
    inline const rstl::optional_object< CDamageInfo >& GetDamageInfo() const { return mDamageInfo; }

  private:
    CObjectId mAreaAssetId;
    uchar mSet;
    CStringCRC32 mName;
    TUniqueId mTouchSetId;
    const SLdrCharacterPrimitive* mProperties;
    rstl::optional_object< TLockedToken< CRuleSet > > mRuleSet;
    CRuleStack mRuleStack;
    rstl::optional_object< CDamageInfo > mDamageInfo;
  };
  CHECK_SIZEOF(CCharacterPrimitiveInfo, 0x1d0);

  CCharacterPrimitivesGOC(SGOComponentInfo& info);
  ~CCharacterPrimitivesGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  NGeneration::EResetResult ResetForGeneration(CStateManager& mgr,
                                               const NGeneration::SGenerateOptions& options) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void AfterThink(CStateManager& mgr, float dt);
  // Whether one of its sets of shapes took the damage; those that did go into sets.
  const bool ApplyDamageToPrimitiveSets(
      CStateManager& mgr, const NDamageUtil::SDamageParameters& parms, const CDamageInfo& info, CDamageResult& result,
      rstl::growable_reserved_vector< CCharacterPrimitiveSet::SCharacterPrimitiveSetIds, 32 >& sets);

  void SetAllPrimitiveSetsActive(CStateManager& mgr, bool active);
  void SetPrimitiveSetActive(CStateManager& mgr, uint index, bool active);
  void SetPrimitiveSetActive(CStateManager& mgr, const CStringCRC32& name, bool active);
  bool IsPrimitiveSetActive(uchar set) const;
  bool IsPrimitiveSetActive(const CStringCRC32& name);
  uchar GetPrimitiveSetIdByName(const CStringCRC32& name) const;
  bool HasPrimitiveSetWithName(const CStringCRC32& name) const;
  void SetPrimitiveSetIgnoreListEnabled(uint index, bool enabled);
  void SetPrimitiveSetIgnoreListEnabled(const CStringCRC32& name, bool enabled);
  bool IsInIgnoreList(uchar set, TUniqueId id) const;
  void SetPrimitiveSetTargetEntityId(const CStringCRC32& name, TUniqueId id);
  void SetPrimitiveSetTargetEntityId(uchar set, TUniqueId id);
  const rstl::optional_object< CDamageInfo > GetOptionalDamageInfo(uint index) const;
  rstl::optional_object< CDamageVulnerability > GetOptionalVulnerability(uchar set) const;
  rstl::optional_object< CDamageVulnerability > GetOptionalVulnerability(TUniqueId id) const;
  CDamageResult GetDamageResult(const CStateManager& mgr, const CDamageInfo& info, TUniqueId id) const;
  void ConnectGetOptionalDamageInfoFunctorOverride(
      uchar set, const TFunctorR< const rstl::optional_object< CDamageInfo >, const uint >& functor);
  CRuleStack* RuleStack(uint index);
  CRuleStack* RuleStack(const CStringCRC32& name);
  int GetCharacterPrimitiveSetIndexByName(const CStringCRC32& name) const; // -1: none
  void SelectRuleSet(uint index, uint ruleSet);
  void SelectRuleSet(const CStringCRC32& name, uint ruleSet);
  void SelectDamageInfo(uint index, uint damageInfo);
  void SelectDamageInfo(const CStringCRC32& name, uint damageInfo);
  int GetNumberOfRuleSets(uint index) const;
  int GetNumberOfRuleSets(const CStringCRC32& name) const;
  int GetNumberOfDamageInfos(const CStringCRC32& name) const;
  const CTouchSetGOC* GetPrimitiveSetTouchGOC(uint index) const;
  CTouchSetGOC* PrimitiveSetTouchGOC(uint index);
  const CPhysicsObject* GetPrimitiveSetPhysicsObject(const CStateManager& mgr, uint index) const;
  const bool IsAllCollisionEnabled() const; // as its functor has it
  bool HasPrimitivesWithCollisionMaterialAndFilterInheritance();
  void ResetPrimitivesToDefaultSettings(CStateManager& mgr);
  const rstl::optional_object< TLockedToken< CRuleSet > >& GetOptionalContactRuleSet(const CStateManager& mgr,
                                                                                    uchar set) const;
  bool ValidatePrimitiveSetName(const CStringCRC32& name) const;
  bool ValidateRulesetScriptDataIndexForPrimitiveSet(const CStringCRC32& name, uint index) const;
  bool ValidateDamageInfoScriptDataIndexForPrimitiveSet(const CStringCRC32& name, uint index) const;
  const CCharacterPrimitiveInfo* GetCharacterPrimitiveInfo(const ITouchableGOC& touchable) const;
  const CCharacterPrimitiveInfo* GetCharacterPrimitiveInfo(TUniqueId id) const;
  const CCharacterPrimitiveInfo* GetCharacterPrimitiveInfo(TPhysicsObjectId id) const;

private:
  bool CacheRequiredComponents();
  void CacheOptionalComponents();
  void CreatePrimitiveSets(CStateManager& mgr);
  void ConnectFunctors(CStateManager& mgr);
  void AddAnimationUserEventHandlers(CStateManager& mgr);
  void PostPhysicsUpdate(CStateManager& mgr, CDynamicActorCollisionGOC& collision, float dt);
  void Reset(CStateManager& mgr, const NResetObject::SResetContext& context);
  void Touch(CStateManager& mgr, uchar set, ITouchableGOC& self, ITouchableGOC& other);
  void ProcessClippingAvoidance(CStateManager& mgr, const CCharacterPrimitiveInfo* info, ITouchableGOC& self,
                                ITouchableGOC& other);
  void CollidedWith(CStateManager& mgr, uchar set, const TPhysicsObjectId& id, ITouchableGOC& self,
                    const CCollisionInfoList& list);
  void ApplyDamageCallbackFromPrimitiveSet(CStateManager& mgr, uchar set, const NDamageUtil::SDamageParameters& parms,
                                           const CDamageInfo& info, CDamageResult& result);
  void SetCollisionState(CStateManager& mgr, NActorCollision::ECollisionState state);
  void AddToCompositeBounds(CStateManager& mgr, const CAABox& bounds);
  void ConnectFSM(CFiniteStateMachineInstance& machine);
  void EnableCharacterPrimitiveSet(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void DisableCharacterPrimitiveSet(CStateManager& mgr, const CFSMProperties& properties, float dt);
  void OnCollisionMaterialChanged(CStateManager& mgr, const CCollisionMaterial& material);
  void OnCollisionFilterChanged(CStateManager& mgr, const rstl::rc_ptr< ICollisionFilter >& filter);
  void HandleUseRuleSet(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleUseDamageInfo(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleUseIgnoreList(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleEnablePrimitiveSet(CStateManager& mgr, const CAnimUserNotify& notify);
  void HandleDisablePrimitiveSet(CStateManager& mgr, const CAnimUserNotify& notify);
  uint GetDamageInfoIndexFromUserEvent(CStateManager& mgr, const CStringCRC32& name, const CAnimUserNotify& notify);

  const CCharacterPrimitiveInfo* GetCharacterPrimitiveInfo(uchar set) const;
  const rstl::optional_object< TLockedToken< CRuleSet > >&
  GetOptionalRuleSetForInteraction(const CStateManager& mgr, const CCharacterPrimitiveInfo& info,
                                   const ITouchableGOC& other) const;
  const rstl::optional_object< TLockedToken< CRuleSet > >&
  GetOptionalContactRuleSet(const CStateManager& mgr, const CCharacterPrimitiveInfo* info) const;
  CDynamicActorCollisionGOC* GetPhysicsComponent(const CStateManager& mgr) const;
  CCollisionLogicGOC* GetCollisionLogicGOC(const CStateManager& mgr) const;
  CRenderGOC* GetRenderGOC(const CStateManager& mgr) const;
  CAnimationControllerGOC* GetAnimationControllerGOC(const CStateManager& mgr) const;
  CCreatureRulesGOC* GetCreatureRulesComponent(const CStateManager& mgr) const;
  const CChar* GetCharacter(const CStateManager& mgr) const;
  inline CCharacterPrimitiveInfo* InfoByName(const CStringCRC32& name) {
    const int index = GetCharacterPrimitiveSetIndexByName(name);
    return index == -1 ? nullptr : &mInfos[index];
  }
  inline const CCharacterPrimitiveInfo* InfoByName(const CStringCRC32& name) const {
    const int index = GetCharacterPrimitiveSetIndexByName(name);
    return index == -1 ? nullptr : &mInfos[index];
  }

  TFrameSignal::slot mAfterThinkSlot;
  rstl::single_ptr< ISlot > mPostPhysicsSlot;
  rstl::vector< rstl::single_ptr< ISlot > > mCollidedWithSlots;
  TUniqueId mPhysicsComponentId;
  TUniqueId mCollisionLogicId;
  TUniqueId mRenderId;
  TUniqueId mAnimationControllerId;
  TUniqueId mCreatureRulesId;
  rstl::single_ptr< CCharacterPrimitiveSetsManager > mManager;
  rstl::vector< CCharacterPrimitiveInfo > mInfos;
  rstl::map< uchar, uint > mInfoOfSet; // which of mInfos a set has
};
CHECK_SIZEOF(CCharacterPrimitivesGOC, 0x100);
