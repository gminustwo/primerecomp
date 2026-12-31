#include "MetroidPrime/Components/CUIButtonGOC.hpp"

#include "Kyoto/Math/CAABox.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrUIButton.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderTexture.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Shape = {0xcd322625};
static const ELdrUIBoundingType skFromLinked = ELdrUIBoundingType(1);
static const ELdrUIBoundingType skRectangle = ELdrUIBoundingType(2);
static const ELdrUIBoundingType skCircle = ELdrUIBoundingType(3);

COMPONENT_CASTS_SOURCE(CUIButtonGOC, 0x13daaac)

COMPONENT_TYPE_SOURCE(CUIButtonGOC, 0x13daaac)

COMPONENT_INTERFACE_SOURCE(CUIButtonGOC, 0x13daaac)

void CUIButtonGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CUIButtonGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
}

void CUIButtonGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CUIButtonGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

CUIButtonGOC::CUIButtonGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CUIButtonGOC::Think)
, mRectangle(CRectangle::BuildFromScriptData(Properties< SLdrUIButton >().x8_))
, mCircle(CCircle::BuildFromScriptData(Properties< SLdrUIButton >().x18_))
, mBounds(CAABox2f::BuildInvertedBox()) {}

CUIButtonGOC::~CUIButtonGOC() {}

void CUIButtonGOC::Think(CStateManager& mgr, float dt) { UpdateBoundingShape(mgr); }

void CUIButtonGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  if (Properties< SLdrUIButton >().mUIBoundingType != skFromLinked) {
    return;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  rstl::vector< TUniqueId > linked;
  FindLinkedObjects(objects, skSL_Shape, linked);
  mShapeIds.reserve(linked.capacity());
  for (const TUniqueId& id : linked) {
    const CGameObjectComponent* const component = objects.GetComponentById(id);
    const CEntityGOC* const entity = component != nullptr ? component->EntityGOC() : nullptr;
    if (entity == nullptr) {
      continue;
    }
    // A text pane, or else something with a texture.
    TUniqueId shapeId = entity->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0x47f1169b));
    if (shapeId == kInvalidUniqueId) {
      shapeId = entity->GetFirstComponentByInterfaceType(objects, EComponentInterfaceType(0xdf31ec16));
    }
    if (shapeId != kInvalidUniqueId) {
      mShapeIds.push_back(shapeId);
    }
  }
}

bool CUIButtonGOC::IsTouching(const CVector2f& position) {
  switch (int(Properties< SLdrUIButton >().mUIBoundingType)) {
  case skFromLinked:
  case skRectangle:
    return mBounds.Intersects(position);
  case skCircle: {
    const CVector3f& center = EntityGOC()->Placement().mTranslation;
    const float x = position.GetX() - center.GetX();
    const float y = position.GetY() - center.GetY();
    return x * x + y * y <= AsReal(mCircle->GetData().xc_);
  }
  default:
    return false;
  }
}

CTextPaneGOC* CUIButtonGOC::TextPane(CStateManager& mgr, TUniqueId id) const {
  CTextPaneGOC* const pane = CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
  return pane != nullptr && pane->IsReallyActive() ? pane : nullptr;
}

CRenderTexture* CUIButtonGOC::RenderTexture(CStateManager& mgr, TUniqueId id) const {
  CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(id));
  if (render != nullptr && render->RenderMethod() != nullptr && render->IsReallyActive()) {
    return render->RenderMethod()->AsRenderTexture();
  }
  return nullptr;
}

void CUIButtonGOC::UpdateBoundingShape(CStateManager& mgr) {
  switch (int(Properties< SLdrUIButton >().mUIBoundingType)) {
  case skFromLinked: {
    mBounds = CAABox2f::BuildInvertedBox();
    CAABox bounds;
    for (const TUniqueId& id : mShapeIds) {
      if (CTextPaneGOC* const pane = TextPane(mgr, id)) {
        pane->GetBounds(bounds);
      } else if (CRenderTexture* const texture = RenderTexture(mgr, id)) {
        texture->GetBounds(bounds);
      }
      const CVector3f& min = bounds.GetMinPoint();
      const CVector3f& max = bounds.GetMaxPoint();
      mBounds = CAABox2f(rstl::min_val(min.GetX(), mBounds.GetMinPoint().GetX()),
                         rstl::min_val(min.GetY(), mBounds.GetMinPoint().GetY()),
                         rstl::max_val(max.GetX(), mBounds.GetMaxPoint().GetX()),
                         rstl::max_val(max.GetY(), mBounds.GetMaxPoint().GetY()));
    }
    break;
  }
  case skRectangle: {
    const SLdrRectangle& size = mRectangle->GetData();
    const float halfWidth = size.xc_ * 0.5f;
    const float halfHeight = size.x8_ * 0.5f;
    const CVector3f& center = EntityGOC()->Placement().mTranslation;
    mBounds = CAABox2f(center.GetX() - halfWidth, center.GetY() - halfHeight, halfWidth + center.GetX(),
                       halfHeight + center.GetY());
    break;
  }
  default:
    break;
  }
}

COMPONENT_CONSTRUCT(CUIButtonGOC)
COMPONENT_SIZE(CUIButtonGOC)
