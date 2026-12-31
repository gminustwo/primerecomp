#pragma once

#include "Kyoto/CRandom16.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "MetroidPrime/NGameArea.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAttackManager.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMinMaxDouble.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "MetroidPrime/Typedefs/AttackManagerScoringCriterion/IAttackManagerScoringCriterion.hpp"
#include "rstl/TSignal.hpp"
#include "rstl/intrusive_list_hook.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAttackEncounter;
struct SLdrCreatureActionToken;
struct SLdrCreatureActionTokenSetArray;
struct SLdrDataEnumValueActionPayload;
struct SLdrMinMaxRealActionPayload;

class CAttackManagerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CAttackManagerGOC);

  CAttackManagerGOC(SGOComponentInfo& info);
  ~CAttackManagerGOC() override; // inline in the game
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  void ConnectAreaFunctorsInternal(CStateManager& mgr) override;

  void OnAction_Reset(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SelectTokenSet(CStateManager& mgr, const CScriptMsg& msg, const SLdrDataEnumValueActionPayload& payload);
  void OnAction_SetTokenDistributionTimeDelay(CStateManager& mgr, const CScriptMsg& msg, const SLdrMinMaxRealActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void BeforeThink(CStateManager& mgr, float dt);
  void AfterThink(CStateManager& mgr, float dt);

  void AreaStateChangedCallback(CStateManager& mgr, CGameArea& area, NGameArea::EAreaStateChange change);
  void NotifyUsersOfDeactivation(CStateManager& mgr);
  void Reset(CStateManager& mgr);
  void ResetForArea(CStateManager& mgr, TAreaId area);
  void ForceDeactivateEncounter(TAreaId area);
  void OnEncounterBegin(CStateManager& mgr, TAreaId area);
  void OnEncounterEnd(CStateManager& mgr, TAreaId area);
  rstl::ncrc_ptr< CAttackEncounter > GetEncounterForArea(TAreaId area) const;
  rstl::ncrc_ptr< CAttackEncounter > GetOrCreateEncounterForArea(CStateManager& mgr, TAreaId area);

  static TUniqueId FindBestAttackManager(CStateManager& mgr, const CEntityGOC& attacker, const CEntityGOC& target,
                                         TAreaId area);
  static TUniqueId FindBestAttackManagerInArea(CStateManager& mgr, const CEntityGOC& attacker, const CEntityGOC& target,
                                               TAreaId area);
  bool IsTargetEligible(CStateManager& mgr, const CEntityGOC& target) const;
  bool IsAttackerEligible(CStateManager& mgr, const CEntityGOC& attacker) const;
  void RequestToken(CStateManager& mgr, const NCreatureAction::SActionTokenRequest& request);
  void CancelRequest(const NCreatureAction::SActionTokenRequester& requester);
  bool RequestExists(const NCreatureAction::SActionTokenRequester& requester) const;
  void ReleaseToken(TAreaId area, int token);
  const CDataEnumValue& GetTokenType(TAreaId area, int token) const;
  bool IsTokenAvailable(NCreatureAction::SActionTokenQuery query) const;
  int GetNumAvailableTokens(const NCreatureAction::SActionTokenQuery& query) const;
  int GetNumAvailableTokens(const CDataEnumValue& token) const;
  const SLdrCreatureActionTokenSetArray& GetTokenScriptDataArray() const;
  const SLdrCreatureActionToken& GetTokenScriptData(const NCreatureAction::SActionToken& token);

  // The names from here to the next part are guesses.
  inline const SLdrAttackManager& GetProperties() const { return Properties< SLdrAttackManager >(); }
  inline const rstl::vector< rstl::rc_ptr< IAttackManagerScoringCriterion > >& GetScoringCriteria() const {
    return mScoringCriteria;
  }
  inline uint GetTokenSet() const { return mTokenSet; }
  inline float PickTokenDistributionTime() const {
    return EntityGOC()->GetArea()->Random().RangeF(mTokenDistributionTime.mMin, mTokenDistributionTime.mMax);
  }
  inline void SetTokenDistributionTime(const SLdrMinMaxDouble& time) {
    mTokenDistributionTime.mMin = time.mMin;
    mTokenDistributionTime.mMax = time.mMax;
  }

  // The game inlines this; the name is a guess.
  inline rstl::single_ptr< ISlot > ConnectDeactivated(
      const TFunctorR< void, CStateManager&, const TUniqueId >& callback) {
    return mDeactivated.Connect(callback);
  }

private:
  inline CAttackEncounter* FindEncounter(TAreaId area) const;

  TFrameSignal::slot mBeforeThinkSlot;
  TFrameSignal::slot mAfterThinkSlot;
  TSignalR< void, CStateManager&, const TUniqueId > mDeactivated;
  rstl::vector< rstl::rc_ptr< IAttackManagerScoringCriterion > > mScoringCriteria;
  rstl::vector< rstl::ncrc_ptr< CAttackEncounter > > mEncounters;
  uint mTokenSet; // which of the script's sets of tokens
  TUniqueId mTarget;
  SLdrMinMaxDouble mTokenDistributionTime;

public: // the lists of the objects name it
  rstl::intrusive_list_hook< CAttackManagerGOC, 0, true > mLinkAttackManager;

private:
  char x128_[0x18];
};
CHECK_SIZEOF(CAttackManagerGOC, 0x140);
CHECK_OFFSETOF(CAttackManagerGOC, mLinkAttackManager, 0x118);
