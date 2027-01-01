#include "MetroidPrime/Components/CRumbleEffectsDefinitionGOC.hpp"

#include "Kyoto/CResourceStore.hpp"
#include "Kyoto/Input/CVibration.hpp"
#include "Kyoto/Math/CMayaSpline.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRumbleEffectsDefinition.hpp"
#include "rstl/ncrc_ptr.hpp"

COMPONENT_CASTS_SOURCE(CRumbleEffectsDefinitionGOC, 0x12d9053f)

COMPONENT_TYPE_SOURCE(CRumbleEffectsDefinitionGOC, 0x12d9053f)

COMPONENT_INTERFACE_SOURCE(CRumbleEffectsDefinitionGOC, 0x12d9053f)

void CRumbleEffectsDefinitionGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CRumbleEffectsDefinitionGOC::CRumbleEffectsDefinitionGOC(SGOComponentInfo& info)
: CGameObjectComponent(info) {}

CRumbleEffectsDefinitionGOC::~CRumbleEffectsDefinitionGOC() {}

void CRumbleEffectsDefinitionGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  if (IsReallyActive()) {
    ConstructRumbleEffectsDefinition(mgr);
  }
}

void CRumbleEffectsDefinitionGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    ConstructRumbleEffectsDefinition(mgr);
  } else {
    DestroyRumbleEffectsDefinition(mgr);
  }
}

void CRumbleEffectsDefinitionGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  DestroyRumbleEffectsDefinition(mgr);
}

void CRumbleEffectsDefinitionGOC::ConstructRumbleEffectsDefinition(CStateManager& mgr) {
  mDefinition = rstl::make_rc_ptr< CRumbleManager::SRumbleEffectsDefinition >();
  const ulong count = ulong(long(Properties< SLdrRumbleEffectsDefinition >().x8_.size()));
  mVibrations.reserve(count);
  mDefinition->mEffects.reserve(count);
  mDefinition->mVibrations.reserve(count);
  mDefinition->mGlobalVibrations.reserve(count);
  mDefinition->mCurves.reserve(count);
  mDefinition->mGlobalCurves.reserve(count);
  for (const SLdrRumbleEffectData& data : Properties< SLdrRumbleEffectsDefinition >().x8_) {
    CRumbleManager::ERumbleDefinitionType type;
    int index;
    if (data.x330_) {
      if (data.x331_) {
        index = mDefinition->mGlobalVibrations.size();
        mDefinition->mGlobalVibrations.push_back(CRumbleManager::SGlobalBinaryVibrationDefinition{data.x4_});
        type = CRumbleManager::kRDT_GlobalBinaryVibration;
      } else {
        index = mDefinition->mVibrations.size();
        const CRumbleManager::SAttenuatedBinaryVibrationDefinition definition(data.x4_, data.xf8_, data.x130_);
        mDefinition->mVibrations.push_back(definition);
        type = CRumbleManager::kRDT_BinaryVibration;
      }
    } else if (data.x331_) {
      index = mDefinition->mGlobalCurves.size();
      const CRumbleManager::SGlobalEffectDefinition definition(data.x168_, data.x1a0_, data.x1d8_, data.x210_,
                                                               data.x248_, data.x280_, data.x2b8_, data.x2f0_,
                                                               data.x328_, data.x32c_);
      mDefinition->mGlobalCurves.push_back(definition);
      type = CRumbleManager::kRDT_GlobalEffect;
    } else {
      // The low frequency can follow the high one, an octave below.
      CMayaSpline lowFrequency;
      if (data.x332_) {
        const CMayaSpline& spline = data.x18_;
        CMayaSpline::KnotVector knots(spline.GetKnots());
        for (CMayaSplineKnot& knot : knots) {
          knot.ScaleAmplitude(0.5f);
        }
        lowFrequency = CMayaSpline(rstl::move(knots), spline.GetMinAmplitude(), spline.GetMaxAmplitude(),
                                   spline.GetClampMode(), spline.GetPreInfinity(), spline.GetPostInfinity());
      }
      index = mDefinition->mCurves.size();
      const CRumbleManager::SAttenuatedEffectDefinition definition(
          data.x18_, data.x50_, data.x332_ ? lowFrequency : data.x88_, data.x332_ ? data.x50_ : data.xc0_, data.xf8_,
          data.x130_, data.x328_, data.x32c_);
      mDefinition->mCurves.push_back(definition);
      type = CRumbleManager::kRDT_Effect;
    }
    const rstl::pair< CRumbleManager::ERumbleDefinitionType, int > effect(type, index);
    mDefinition->mEffects.insert_sorted(data.x0_, effect);
    mVibrations.push_back(CVibration::Create(*gpResourceStore, data.x4_, EntityGOC()->GetAreaAssetId()));
  }
  mgr.RumbleManagers()->AddEffectsDefinition(AsReal(Properties< SLdrRumbleEffectsDefinition >().x30_), mDefinition);
}

void CRumbleEffectsDefinitionGOC::DestroyRumbleEffectsDefinition(CStateManager& mgr) {
  if (mDefinition.get() != nullptr) {
    mgr.RumbleManagers()->RemoveEffectsDefinition(mDefinition);
    mDefinition = rstl::rc_ptr< CRumbleManager::SRumbleEffectsDefinition >();
  }
  mVibrations.clear();
}

COMPONENT_CONSTRUCT(CRumbleEffectsDefinitionGOC)
COMPONENT_SIZE(CRumbleEffectsDefinitionGOC)
