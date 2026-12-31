#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/Components/Component.hpp"
#include "MetroidPrime/TGOCMemFunSignal.hpp"
#include "rstl/reserved_vector.hpp"
#include "types.h"

class CEntityGOC;
struct SLdrScreenCoverageTrigger;

class CScreenCoverageTriggerGOC : public CGameObjectComponent {
public:
  COMPONENT_CASTS(CScreenCoverageTriggerGOC);

  CScreenCoverageTriggerGOC(SGOComponentInfo& info);
  ~CScreenCoverageTriggerGOC() override;
  EGOComponentType GetComponentType() const override;
  EComponentInterfaceType GetInterfaceType() const override;
  void AreaEntitiesLoaded(CStateManager& mgr) override;
  void AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) override;
  void OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) override;

  void OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg);

  void Think(CStateManager& mgr, float dt);
  void TransformChanged(const CEntityGOC& entity);
  void UpdateCachedVertexData();
  bool ContainsPoint(const CVector3f& point) const;
  // The part of the screen around it, from -1 to 1.
  void CalculateScreenBounds(CVector3f& min, CVector3f& max, const CStateManager& mgr) const;
  const SLdrScreenCoverageTrigger& GetScriptData() const;

private:
  TGOCSlotHandleMemFun< CGameObjectComponent, CStateManager&, const float > mThinkSlot;
  // Nothing in the class connects it.
  TGOCSlotHandleMemFun< CGameObjectComponent, const CEntityGOC& > mTransformChangedSlot;
  rstl::reserved_vector< CVector3f, 8 > mCorners;
  float mRadius; // of a ball around the corners
  bool mCovered; // the names of the fields are guesses
};
CHECK_SIZEOF(CScreenCoverageTriggerGOC, 0x140);
