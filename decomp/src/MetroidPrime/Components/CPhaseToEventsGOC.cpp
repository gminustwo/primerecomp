#include "MetroidPrime/Components/CPhaseToEventsGOC.hpp"

#include "Kyoto/CDataEnumValue.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CSimpleSoundGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrPhaseToEvents.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Sound = {0xbcdb4dde};
static const EComponentInterfaceType skPhaseResponderInterface = EComponentInterfaceType(0x25d40ac3);
static const NScriptMsg::EScriptEvent skSE_ReachedEnd = {0xc6d982f4};
static const NScriptMsg::EScriptEvent skSE_ReachedStart = {0x1333855a};
static const NScriptMsg::EScriptEvent skStageEnded[] = {{0x1e9598e9}, {0xca7f4901}, {0x757767b3}, {0xc5e1d8a6}};
static const NScriptMsg::EScriptEvent skStageEndedBackward[] = {{0x410eb206}, {0x1bcbc80c}, {0x9fb07991}, {0x4edee4f2}};
static const NScriptMsg::EScriptEvent skPointPassed[] = {{0x083c7f8a}, {0x82c0a3d3}, {0x8b66b48b}, {0xd19642c5},
                                                         {0x95f36edb}, {0x52b631cd}, {0x22871f29}, {0x7301ff45},
                                                         {0x95c29563}, {0x29681105}};

static inline bool IsClose(float a, float b) {
  return __builtin_fabsf(a - b) < 1e-5f;
}

static inline IPhaseResponderGOC* Responder(CStateManager& mgr, TUniqueId id) {
  CGameObjectComponent* const component = mgr.ObjectManager().ComponentById(id);
  return component != nullptr && component->GetInterfaceType() == skPhaseResponderInterface
             ? static_cast< IPhaseResponderGOC* >(component)
             : nullptr;
}

static inline void Drive(CStateManager& mgr, IPhaseResponderGOC& responder,
                         IPhaseResponderGOC::EExternallyDriven driven) {
  responder.SetExternallyDriven(mgr, driven, CDataEnumValue::Invalid(), -1, IPhaseResponderGOC::TTags());
}

static inline void Move(CStateManager& mgr, IPhaseResponderGOC& responder, float phase,
                        const NScriptMsg::SOriginator& originator) {
  responder.SetPhase(mgr, phase, originator, CDataEnumValue::Invalid(), -1, IPhaseResponderGOC::TTags());
}

COMPONENT_CASTS_SOURCE(CPhaseToEventsGOC, 0x921362)

COMPONENT_TYPE_SOURCE(CPhaseToEventsGOC, 0x921362)

void CPhaseToEventsGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  }
}

void CPhaseToEventsGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {}

CPhaseToEventsGOC::CPhaseToEventsGOC(SGOComponentInfo& info)
: IPhaseResponderGOC(info)
, mSound(kInvalidUniqueId)
, mPhase(0.f)
, mStages()
, mBuilt(false)
, mExternallyDriven(false)
, mSoundPlaying(false)
, mFirstStage(-1) {}

CPhaseToEventsGOC::~CPhaseToEventsGOC() {}

void CPhaseToEventsGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mSound = FindLinkedComponent(mgr.GetObjectManager(), skSL_Sound, EComponentInterfaceType(0xb6ec1a51));
}

void CPhaseToEventsGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (IsReallyActive()) {
    BuildStages(mgr);
  }
}

void CPhaseToEventsGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive() && !mBuilt) {
    BuildStages(mgr);
  }
}

void CPhaseToEventsGOC::BuildPhaseResponderVector(CStateManager& mgr, const NScriptMsg::EScriptLink& link,
                                                  rstl::vector< TUniqueId >& responders) {
  responders.clear();
  FindLinkedComponents(mgr.GetObjectManager(), link, skPhaseResponderInterface, responders);
}

void CPhaseToEventsGOC::BuildPhaseResponderVectors(CStateManager& mgr) {
  BuildPhaseResponderVector(mgr, {0x495c43b1}, mStages[0].mResponders);
  BuildPhaseResponderVector(mgr, {0x0027c144}, mStages[1].mResponders);
  BuildPhaseResponderVector(mgr, {0xdf7558ad}, mStages[2].mResponders);
  BuildPhaseResponderVector(mgr, {0x3e3386f6}, mStages[3].mResponders);
  BuildPhaseResponderVector(mgr, {0x0e69b500}, mStages[4].mResponders);
}

