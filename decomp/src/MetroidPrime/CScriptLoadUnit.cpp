#include "MetroidPrime/CScriptLoadUnit.hpp"

#include "Kyoto/Basics/CStopwatch.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "rstl/reserve_by_doubling.hpp"

const rstl::string CScriptLoadUnit::skLoadUnitEnvVarName(rstl::string_l("LoadUnit_LoadVar"));

CScriptLoadUnit::CScriptLoadUnit(const CScriptLoadUnitResourceData& data, TFlags flags, rstl::vector< CToken >& tokens,
                                 bool preload)
: mData(&data), mState(kLS_Unloaded), mFlags(flags), mFirstToWaitFor(0), mPreload(preload) {
  mTokens.swap(tokens);
}

CScriptLoadUnit::~CScriptLoadUnit() {}

// Counts what is being loaded and starts more, up to the given number. Whether there is nothing left to do.
bool CScriptLoadUnit::ProcessLoads(int most, int& busy) {
  busy = 0;
  if (mState == kLS_Loading) {
    const int count = mTokens.size();
    for (int i = mFirstToWaitFor; i < count && busy < most && mTokens[i].IsLocked(); ++i) {
      if (!mTokens[i].HasLoaded()) {
        ++busy;
      } else if (i == mFirstToWaitFor) {
        ++mFirstToWaitFor;
      }
    }
    for (int i = mFirstToWaitFor; i < count && busy < most; ++i) {
      if (!mTokens[i].IsLocked()) {
        mTokens[i].Lock();
        if (!mTokens[i].HasLoaded()) {
          ++busy;
        }
      }
    }
    if (busy == 0) {
      mState = kLS_Loaded;
    }
  }
  return mState != kLS_Loading;
}

bool CScriptLoadUnit::ProcessUnloads() {
  if (mState != kLS_Unloaded) {
    for (CToken* token = mTokens.data() + mTokens.size(); token != mTokens.data();) {
      --token;
      if (token->IsLocked()) {
        token->Unlock();
      }
    }
    mState = kLS_Unloaded;
  }
  return true;
}

CScriptLoadUnit::ELoadState CScriptLoadUnit::GetLoadState() const { return mState; }

const rstl::vector< CToken >& CScriptLoadUnit::GetTokens() const { return mTokens; }

// The models of the world.
void CScriptLoadUnit::GetPreloadTokens(rstl::vector< CToken* >& out) {
  for (CToken& token : mTokens) {
    if (token.HasReference() && token.GetObjectTag().GetType() == 'WMDL') {
      rstl::reserve_by_doubling(out, ulong(long(out.size()) + 1), 1);
      out.push_back(&token);
    }
  }
}

bool CScriptLoadUnit::ClearTokens(float seconds) {
  const long start = CStopwatch::Now();
  while (!mTokens.empty()) {
    mTokens.pop_back();
    if (CStopwatch::ToSeconds(CStopwatch::Now() - start) > seconds) {
      return false;
    }
  }
  mFirstToWaitFor = 0;
  return true;
}

void CScriptLoadUnit::BeginLoading() { mState = kLS_Loading; }
