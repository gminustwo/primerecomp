#include "MetroidPrime/Components/CAABoxMagnetGOC.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAABoxMagnet.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderTexture.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/IRenderMethod.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skTexture = {0xe35f670};
static const NScriptMsg::EScriptLink skTextPane = {0xfcb36701};

COMPONENT_CASTS_SOURCE(CAABoxMagnetGOC, 0xd09fbbe7)

CAABoxMagnetGOC::CAABoxMagnetGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAABoxMagnetGOC::Think)
, mTextureId(kInvalidUniqueId)
, mTextPaneId(kInvalidUniqueId) {}

CAABoxMagnetGOC::~CAABoxMagnetGOC() {}

COMPONENT_TYPE_SOURCE(CAABoxMagnetGOC, 0xd09fbbe7)

COMPONENT_INTERFACE_SOURCE(CAABoxMagnetGOC, 0xd09fbbe7)

void CAABoxMagnetGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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

void CAABoxMagnetGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CAABoxMagnetGOC::Think(CStateManager& mgr, float dt) { UpdateObjects(mgr); }

void CAABoxMagnetGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive() && HasValidLinks(mgr));
}

bool CAABoxMagnetGOC::HasValidLinks(CStateManager& mgr) const {
  return TextPane(mgr) != nullptr && RenderTexture(mgr) != nullptr;
}

void CAABoxMagnetGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  mTextureId = FindLinkedComponent(mgr.ObjectManager(), skTexture, EComponentInterfaceType(0xdf31ec16));
  mTextPaneId = FindLinkedComponent(mgr.ObjectManager(), skTextPane, EComponentInterfaceType(0x47f1169b));
}

void CAABoxMagnetGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive() && HasValidLinks(mgr));
}

void CAABoxMagnetGOC::UpdateObjects(CStateManager& mgr) {
  CRenderTexture* const texture = RenderTexture(mgr);
  CTextPaneGOC* const textPane = TextPane(mgr);
  if (texture == nullptr || textPane == nullptr) {
    return;
  }
  CAABox textureBounds;
  CAABox textPaneBounds;
  if (!texture->GetBounds(textureBounds) || !textPane->GetBounds(textPaneBounds)) {
    return;
  }
  if (textPaneBounds == mTextPaneBounds && textureBounds == mTextureBounds) {
    return;
  }
  mTextureBounds = textureBounds;
  mTextPaneBounds = textPaneBounds;
  CVector3f position = mTextPaneBounds.GetCenterPoint();
  const CVector3f& normal = CAABox::GetFaceNormal(Properties< SLdrAABoxMagnet >().mAABoxFace);
  switch (int(Properties< SLdrAABoxMagnet >().mAABoxFace)) {
  case CAABox::kBF_Front:
  case CAABox::kBF_Back:
    position += normal * -0.5f * ((mTextureBounds.GetMaxPoint().GetZ() - mTextureBounds.GetMinPoint().GetZ()) +
                 (mTextPaneBounds.GetMaxPoint().GetZ() - mTextPaneBounds.GetMinPoint().GetZ()));
    break;
  case CAABox::kBF_Right:
  case CAABox::kBF_Left:
    position += normal * -0.5f * (Properties< SLdrAABoxMagnet >().xc_ ? -1.f : 1.f) *
                ((mTextureBounds.GetMaxPoint().GetX() - mTextureBounds.GetMinPoint().GetX()) +
                 (mTextPaneBounds.GetMaxPoint().GetX() - mTextPaneBounds.GetMinPoint().GetX()));
    break;
  case CAABox::kBF_Top:
  case CAABox::kBF_Bottom:
    position += normal * -0.5f * ((mTextureBounds.GetMaxPoint().GetY() - mTextureBounds.GetMinPoint().GetY()) +
                 (mTextPaneBounds.GetMaxPoint().GetY() - mTextPaneBounds.GetMinPoint().GetY()));
    break;
  default:
    return;
  }
  EntityGOC()->SetTranslation(position);
}

CTextPaneGOC* CAABoxMagnetGOC::TextPane(CStateManager& mgr) const {
  return CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTextPaneId));
}

CRenderTexture* CAABoxMagnetGOC::RenderTexture(CStateManager& mgr) const {
  if (CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTextureId))) {
    if (IRenderMethod* const method = render->RenderMethod()) {
      return method->AsRenderTexture();
    }
  }
  return nullptr;
}

COMPONENT_CONSTRUCT(CAABoxMagnetGOC)
COMPONENT_SIZE(CAABoxMagnetGOC)
