#include "MetroidPrime/CAttackEncounter.hpp"

#include "Kyoto/CRandom16.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameData.hpp"
#include "MetroidPrime/Components/CAiTargetGOC.hpp"
#include "MetroidPrime/Components/CAttackManagerGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/GameObjectSmallLists.hpp"
#include "MetroidPrime/NActorTargeting.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAttackManager.hpp"
#include "rstl/algorithm.hpp"

using NCreatureAction::SActionToken;
using NCreatureAction::SActionTokenRequest;
using NCreatureAction::SRequestTokenResult;

struct SHigherScore {
  inline bool operator()(const SActionTokenRequest& a, const SActionTokenRequest& b) const { return a.mScore > b.mScore; }
};

struct SIsRequest {
  TUniqueId mCreature;
  const CDataEnumValue& mToken;
  inline bool operator()(const SActionTokenRequest& request) const {
    return request.mCreature == mCreature && request.mToken == mToken;
  }
};

CAttackEncounter::CAttackEncounter(CAttackManagerGOC& manager, TAreaId area)
: mManager(manager)
, mArea(area)
, mTimeToCheck(0.f)
, mTimeToDistribute(0.f)
, mTimeWithoutRequests(0.f)
, mActive(true)
, mBlocked(false) {
  ResetTokens();
}

void CAttackEncounter::Reset(CStateManager& mgr) {
  mRequests.clear();
  ResetTokenDistributionTimer(mgr);
  ResetTokens();
}

void CAttackEncounter::ResetTokenDistributionTimer(CStateManager& mgr) {
  mTimeToDistribute = mManager.PickTokenDistributionTime();
}

void CAttackEncounter::ResetTokens() {
  uint count = 0;
  for (const SLdrCreatureActionTokenSetArray& set : mManager.GetProperties().x110_) {
    for (const SLdrCreatureActionTokenSet& tokens : set.x8_) {
      count += tokens.x10_;
    }
  }
  mTokens.reserve(count);
  mTokens.clear();
  uint set = 0;
  for (const SLdrCreatureActionTokenSetArray& data : mManager.GetProperties().x110_) {
    uint index = 0;
    for (const SLdrCreatureActionTokenSet& tokens : data.x8_) {
      for (int i = 0; i < tokens.x10_; ++i) {
        const SActionToken token = {kInvalidUniqueId, set, index, AsReal(tokens.mCreatureActionToken.x8_), true};
        mTokens.push_back(token);
      }
      ++index;
    }
    ++set;
  }
}

inline const SLdrCreatureActionToken& CAttackEncounter::DataOf(const SActionToken& token) const {
  return mManager.GetProperties().x110_[token.mSet].x8_[token.mIndex].mCreatureActionToken;
}

inline bool CAttackEncounter::CanBeUsed(const SActionToken& token) const {
  return token.mSet == mManager.GetTokenSet() && token.mFree && token.mTimer <= 0.f;
}

inline SRequestTokenResult CAttackEncounter::UseToken(const SActionTokenRequest& request) {
  const SRequestTokenResult result = FindFirstUsableToken(request.mToken);
  if (!result.mRefused) {
    SActionToken& token = mTokens[result.mTokenId];
    token.mUser = request.mCreature;
    token.mFree = false;
    if (DataOf(token).xe_) {
      token.mTimer = DataOf(token).x4_;
    }
    mBlocked = DataOf(token).xd_;
  }
  return result;
}

void CAttackEncounter::Update(CStateManager& mgr, float dt) {
  if (!mActive || mBlocked) {
    return;
  }
  if (mTimeToDistribute > 0.f) {
    mTimeToDistribute -= dt;
  }
  UpdateTokenTimers(dt);
  if (mRequests.empty() || !(mTimeToDistribute <= 0.f)) {
    return;
  }
  ScoreAndSortRequests(mgr);
  for (const SActionTokenRequest& request : mRequests) {
    if (RequesterIsValid(mgr, request.mCreature)) {
      const SRequestTokenResult result = UseToken(request);
      request.mCallback(mgr, request.mToken, result);
    }
  }
  ResetTokenDistributionTimer(mgr);
  mRequests.clear();
}

void CAttackEncounter::UpdateTokenTimers(float dt) {
  for (SActionToken& token : mTokens) {
    if (token.mSet == mManager.GetTokenSet() && token.mTimer > 0.f) {
      token.mTimer -= dt;
    }
  }
}

void CAttackEncounter::UpdateActiveStatus(CStateManager& mgr, float dt) {
  mTimeWithoutRequests += dt;
  mTimeToCheck -= dt;
  if (!(mTimeToCheck <= 0.f)) {
    return;
  }
  mTimeToCheck = 1.f;
  const SLdrAttackManager& properties = mManager.GetProperties();
  if (properties.x140_ && mTimeWithoutRequests >= AsReal(properties.x13c_)) {
    mActive = false;
  } else {
    mActive = AnyActiveTargetsRemain(mgr);
  }
  if (!mActive) {
    mManager.OnEncounterEnd(mgr, mArea);
  }
}

