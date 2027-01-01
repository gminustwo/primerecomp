#include "MetroidPrime/Components/CHealthDisplayGOC.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CHealthDisplaySourceGOC.hpp"
#include "MetroidPrime/Components/CTextPaneGOC.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrHealthDisplay.hpp"

// The names are guesses.
static const NScriptMsg::EScriptLink skSL_Source = {0x3dec617f};
static const NScriptMsg::EScriptLink skSL_TextPane = {0x81eb2259};
static const EComponentInterfaceType skSourceInterface = EComponentInterfaceType(0xad67f77f);
static const EComponentInterfaceType skTextPaneInterface = EComponentInterfaceType(0x47f1169b);

enum { kHDM_AfterChange = 0, kHDM_OnRequest = 2 };

COMPONENT_CASTS_SOURCE(CHealthDisplayGOC, 0x7e394ff2)

COMPONENT_TYPE_SOURCE(CHealthDisplayGOC, 0x7e394ff2)

COMPONENT_INTERFACE_SOURCE(CHealthDisplayGOC, 0x7e394ff2)

void CHealthDisplayGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
  switch (msg.GetAction().mValue) {
  case 0x2022b6b7:
    OnAction_HideDisplay(mgr, msg);
    break;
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
  case 0x58d21b9e:
    OnAction_ShowDisplay(mgr, msg);
    break;
  case 0xf59c832a:
    OnAction_HealthChanged(mgr, msg);
    break;
  }
}

void CHealthDisplayGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
}

CHealthDisplayGOC::CHealthDisplayGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CHealthDisplayGOC::Think)
, mMaxHealth(0)
, mHealth(0)
, mHealthPercentage(1.f)
, mSource(kInvalidUniqueId)
, mTextPane(kInvalidUniqueId)
, mTime(0.f)
, mChangeTime(0.f)
, x9c_(0.f)
, mShowTime(0.f)
, mOldHealthPercentage(1.f)
, mShown(false) {}

CHealthDisplayGOC::~CHealthDisplayGOC() {}

void CHealthDisplayGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  rstl::vector< TUniqueId > ids;
  FindLinkedComponents(mgr.GetObjectManager(), skSL_Source, skSourceInterface, ids);
  if (!ids.empty()) {
    if (CHealthDisplaySourceGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(ids[0]))) {
      mSource = ids[0];
    }
    ids.clear();
    FindLinkedComponents(mgr.GetObjectManager(), skSL_TextPane, skTextPaneInterface, ids);
    if (!ids.empty() && CTextPaneGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(ids[0]))) {
      mTextPane = ids[0];
    }
    mGeometry.reset(CStreamedGeometrySceneNodeProxy::Build(
        EntityGOC()->GetArea()->GetSceneProxy(), "CHealthDisplay_StreamedGeoProxy", ScaledTransformOf(*EntityGOC()),
        true, CStreamedGeometrySceneNodeProxy::kDS_Sort1));
  }
}

void CHealthDisplayGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.SetActive(IsReallyActive());
  if (IsReallyActive()) {
    UpdateText(mgr);
  }
}

void CHealthDisplayGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mGeometry.reset();
  mThinkSlot.Disconnect();
}

void CHealthDisplayGOC::OnAction_ShowDisplay(CStateManager& mgr, const CScriptMsg& msg) {
  if (int(Properties< SLdrHealthDisplay >().mHealthDisplayMode) == kHDM_OnRequest) {
    mShown = true;
    mShowTime = mTime;
  }
}

void CHealthDisplayGOC::OnAction_HideDisplay(CStateManager& mgr, const CScriptMsg& msg) {
  const SLdrHealthDisplay& properties = Properties< SLdrHealthDisplay >();
  if (int(properties.mHealthDisplayMode) == kHDM_OnRequest) {
    mShown = false;
    if (mTime - mChangeTime < properties.xbc_) {
      mChangeTime = mTime - properties.xbc_;
    }
  }
}