void CPhaseToEventsGOC::BuildStages(CStateManager& mgr) {
  const SStage unused;
  for (SStage& stage : mStages) {
    stage = unused;
  }
  BuildPhaseResponderVectors(mgr);
  mFirstStage = -1;
  const TSLdrVector< float >& ends = Properties< SLdrPhaseToEvents >().x8_;
  if (ends.size() > 0) {
    mStages[0].mValid = true;
    mStages[0].mEnd = ends[0];
    float end = ends[0];
    mFirstStage = 0;
    for (int i = 1; i != ends.size(); ++i) {
      if (i < kStageCount && ends[i] >= end) {
        end = ends[i];
        mStages[i].mValid = true;
        mStages[i].mEnd = end;
      }
    }
  }
  SetPhase(mgr, mPhase, kIP_Yes, OriginatorOf(*this));
  mBuilt = true;
}

void CPhaseToEventsGOC::SetPhase(CStateManager& mgr, float phase, const NScriptMsg::SOriginator& originator,
                                 const CDataEnumValue& tag, int index, const TTags& tags) {
  SetPhase(mgr, phase, kIP_No, originator);
}

void CPhaseToEventsGOC::SetPhase(CStateManager& mgr, float phase, EInitialPhase initial,
                                 const NScriptMsg::SOriginator& originator) {
  if (!IsReallyActive()) {
    return;
  }
  const float old = mPhase;
  mPhase = phase;
  if (old <= phase) {
    float start = 0.f;
    for (int i = 0; i < kStageCount; ++i) {
      const SStage& stage = mStages[i];
      if (!stage.mValid) {
        continue;
      }
      bool wasBefore, wasIn, isIn;
      if (i == mFirstStage) {
        wasBefore = old <= start || IsClose(old, start);
        wasIn = !wasBefore && old < stage.mEnd;
        isIn = start < phase && !IsClose(phase, start) && phase < stage.mEnd;
      } else {
        wasBefore = old < start;
        wasIn = old >= start && old < stage.mEnd;
        isIn = start <= phase && phase < stage.mEnd;
      }
      const bool isPast = stage.mEnd <= phase;
      if (initial == kIP_Yes && isIn) {
        for (const TUniqueId& id : stage.mResponders) {
          if (IPhaseResponderGOC* const responder = Responder(mgr, id)) {
            Drive(mgr, *responder, kED_Yes);
          }
        }
      }
      if (wasBefore || wasIn) {
        if (isIn) {
          float part = 1.f;
          if (stage.mEnd - start > 0.f) {
            part = (phase - start) / (stage.mEnd - start);
          }
          for (const TUniqueId& id : stage.mResponders) {
            if (IPhaseResponderGOC* const responder = Responder(mgr, id)) {
              if (wasBefore) {
                Drive(mgr, *responder, kED_Yes);
              }
              Move(mgr, *responder, part, originator);
            }
          }
        } else if (isPast) {
          for (const TUniqueId& id : stage.mResponders) {
            if (IPhaseResponderGOC* const responder = Responder(mgr, id)) {
              if (wasBefore) {
                Drive(mgr, *responder, kED_Yes);
              }
              Move(mgr, *responder, 1.f, originator);
              Drive(mgr, *responder, kED_No);
            }
          }
          if (i < 4) {
            QueueScriptMsgs(skStageEnded[i], mgr, originator);
          }
        }
      }
      start = stage.mEnd;
    }
  } else {
    float start = 0.f;
    for (int i = kStageCount - 1; i >= 0; --i) {
      const SStage& stage = mStages[i];
      if (!stage.mValid) {
        continue;
      }
      if (i == 0) {
        start = 0.f;
      }
      for (int j = i - 1; j >= 0; --j) {
        if (mStages[j].mValid) {
          start = mStages[j].mEnd;
          break;
        }
      }
      bool wasIn, isIn, isBefore;
      if (i == mFirstStage) {
        wasIn = old > start && !IsClose(old, start) && old < stage.mEnd;
        isIn = start < phase && !IsClose(phase, start) && phase < stage.mEnd;
        isBefore = start >= phase || IsClose(phase, start);
      } else {
        wasIn = old >= start && old < stage.mEnd;
        isIn = start <= phase && phase < stage.mEnd;
        isBefore = start > phase;
      }
      if (initial == kIP_Yes && isIn) {
        for (const TUniqueId& id : stage.mResponders) {
          if (IPhaseResponderGOC* const responder = Responder(mgr, id)) {
            Drive(mgr, *responder, kED_Yes);
          }
        }
      }
      const bool wasPast = old >= stage.mEnd;
      if (!wasPast && !wasIn) {
        continue;
      }
      if (isIn) {
        float part = 1.f;
        if (stage.mEnd - start > 0.f) {
          part = (phase - start) / (stage.mEnd - start);
        }
        for (const TUniqueId& id : stage.mResponders) {
          if (IPhaseResponderGOC* const responder = Responder(mgr, id)) {
            if (wasPast) {
              Drive(mgr, *responder, kED_Yes);
            }
            Move(mgr, *responder, part, originator);
          }
        }
      } else if (isBefore) {
        for (const TUniqueId& id : stage.mResponders) {
          if (IPhaseResponderGOC* const responder = Responder(mgr, id)) {
            if (wasPast) {
              Drive(mgr, *responder, kED_Yes);
            }
            Move(mgr, *responder, 0.f, originator);
            Drive(mgr, *responder, kED_No);
          }
        }
      }
      if (wasPast && i < 4 && (isBefore || isIn)) {
        QueueScriptMsgs(skStageEndedBackward[i], mgr, originator);
      }
    }
  }
  if (mSoundPlaying) {
    if (CSimpleSoundGOC* const sound = CSimpleSoundGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSound))) {
      sound->SetSplineTime(phase);
    }
  }
  if (!IsClose(old, mPhase)) {
    const SLdrPhaseToEvents& properties = Properties< SLdrPhaseToEvents >();
    if (mPhase < old) {
      for (int i = 0; i < properties.x30_.size(); ++i) {
        const SLdrPhaseEvent& event = properties.x30_[i];
        if (event.mBackward && old > event.mPhase && i < 10 && mPhase <= event.mPhase) {
          QueueScriptMsgs(skPointPassed[i], mgr, originator);
        }
      }
    } else {
      for (int i = 0; i < properties.x30_.size(); ++i) {
        const SLdrPhaseEvent& event = properties.x30_[i];
        if (event.mForward && old < event.mPhase && i < 10 && mPhase >= event.mPhase) {
          QueueScriptMsgs(skPointPassed[i], mgr, originator);
        }
      }
    }
  }
  if (!IsClose(old, 1.f) && IsClose(phase, 1.f)) {
    QueueScriptMsgs(skSE_ReachedEnd, mgr, originator);
  } else if (__builtin_fabsf(phase) < 1e-5f && !(__builtin_fabsf(old) < 1e-5f)) {
    QueueScriptMsgs(skSE_ReachedStart, mgr, originator);
  }
}

void CPhaseToEventsGOC::SetExternallyDriven(CStateManager& mgr, EExternallyDriven driven, const CDataEnumValue& tag,
                                            int index, const TTags& tags) {
  const bool wasDriven = mExternallyDriven;
  mExternallyDriven = driven == kED_Yes;
  if (driven == kED_Yes && !wasDriven) {
    if (CSimpleSoundGOC* const sound = CSimpleSoundGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSound))) {
      sound->Play(EntityGOC()->Placement().mTranslation);
      mSoundPlaying = true;
    }
  } else if (driven != kED_Yes && mSoundPlaying) {
    if (CSimpleSoundGOC* const sound = CSimpleSoundGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSound))) {
      sound->Stop();
      mSoundPlaying = false;
    }
  }
}

void CPhaseToEventsGOC::ResetPhase(CStateManager& mgr, const CDataEnumValue& tag, const TTags& tags) {
  if (IsReallyActive()) {
    SetPhase(mgr, 0.f, kIP_No, OriginatorOf(*this));
  }
}

COMPONENT_CONSTRUCT(CPhaseToEventsGOC)
COMPONENT_SIZE(CPhaseToEventsGOC)
