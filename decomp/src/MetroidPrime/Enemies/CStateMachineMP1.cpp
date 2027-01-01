#include "MetroidPrime/Enemies/CStateMachineMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "Kyoto/Streams/CFormDescriptor.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/CMemoryInStream.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Enemies/CAiMP1.hpp"

void CStateMachineStateMP1::Update(CStateManager& mgr, CAiMP1& ai, float dt) {
  if (mState == nullptr) {
    return;
  }
  mTime += dt;
  mState->CallFunc(mgr, ai, kStateMsg_Update, dt);
  for (int i = 0; i < mState->GetNumTriggers(); ++i) {
    const CAiTriggerMP1* trigger = mState->GetTrig(i);
    const CAiStateMP1* state = nullptr;
    bool passed = true;
    while (passed && trigger != nullptr) {
      passed = false;
      if (trigger->CallFunc(mgr, ai)) {
        passed = true;
        state = trigger->GetState();
        trigger = trigger->GetAnd();
      }
    }

    if (passed && state != nullptr) {
      mState->CallFunc(mgr, ai, kStateMsg_Deactivate, 0.f);
      mState = state;
      mTime = 0.f;
      mCodeTrigger = false;
      const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->CurrentArea();
      mRandom = area->Random().Float();
      mState->CallFunc(mgr, ai, kStateMsg_Activate, 0.f);
      return;
    }
  }
}

void CStateMachineStateMP1::SetState(CStateManager& mgr, CAiMP1& ai, int index) {
  const CAiStateMP1* state = &mMachine->GetStateVector()[index];
  if (mState == state) {
    return;
  }
  if (mState != nullptr) {
    mState->CallFunc(mgr, ai, kStateMsg_Deactivate, 0.f);
  }
  mState = state;
  mTime = 0.f;
  const rstl::ncrc_ptr< CGameArea > area = mgr.AreaManager()->CurrentArea();
  mRandom = area->Random().Float();
  mCodeTrigger = false;
  mState->CallFunc(mgr, ai, kStateMsg_Activate, 0.f);
}

void CStateMachineStateMP1::SetState(CStateManager& mgr, CAiMP1& ai,
                                     const CStateMachineMP1* machine, const rstl::string& name) {
  if (machine == nullptr) {
    return;
  }
  if (mMachine == nullptr) {
    Setup(machine);
  }
  SetState(mgr, ai, machine->GetStateIndex(name));
}

void CStateMachineStateMP1::Setup(const CStateMachineMP1* machine) {
  mMachine = machine;
  mState = nullptr;
  mTime = 0.f;
  mRandom = 0.f;
  mDelay = 0.f;
}

int CStateMachineMP1::GetStateIndex(const rstl::string& name) const {
  for (int i = 0; i < mStates.size(); ++i) {
    if (__builtin_strncmp(mStates[i].GetName(), name.data(), 31) == 0) {
      return i;
    }
  }
  return 0;
}

CStateMachineStateMP1::CStateMachineStateMP1()
: mMachine(nullptr)
, mState(nullptr)
, mTime(0.f)
, mRandom(0.f)
, mDelay(0.f)
, mFixedRandom(0.f)
, mCodeTrigger(false) {}

const char* CStateMachineStateMP1::GetName() const {
  return mState != nullptr ? mState->GetName() : nullptr;
}

// A name of up to 31 characters and what ends it.
static inline void ReadName(CInputStream& in, char* name) {
  uint length = 0;
  for (; length < 31; ++length) {
    name[length] = in.Get< char >();
    if (name[length] == '\0') {
      break;
    }
  }
  name[length] = '\0';
}

CStateMachineMP1::CStateMachineMP1(CInputStream& in) {
  const int stateCount = in.Get< int >();
  mStates.reserve(stateCount);
  for (int i = 0; i < stateCount; ++i) {
    char name[32];
    ReadName(in, name);
    mStates.push_back(CAiStateMP1(CAiMP1::GetStateFunc(name), name));
  }

  mTriggers.reserve(in.Get< int >());
  for (int i = 0; i < stateCount; ++i) {
    CAiStateMP1& state = mStates[i];
    const int first = mTriggers.size();
    state.SetNumTriggers(in.Get< int >());
    if (state.GetNumTriggers() == 0) {
      continue;
    }
    for (int j = 0; j < state.GetNumTriggers(); ++j) {
      mTriggers.push_back(CAiTriggerMP1());
    }
    state.SetTriggers(&mTriggers[first]);

    CAiTriggerMP1* last = nullptr;
    for (int j = 0; j < state.GetNumTriggers(); ++j) {
      const int count = in.Get< int >();
      for (int k = 0; k < count; ++k) {
        char name[32];
        ReadName(in, name);
        const bool lnot = name[0] == '!';
        const CAiTriggerFuncMP1 func = CAiMP1::GetTriggerFunc(lnot ? name + 1 : name);
        const float arg = in.Get< float >();
        CAiTriggerMP1* trigger;
        if (k < count - 1) {
          mTriggers.push_back(CAiTriggerMP1());
          trigger = &mTriggers[mTriggers.size() - 1];
        } else {
          trigger = &state.GetTrig(j)[0];
        }
        if (k == 0) {
          trigger->Setup(func, lnot, arg, &mStates[in.Get< int >()]);
        } else {
          trigger->Setup(func, lnot, arg, last);
        }
        last = trigger;
      }
    }
  }
}

const CFactoryFnReturn FFiniteStateMachineFactoryMP1(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                                       IObjectStore* store) {
  CMemory::COverrideAllocationHintPusher hint(
      IAllocator::EHint(CMemory::GetOverrideAllocationHint() | IAllocator::kHI_ScopedAllocator));
  CMemoryInStream in(data.get(), size);
  const CFormDescriptor form(in);
  in.SetEndian(CInputStream::kFEM_Big);
  CStateMachineMP1* const object = NEW CStateMachineMP1(in);
  return rstl::auto_ptr< IObj >(NEW TObjOwnerDerivedFromIObj< CStateMachineMP1 >(object));
}

extern const SFactoryDefinition FFiniteStateMachineFactoryMP1Def;
const SFactoryDefinition FFiniteStateMachineFactoryMP1Def = {&FFiniteStateMachineFactoryMP1, 0, 'LFSM'};
