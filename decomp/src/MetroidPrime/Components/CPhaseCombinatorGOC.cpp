#include "MetroidPrime/Components/CPhaseCombinatorGOC.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CPhaseRelayGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCIter.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhaseCombinator.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/reserve_by_doubling.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_PhaseRelay = {0xb1f5da61};
static const EComponentInterfaceType skPhaseResponderInterface = EComponentInterfaceType(0x25d40ac3);

namespace {
// Whether a phase has no other tags.
struct SHasOnly {
  inline explicit SHasOnly(const IPhaseResponderGOC::TTags& tags) : mTags(tags) {}
  inline bool operator()(const NPhaseCombinator::SPhaseData& data) const {
    for (int i = 0; i < data.mTags.size(); ++i) {
      if (rstl::find(mTags.begin(), mTags.end(), data.mTags[i]) == mTags.end()) {
        return false;
      }
    }
    return true;
  }

  IPhaseResponderGOC::TTags mTags;
};

template < typename It >
inline It FindForTags(It first, It last, const IPhaseResponderGOC::TTags& tags) {
  const SHasOnly wanted(tags);
  while (first != last && !wanted(*first)) {
    ++first;
  }
  return first;
}
} // namespace

COMPONENT_CASTS_SOURCE(CPhaseCombinatorGOC, 0xb9fac2df)

COMPONENT_TYPE_SOURCE(CPhaseCombinatorGOC, 0xb9fac2df)

void CPhaseCombinatorGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CPhaseCombinatorGOC::CPhaseCombinatorGOC(SGOComponentInfo& info) : IPhaseResponderGOC(info) {
  mPhases.reserve(2);
  InitializeOperation();
}

CPhaseCombinatorGOC::~CPhaseCombinatorGOC() {}

void CPhaseCombinatorGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  SetExternallyDriven_Linked(mgr, kED_No);
}

void CPhaseCombinatorGOC::InitializeOperation() {
  mOperation = IPhaseCombinatorOperation::BuildFromScriptData(
      InterfaceOf< SLdrIPhaseCombinatorOperation >(Properties< SLdrPhaseCombinator >().x8_));
}

void CPhaseCombinatorGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  SetExternallyDriven_Linked(mgr, IsReallyActive() ? kED_Yes : kED_No);
}

void CPhaseCombinatorGOC::SetExternallyDriven_Linked(CStateManager& mgr, EExternallyDriven driven) const {
  const float phase = CombinePhases();
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  NGOCIter::CLinkedComponentRange range =
      LinkedComponentRange(mgr.GetObjectManager(), skSL_PhaseRelay, skPhaseResponderInterface, nullptr);
  for (NGOCIter::CLinkedComponentRange::const_iterator it = range.begin(), end = range.end(); it != end; ++it) {
    if (CPhaseRelayGOC* relay = CPhaseRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(*it))) {
      relay->SetExternallyDriven(mgr, driven, CDataEnumValue::Invalid(), Properties< SLdrPhaseCombinator >().x40_,
                                 Properties< SLdrPhaseCombinator >().x18_);
      if (driven == kED_Yes) {
        relay->SetPhase(mgr, phase, originator, CDataEnumValue::Invalid(), Properties< SLdrPhaseCombinator >().x40_,
                        Properties< SLdrPhaseCombinator >().x18_);
      }
    }
  }
}

void CPhaseCombinatorGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                   const CDataEnumValue& tag, int index, const TTags& tags) {
  if (tags.empty()) {
    if (!(tag == CDataEnumValue::Invalid())) {
      SetPhase(mgr, phase, originator, CDataEnumValue::Invalid(), index, TTags(1, tag));
    }
  } else if (NPhaseCombinator::SPhaseData* data = PhaseDataForTags(tags)) {
    data->mPhase = phase;
    PropagatePhase(mgr);
  }
}

NPhaseCombinator::SPhaseData* CPhaseCombinatorGOC::PhaseDataForTags(const TTags& tags) {
  return const_cast< NPhaseCombinator::SPhaseData* >(GetPhaseDataForTags(tags));
}

void CPhaseCombinatorGOC::PropagatePhase(CStateManager& mgr) const {
  const float phase = CombinePhases();
  const NScriptMsg::SOriginator originator = OriginatorOf(*this);
  NGOCIter::CLinkedComponentRange range =
      LinkedComponentRange(mgr.GetObjectManager(), skSL_PhaseRelay, skPhaseResponderInterface, nullptr);
  for (NGOCIter::CLinkedComponentRange::const_iterator it = range.begin(), end = range.end(); it != end; ++it) {
    if (CPhaseRelayGOC* relay = CPhaseRelayGOC::CastToPtr(mgr.ObjectManager().ComponentById(*it))) {
      relay->SetPhase(mgr, phase, originator, CDataEnumValue::Invalid(), Properties< SLdrPhaseCombinator >().x40_,
                      Properties< SLdrPhaseCombinator >().x18_);
    }
  }
}

void CPhaseCombinatorGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag,
                                              int index, const TTags& tags) {
  const TTags one(1, tag);
  const TTags& wanted = tags.empty() ? one : tags;
  if (wanted.empty()) {
    return;
  }
  const TPhases::iterator it = FindForTags(mPhases.begin(), mPhases.end(), wanted);
  if (driven == kED_No) {
    if (it == mPhases.end()) {
      return;
    }
    mPhases.erase(it);
  } else if (driven == kED_Yes) {
    if (it != mPhases.end()) {
      return;
    }
    rstl::reserve_by_doubling(mPhases, ulong(long(mPhases.size())) + 1, 1);
    mPhases.push_back(NPhaseCombinator::SPhaseData{wanted, 0.f});
  } else {
    return;
  }
  PropagatePhase(mgr);
}

void CPhaseCombinatorGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (tags.empty()) {
    if (!(tag == CDataEnumValue::Invalid())) {
      ResetPhase(mgr, CDataEnumValue::Invalid(), TTags(1, tag));
    }
  } else if (NPhaseCombinator::SPhaseData* data = PhaseDataForTags(tags)) {
    data->mPhase = 0.f;
    PropagatePhase(mgr);
  }
}

void CPhaseCombinatorGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  SetExternallyDriven_Linked(mgr, IsReallyActive() ? kED_Yes : kED_No);
}

float CPhaseCombinatorGOC::CombinePhases() const {
  return mOperation.get() != nullptr ? CMath::Clamp(0.f, mOperation->CombinePhases(mPhases), 1.f) : 0.f;
}

const NPhaseCombinator::SPhaseData* CPhaseCombinatorGOC::GetPhaseDataForTags(const TTags& tags) const {
  if (tags.empty()) {
    return nullptr;
  }
  const TPhases::const_iterator it = FindForTags(mPhases.begin(), mPhases.end(), tags);
  return it != mPhases.end() ? it.get_pointer() : nullptr;
}

COMPONENT_CONSTRUCT(CPhaseCombinatorGOC)
COMPONENT_SIZE(CPhaseCombinatorGOC)