void CHealthDisplayGOC::OnAction_HealthChanged(CStateManager& mgr, const CScriptMsg& msg) {
  if (!IsReallyActive()) {
    return;
  }
  const bool wasShown = ShouldDisplay();
  const float oldPercentage = mHealthPercentage;
  if (const CHealthDisplaySourceGOC* const source =
          CHealthDisplaySourceGOC::CastToConstPtr(mgr.GetObjectManager().GetComponentById(mSource))) {
    mMaxHealth = source->GetMaxHealth();
    mHealth = source->GetHealth();
    mHealthPercentage = source->GetHealthPercentage();
  }
  const float sinceChange = mTime - mChangeTime;
  mChangeTime = mTime;
  if (sinceChange >= Properties< SLdrHealthDisplay >().xc0_) {
    x9c_ = mTime;
    mOldHealthPercentage = oldPercentage;
  }
  if (!wasShown && ShouldDisplay()) {
    mShowTime = mTime;
  }
  UpdateText(mgr);
}

void CHealthDisplayGOC::Think(CStateManager& mgr, float dt) {
  mTime += dt;
  if (CTextPaneGOC* const text = CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTextPane))) {
    const CColor4f& color = text->GetTextColor();
    text->SetColorEffect(IRenderMethod::kCE_Effect3, CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), 0.f));
  }
}

void CHealthDisplayGOC::UpdateText(CStateManager& mgr) {
  if (CTextPaneGOC* const text = CTextPaneGOC::CastToPtr(mgr.ObjectManager().ComponentById(mTextPane))) {
    text->SetText(mgr, CStringExtras::SPrintf("%u / %u", mHealth, mMaxHealth));
  }
}

bool CHealthDisplayGOC::ShouldDisplay() const {
  if (!IsReallyActive()) {
    return false;
  }
  switch (int(Properties< SLdrHealthDisplay >().mHealthDisplayMode)) {
  case kHDM_AfterChange:
    return mTime - mChangeTime < GetTotalDisplayTime();
  case kHDM_OnRequest:
    return mShown;
  default:
    return true;
  }
}

float CHealthDisplayGOC::GetTotalDisplayTime() const {
  const SLdrHealthDisplay& properties = Properties< SLdrHealthDisplay >();
  return properties.xbc_ + properties.x50_.GetMaxTime();
}

void CHealthDisplayGOC::BuildHealthBarGeometry(rstl::reserved_vector< SVertexColorPair, 18 >& vertices, float height,
                                               const CColor4f& color, float edgeBrightness, float fraction, float z) {
  const CColor4f edge = CColor4f::Modulate(color, CColor4f(edgeBrightness, edgeBrightness, edgeBrightness, 1.f));
  const float left = 2.f - 2.f * fraction + -1.f;

  vertices.push_back(SVertexColorPair(CVector3f(left, 1.f, z), edge));
  vertices.push_back(SVertexColorPair(CVector3f(left, height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(1.f, 1.f, z), edge));
  vertices.push_back(SVertexColorPair(CVector3f(left, height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(1.f, height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(1.f, 1.f, z), edge));

  vertices.push_back(SVertexColorPair(CVector3f(left, height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(left, -height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(1.f, height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(left, -height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(1.f, -height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(1.f, height, z), color));

  vertices.push_back(SVertexColorPair(CVector3f(left, -height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(left, -1.f, z), edge));
  vertices.push_back(SVertexColorPair(CVector3f(1.f, -height, z), color));
  vertices.push_back(SVertexColorPair(CVector3f(left, -1.f, z), edge));
  vertices.push_back(SVertexColorPair(CVector3f(1.f, -1.f, z), edge));
  vertices.push_back(SVertexColorPair(CVector3f(1.f, -height, z), color));
}

COMPONENT_CONSTRUCT(CHealthDisplayGOC)
COMPONENT_SIZE(CHealthDisplayGOC)
