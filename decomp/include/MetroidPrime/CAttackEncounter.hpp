#pragma once

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/NCreatureAction.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

struct SLdrCreatureActionToken;
class CAttackManagerGOC;
class CEntityGOC;
class CStateManager;
class TAiTargetList;

// The creatures of one area that ask an attack manager for a turn to attack, and the tokens they get for it.
class CAttackEncounter {
public:
  CAttackEncounter(CAttackManagerGOC& manager, TAreaId area);

  void Reset(CStateManager& mgr);
  void ResetTokens();
  void ResetTokenDistributionTimer(CStateManager& mgr);
  void Update(CStateManager& mgr, float dt);
  void UpdateTokenTimers(float dt);
  void UpdateActiveStatus(CStateManager& mgr, float dt);
  void ForceInactive(TAreaId area);

  void RequestToken(const NCreatureAction::SActionTokenRequest& request);
  void RemoveRequest(TUniqueId creature, const CDataEnumValue& token);
  bool RequestExists(TUniqueId creature, const CDataEnumValue& token) const;
  void ScoreAndSortRequests(CStateManager& mgr);
  bool RequesterIsValid(CStateManager& mgr, TUniqueId creature) const;

  void ReleaseToken(int token);
  const CDataEnumValue& GetTokenType(int token) const;
  int GetNumAvailableTokens(CDataEnumValue token);
  NCreatureAction::SRequestTokenResult FindFirstUsableToken(const CDataEnumValue& token);

  bool AnyActiveTargetsRemain(CStateManager& mgr) const;
  bool AnyActiveTargetsRemain(CStateManager& mgr, const TAiTargetList* targets) const;

  // The game inlines these; the names are guesses.
  inline const TAreaId& GetAreaId() const { return mArea; }
  inline bool IsActive() const { return mActive; }

private:
  inline const SLdrCreatureActionToken& DataOf(const NCreatureAction::SActionToken& token) const;
  inline bool CanBeUsed(const NCreatureAction::SActionToken& token) const;
  inline bool IsTargetLeft(CStateManager& mgr, const CEntityGOC& entity) const;
  inline NCreatureAction::SRequestTokenResult UseToken(const NCreatureAction::SActionTokenRequest& request);

  CAttackManagerGOC& mManager;
  TAreaId mArea;
  rstl::growable_reserved_vector< NCreatureAction::SActionTokenRequest, 8 > mRequests;
  rstl::vector< NCreatureAction::SActionToken > mTokens;
  float mTimeToCheck;
  float mTimeToDistribute;
  float mTimeWithoutRequests;
  bool mActive;
  bool mBlocked; // a token in use keeps the others back
};
CHECK_SIZEOF(CAttackEncounter, 0x218);
