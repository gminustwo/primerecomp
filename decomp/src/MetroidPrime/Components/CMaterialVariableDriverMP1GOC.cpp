#include "MetroidPrime/Components/CMaterialVariableDriverMP1GOC.hpp"

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/Math/CColor4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "MetroidPrime/CActorMP1.hpp"
#include "MetroidPrime/CModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CSkinnedModelSceneNodeProxyMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrColorActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrMaterialVariableDriverMP1.hpp"
#include "MetroidPrime/ScriptLoader/SLdrRealActionPayload.hpp"
#include "MetroidPrime/ScriptLoader/SLdrVectorActionPayload.hpp"
#include "MetroidPrime/TCastTo.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Target = {0xb812f532};

enum { kDT_Float = 1, kDT_Int = 2, kDT_Vector4 = 3, kDT_Color = 4, kDT_Vector3 = 11 };

COMPONENT_CASTS_SOURCE(CMaterialVariableDriverMP1GOC, 0x8a12a2f9)

CMaterialVariableDriverMP1GOC::CMaterialVariableDriverMP1GOC(SGOComponentInfo& info)
: IMaterialVariableDriverGOC(info) {}

COMPONENT_TYPE_SOURCE(CMaterialVariableDriverMP1GOC, 0x8a12a2f9)

void CMaterialVariableDriverMP1GOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x306d66ed:
    OnAction_SendFloatValue(mgr, msg, PayloadOf< SLdrRealActionPayload >(msg));
    break;
  case 'ACMP':
    OnAction_ActivateComponent(mgr, msg);
    break;
  case 'ACTV':
    OnAction_ActivateGameObject(mgr, msg);
    break;
  case 0x4494e0fc:
    OnAction_SendIntValue(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 'ICMP':
    OnAction_DeactivateComponent(mgr, msg);
    break;
  case 'ICTV':
    OnAction_DeactivateGameObject(mgr, msg);
    break;
  case 0x4d976049:
    OnAction_SendVector3Value(mgr, msg, PayloadOf< SLdrVectorActionPayload >(msg));
    break;
  case 'XDEL':
    OnAction_Delete(mgr, msg);
    break;
  case 0xb6c0a2c3:
    OnAction_SendColorValue(mgr, msg, PayloadOf< SLdrColorActionPayload >(msg));
    break;
  }
}

void CMaterialVariableDriverMP1GOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {}

CMaterialVariableDriverMP1GOC::STarget::STarget(TUniqueId id, NModelDataMP1::TWhichModels models)
: mId(id)
, mModels(models) {}

CMaterialVariableDriverMP1GOC::SVariableInfo::SVariableInfo(const NMaterialInstance::CVariableBindingKey& key,
                                                            NCustomMaterial::EDataType type, TTargets&& targets)
: mKey(key)
, mType(uchar(type))
, mTargets(rstl::move(targets)) {}

CMaterialVariableDriverMP1GOC::~CMaterialVariableDriverMP1GOC() {}

void CMaterialVariableDriverMP1GOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (!mVariable.valid()) {
    RebuildVariableInfo(mgr);
  }
}

void CMaterialVariableDriverMP1GOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mVariable.clear();
}

void CMaterialVariableDriverMP1GOC::OnAction_SendIntValue(CStateManager& mgr, const CScriptMsg& msg,
                                                          const SLdrIntActionPayload& payload) {
  CMaterialVariableDriverMP1GOC::ApplyInt(mgr, payload.x8_);
}

void CMaterialVariableDriverMP1GOC::OnAction_SendFloatValue(CStateManager& mgr, const CScriptMsg& msg,
                                                            const SLdrRealActionPayload& payload) {
  CMaterialVariableDriverMP1GOC::ApplyFloat(mgr, payload.mValue);
}

void CMaterialVariableDriverMP1GOC::OnAction_SendColorValue(CStateManager& mgr, const CScriptMsg& msg,
                                                            const SLdrColorActionPayload& payload) {
  CMaterialVariableDriverMP1GOC::ApplyColor(mgr, payload.x8_);
}

void CMaterialVariableDriverMP1GOC::OnAction_SendVector3Value(CStateManager& mgr, const CScriptMsg& msg,
                                                              const SLdrVectorActionPayload& payload) {
  CMaterialVariableDriverMP1GOC::ApplyVector3f(mgr, payload.x8_);
}

void CMaterialVariableDriverMP1GOC::ApplyFloat(CStateManager& mgr, float value) {
  if (!IsReallyActive()) {
    return;
  }
  if (!mVariable.valid()) {
    RebuildVariableInfo(mgr);
  }
  if (mVariable.valid() && (*mVariable).mType == kDT_Float) {
    AddMaterialVariableDataToTargets(mgr, NMaterialInstance::CVariableData((*mVariable).mKey, value));
  }
}

