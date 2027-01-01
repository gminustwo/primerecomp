#pragma once

#include "Kyoto/Materials/NMaterialInstance.hpp"
#include "MetroidPrime/CModelDataMP1.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/Components/IMaterialVariableDriverGOC.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

struct SLdrColorActionPayload;
struct SLdrIntActionPayload;
struct SLdrRealActionPayload;
struct SLdrVectorActionPayload;

class CMaterialVariableDriverMP1GOC : public IMaterialVariableDriverGOC {
public:
  COMPONENT_CASTS(CMaterialVariableDriverMP1GOC);

  CMaterialVariableDriverMP1GOC(SGOComponentInfo& info);
  ~CMaterialVariableDriverMP1GOC() override;
  EGOComponentType GetComponentType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;
  // It has more virtual functions, not declared yet: ApplyFloatER, ApplyIntER, ApplyVector, ApplyColorER, SetPhaseER.

  void OnAction_SendIntValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrIntActionPayload& payload);
  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);
  void OnAction_SendColorValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrColorActionPayload& payload);
  void OnAction_SendFloatValue(CStateManager& mgr, const CScriptMsg& msg, const SLdrRealActionPayload& payload);
  void OnAction_SendVector3Value(CStateManager& mgr, const CScriptMsg& msg, const SLdrVectorActionPayload& payload);

  void ApplyFloat(CStateManager& mgr, float value) override;

  void ApplyInt(CStateManager& mgr, int value) override;

  void ApplyVector3f(CStateManager& mgr, const CVector3f& value) override;

  void ApplyColor(CStateManager& mgr, const CColor4f& value) override;

  void SetPhase(CStateManager& mgr, float phase) override;

  // An object whose materials have the variable, and which of its models.
  struct STarget {
    STarget(TUniqueId id, NModelDataMP1::TWhichModels models);

    TUniqueId mId;
    NModelDataMP1::TWhichModels mModels;
  };
  typedef rstl::growable_reserved_vector< STarget, 1 > TTargets;

  struct SVariableInfo {
    SVariableInfo(const NMaterialInstance::CVariableBindingKey& key, NCustomMaterial::EDataType type,
                  TTargets&& targets);

    NMaterialInstance::CVariableBindingKey mKey;
    uchar mType; // an NCustomMaterial::EDataType
    TTargets mTargets;
  };

  bool RebuildVariableInfo(CStateManager& mgr); // whether all linked objects have the variable

  void AddMaterialVariableDataToTargets(CStateManager& mgr, const NMaterialInstance::CVariableData& data);

  float RemapThroughPhaseSpline(float phase) const;

private:
  rstl::optional_object< SVariableInfo > mVariable;
};
CHECK_SIZEOF(CMaterialVariableDriverMP1GOC, 0xc0);