void CAttackEncounter::ForceInactive(TAreaId area) {
  if (mArea == area) {
    mActive = false;
  }
}

void CAttackEncounter::RequestToken(const SActionTokenRequest& request) {
  MakeRoomForOne(mRequests);
  mRequests.push_back(request);
  mTimeWithoutRequests = 0.f;
}

void CAttackEncounter::RemoveRequest(TUniqueId creature, const CDataEnumValue& token) {
  const SIsRequest isRequest = {creature, token};
  const auto end = rstl::remove_if(mRequests.begin(), mRequests.end(), isRequest);
  if (end != mRequests.end()) {
    mRequests.erase(end, mRequests.end());
  }
}

bool CAttackEncounter::RequestExists(TUniqueId creature, const CDataEnumValue& token) const {
  const SIsRequest isRequest = {creature, token};
  return rstl::find_if(mRequests.begin(), mRequests.end(), isRequest) != mRequests.end();
}

void CAttackEncounter::ScoreAndSortRequests(CStateManager& mgr) {
  for (const rstl::rc_ptr< IAttackManagerScoringCriterion >& criterion : mManager.GetScoringCriteria()) {
    if (criterion.get() != nullptr) {
      for (SActionTokenRequest& request : mRequests) {
        request.mScore += criterion->CalculateScore(mgr, request);
      }
    }
  }
  rstl::sort(mRequests.begin(), mRequests.end(), SHigherScore());
}

bool CAttackEncounter::RequesterIsValid(CStateManager& mgr, TUniqueId creature) const {
  const CGameObjectComponent* const component = mgr.ObjectManager().GetComponentById(creature);
  return component != nullptr && component->EntityGOC() != nullptr && component->EntityGOC()->IsReallyActive();
}

void CAttackEncounter::ReleaseToken(int id) {
  if (id < 0 || id >= mTokens.size()) {
    return;
  }
  SActionToken& token = mTokens[id];
  const SLdrCreatureActionToken& data = DataOf(token);
  token.mUser = kInvalidUniqueId;
  if (!data.xe_) {
    token.mTimer = data.x4_;
  }
  token.mFree = !data.xc_;
  if (data.xd_) {
    mBlocked = false;
  }
}

const CDataEnumValue& CAttackEncounter::GetTokenType(int token) const {
  if (token >= 0 && token < mTokens.size()) {
    return DataOf(mTokens[token]).x0_;
  }
  return CDataEnumValue::Invalid();
}

int CAttackEncounter::GetNumAvailableTokens(CDataEnumValue type) {
  int count = 0;
  for (const SActionToken& token : mTokens) {
    if (CanBeUsed(token) && DataOf(token).x0_ == type) {
      ++count;
    }
  }
  return count;
}

SRequestTokenResult CAttackEncounter::FindFirstUsableToken(const CDataEnumValue& type) {
  SRequestTokenResult result = {true, -1};
  for (int i = 0; i < mTokens.size(); ++i) {
    if (CanBeUsed(mTokens[i]) && DataOf(mTokens[i]).x0_ == type) {
      result.mRefused = false;
      result.mTokenId = i;
      break;
    }
  }
  return result;
}

inline bool CAttackEncounter::IsTargetLeft(CStateManager& mgr, const CEntityGOC& entity) const {
  return mManager.IsTargetEligible(mgr, entity) && NActorTargeting::IsAlive(mgr, entity);
}

bool CAttackEncounter::AnyActiveTargetsRemain(CStateManager& mgr) const {
  if (const CEntityGOC* const player = mgr.GameData()->GetPlayer()) {
    if (IsTargetLeft(mgr, *player)) {
      return true;
    }
  }
  const rstl::ncrc_ptr< const CGameArea > area = mgr.AreaManager()->GetArea(mArea);
  if (!area) {
    return false;
  }
  if (const TCreatureBaseList* const creatures =
          static_cast< const TCreatureBaseList* >(area->GetGameObjectSmallList(NGameObjectList::kSL_Creatures))) {
    for (const CCreatureBaseGOC* creature = creatures->GetObjects().first(); creature != nullptr;
         creature = creature->mLinkCreature.mNext) {
      if (IsTargetLeft(mgr, *creature->EntityGOC())) {
        return true;
      }
    }
  }
  if (AnyActiveTargetsRemain(
          mgr, static_cast< const TAiTargetList* >(area->GetGameObjectSmallList(NGameObjectList::kSL_AiTargets)))) {
    return true;
  }
  const CGameArea* const parent = area->GetParentArea(mgr);
  return parent != nullptr &&
         AnyActiveTargetsRemain(mgr, static_cast< const TAiTargetList* >(
                                         parent->GetGameObjectSmallList(NGameObjectList::kSL_AiTargets)));
}

bool CAttackEncounter::AnyActiveTargetsRemain(CStateManager& mgr, const TAiTargetList* targets) const {
  if (targets != nullptr) {
    for (const CAiTargetGOC* target = targets->GetObjects().first(); target != nullptr;
         target = target->mLinkAiTarget.mNext) {
      if (IsTargetLeft(mgr, *target->EntityGOC())) {
        return true;
      }
    }
  }
  return false;
}
