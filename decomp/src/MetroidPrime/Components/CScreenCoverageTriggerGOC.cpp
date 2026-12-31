#include "MetroidPrime/Components/CScreenCoverageTriggerGOC.hpp"

#include "Collision/COBBox.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CMatrix4f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrScreenCoverageTrigger.hpp"

static const NScriptMsg::EScriptEvent skCoveredEvent = {0xd5222551};
static const NScriptMsg::EScriptEvent skUncoveredEvent = {0xcfd7bcf9};

COMPONENT_CASTS_SOURCE(CScreenCoverageTriggerGOC, 0x12c9e761)

COMPONENT_TYPE_SOURCE(CScreenCoverageTriggerGOC, 0x12c9e761)

COMPONENT_INTERFACE_SOURCE(CScreenCoverageTriggerGOC, 0x12c9e761)

void CScreenCoverageTriggerGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

CScreenCoverageTriggerGOC::CScreenCoverageTriggerGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CScreenCoverageTriggerGOC::Think)
, mTransformChangedSlot(*this, &CScreenCoverageTriggerGOC::TransformChanged)
, mCovered(false) {
  mCorners.resize_uninitialized(8);
}

CScreenCoverageTriggerGOC::~CScreenCoverageTriggerGOC() {}

void CScreenCoverageTriggerGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  NGOCUtils::connect_think(*this, mThinkSlot);
  mThinkSlot.SetActive(IsActive());
  UpdateCachedVertexData();
}

void CScreenCoverageTriggerGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsActive();
  mThinkSlot.SetActive(active);
  if (active) {
    UpdateCachedVertexData();
  } else if (mCovered) {
    mCovered = false;
    QueueScriptMsgs(skUncoveredEvent, mgr);
  }
}

void CScreenCoverageTriggerGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Clear();
  mTransformChangedSlot.Clear();
}

void CScreenCoverageTriggerGOC::Think(CStateManager& mgr, float dt) {
  const CVector3f camera = mgr.DisplayManager()->GetCurrentCameraTransform(mgr).GetTranslation();
  float coverage = 0.f;
  if (ContainsPoint(camera)) {
    coverage = 1.f;
  } else {
    CVector3f min(CVector3f::kSI_Uninitialized);
    CVector3f max(CVector3f::kSI_Uninitialized);
    CalculateScreenBounds(min, max, mgr);
    if (min.GetX() < max.GetX() && min.GetY() < max.GetY()) {
      coverage = (max.GetX() - min.GetX()) * (max.GetY() - min.GetY()) / 4.f;
    }
  }
  if (mCovered && coverage < GetScriptData().xc_ / 100.f) {
    mCovered = false;
    QueueScriptMsgs(skUncoveredEvent, mgr);
  } else if (!mCovered && coverage >= GetScriptData().x8_ / 100.f) {
    mCovered = true;
    QueueScriptMsgs(skCoveredEvent, mgr);
  }
}

void CScreenCoverageTriggerGOC::TransformChanged(const CEntityGOC& entity) {
  if (IsActive()) {
    UpdateCachedVertexData();
  }
}

void CScreenCoverageTriggerGOC::UpdateCachedVertexData() {
  const CEntityGOC& entity = *EntityGOC();
  const CTransform4f xf = entity.GetTransform();
  const CVector3f half = entity.GetScale() / 2.f;
  mCorners[0] = xf * CVector3f(-half.GetX(), half.GetY(), -half.GetZ());
  mCorners[1] = xf * CVector3f(-half.GetX(), -half.GetY(), -half.GetZ());
  mCorners[2] = xf * CVector3f(half.GetX(), half.GetY(), -half.GetZ());
  mCorners[3] = xf * CVector3f(half.GetX(), -half.GetY(), -half.GetZ());
  mCorners[4] = xf * CVector3f(-half.GetX(), half.GetY(), half.GetZ());
  mCorners[5] = xf * CVector3f(-half.GetX(), -half.GetY(), half.GetZ());
  mCorners[6] = xf * CVector3f(half.GetX(), half.GetY(), half.GetZ());
  mCorners[7] = xf * CVector3f(half.GetX(), -half.GetY(), half.GetZ());

  CVector3f min = mCorners[0];
  CVector3f max = mCorners[0];
  for (uint i = 1; i < 8; ++i) {
    min = CVector3f::ByElementMin(min, mCorners[i]);
    max = CVector3f::ByElementMax(max, mCorners[i]);
  }
  mRadius = (max - min).Magnitude() / 2.f;
}

bool CScreenCoverageTriggerGOC::ContainsPoint(const CVector3f& point) const {
  const CTransform4f& xf = EntityGOC()->GetTransform();
  const CVector3f offset = point - xf.GetTranslation();
  if (offset.MagSquared() > mRadius * mRadius) {
    return false;
  }
  return COBBox(xf, EntityGOC()->GetAbsoluteScale() / 2.f).PointInside(point);
}

void CScreenCoverageTriggerGOC::CalculateScreenBounds(CVector3f& min, CVector3f& max, const CStateManager& mgr) const {
  const CDisplayManager* display = mgr.GetDisplayManager();
  const CMatrix4f projection = display->BuildProjectionMatrix(mgr);
  const CTransform4f& camera = display->GetCurrentCameraToWorldTransform(mgr);
  min = CVector3f(1.f, 1.f, 1.f);
  max = CVector3f(-1.f, -1.f, -1.f);
  for (const CVector3f& corner : mCorners) {
    const CVector3f point = NDisplayManager::convert_camera_relative_point_to_unclipped_normalized_space(
        camera.TransposeMultiply(corner), projection);
    if (point.GetZ() >= -1.f && point.GetZ() <= 1.f) {
      min = CVector3f::ByElementMin(min, point);
      max = CVector3f::ByElementMax(max, point);
    }
  }
  min.SetX(CMath::Clamp(-1.f, min.GetX(), 1.f));
  min.SetY(CMath::Clamp(-1.f, min.GetY(), 1.f));
  max.SetX(CMath::Clamp(-1.f, max.GetX(), 1.f));
  max.SetY(CMath::Clamp(-1.f, max.GetY(), 1.f));
}

const SLdrScreenCoverageTrigger& CScreenCoverageTriggerGOC::GetScriptData() const {
  return Properties< SLdrScreenCoverageTrigger >();
}

COMPONENT_CONSTRUCT(CScreenCoverageTriggerGOC)
COMPONENT_SIZE(CScreenCoverageTriggerGOC)
