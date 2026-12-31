#include "MetroidPrime/CRuleStack.hpp"

#include "rstl/algorithm.hpp"

CRuleStack::CRuleStack(const CGameObjectComponent& owner) : mOwner(owner), mHasBase(false) {}

void CRuleStack::Reset() {
  mRuleSets.forget_all();
  mHasBase = false;
}

void CRuleStack::PushRuleset(uint id) {
  const rstl::deque< uint >::iterator it = rstl::find(mRuleSets.begin(), mRuleSets.end(), id);
  if (it != mRuleSets.end()) {
    mRuleSets.internal_erase(it, 1);
  }
  mRuleSets.push_front(id);
}

CRuleStack::SPopped CRuleStack::TryPopRuleset(uint id) {
  if (mRuleSets.empty()) {
    return {0, true};
  }
  const rstl::deque< uint >::iterator it = rstl::find(mRuleSets.begin(), mRuleSets.end(), id);
  if (it != mRuleSets.begin()) {
    if (it != mRuleSets.end()) {
      mRuleSets.internal_erase(it, 1);
    }
    return {0, false};
  }
  mRuleSets.internal_erase(it, 1);
  return {mRuleSets.empty() ? 0 : mRuleSets.front(), true};
}

void CRuleStack::SetBaseRuleset(uint id) {
  if (mHasBase) {
    mRuleSets.back() = id;
  } else {
    mRuleSets.push_back(id);
    mHasBase = true;
  }
}