void CMaterialVariableDriverMP1GOC::ApplyInt(CStateManager& mgr, int value) {
  if (IsReallyActive() && mVariable.valid() && (*mVariable).mType == kDT_Int) {
    AddMaterialVariableDataToTargets(mgr, NMaterialInstance::CVariableData((*mVariable).mKey, value));
  }
}

void CMaterialVariableDriverMP1GOC::ApplyVector3f(CStateManager& mgr, const CVector3f& value) {
  if (IsReallyActive() && mVariable.valid() && (*mVariable).mType == kDT_Vector3) {
    AddMaterialVariableDataToTargets(mgr, NMaterialInstance::CVariableData((*mVariable).mKey, value));
  }
}

void CMaterialVariableDriverMP1GOC::ApplyColor(CStateManager& mgr, const CColor4f& value) {
  if (IsReallyActive() && mVariable.valid() && ((*mVariable).mType == kDT_Vector4 || (*mVariable).mType == kDT_Color)) {
    const CVector4f vector(value.GetRed(), value.GetGreen(), value.GetBlue(), value.GetAlpha());
    AddMaterialVariableDataToTargets(mgr, NMaterialInstance::CVariableData((*mVariable).mKey, vector));
  }
}

void CMaterialVariableDriverMP1GOC::SetPhase(CStateManager& mgr, float phase) {
  CMaterialVariableDriverMP1GOC::ApplyFloat(mgr, RemapThroughPhaseSpline(phase));
}

float CMaterialVariableDriverMP1GOC::RemapThroughPhaseSpline(float phase) const {
  return Properties< SLdrMaterialVariableDriverMP1 >().mSpline.EvaluateAt(phase, nullptr);
}

bool CMaterialVariableDriverMP1GOC::RebuildVariableInfo(CStateManager& mgr) {
  const SLdrMaterialVariableDriverMP1& properties = Properties< SLdrMaterialVariableDriverMP1 >();
  mVariable.clear();
  CStateManagerGameLogicMP1* const logic = static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic());
  CFourCC name('----');
  if (!CFourCC::TryParse(properties.mMaterialVariableInfoMP1.x18_, name)) {
    return false;
  }
  const NMaterialInstance::CVariableBindingKey key = NMaterialInstance::CVariableBindingKey::Generate(
      NMaterialInstance::generate_material_set_hash(properties.mMaterialVariableInfoMP1.x0_), name);
  rstl::growable_reserved_vector< TUniqueId, 32 > objects;
  FindLinkedObjects(mgr.GetObjectManager(), skSL_Target, objects);
  if (objects.size() == 0) {
    return true;
  }
  TTargets targets;
  targets.reserve(objects.size());
  bool found = false;
  uchar type = 0;
  for (rstl::growable_reserved_vector< TUniqueId, 32 >::const_iterator id = objects.begin(); id != objects.end(); ++id) {
    const CActorMP1* const actor = TCastToConstPtr< CActorMP1 >(logic->GetObjectById(*id));
    if (actor == nullptr || !actor->HasModelData()) {
      return false;
    }
    const rstl::optional_object< NModelDataMP1::SMaterialVariableInfo > info =
        actor->GetModelData()->QueryModelMaterialVariableInfo(key, actor->GetOwnerGOC());
    if (!info.valid() || (found && (*info).mType != type)) {
      return false;
    }
    type = (*info).mType;
    targets.push_back(STarget(*id, (*info).mModels));
    found = true;
  }
  if (targets.size() != 0) {
    mVariable = SVariableInfo(key, NCustomMaterial::EDataType(type), rstl::move(targets));
  }
  return true;
}

void CMaterialVariableDriverMP1GOC::AddMaterialVariableDataToTargets(CStateManager& mgr,
                                                                     const NMaterialInstance::CVariableData& data) {
  CStateManagerGameLogicMP1* const logic = static_cast< CStateManagerGameLogicMP1* >(mgr.GameLogic());
  const TTargets& targets = (*mVariable).mTargets;
  for (TTargets::const_iterator target = targets.begin(); target != targets.end(); ++target) {
    CActorMP1* const actor = TCastToPtr< CActorMP1 >(logic->ObjectById(target->mId));
    if (actor == nullptr) {
      continue;
    }
    CModelDataMP1* const model = actor->ModelData();
    for (int i = 0; i < NModelDataMP1::kWM_Frozen + 1; ++i) {
      const NModelDataMP1::EWhichModel which = NModelDataMP1::EWhichModel(i);
      if (!target->mModels.Has(which)) {
        continue;
      }
      if (model->HasAnimation()) {
        if (CSkinnedModelSceneNodeProxyMP1* const node = model->PickAnimatedModelProxy(which)) {
          node->AddMaterialVariableData(data);
        }
      } else if (CModelSceneNodeProxyMP1* const node = model->PickStaticModelProxy(which)) {
        node->AddMaterialVariableData(data);
      }
    }
  }
}

COMPONENT_CONSTRUCT(CMaterialVariableDriverMP1GOC)
COMPONENT_SIZE(CMaterialVariableDriverMP1GOC)
