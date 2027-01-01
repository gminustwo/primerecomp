#include "MetroidPrime/Components/CTextPaneGOC.hpp"

#include "Kyoto/Basics/CStringExtras.hpp"
#include "Kyoto/CResourceFactory.hpp"
#include "Kyoto/Graphics/CTextSceneNodeProxy.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCounterGOC.hpp"
#include "MetroidPrime/Components/CEnvironmentVarQueryGOC.hpp"
#include "MetroidPrime/Components/CInventoryItemGOC.hpp"
#include "MetroidPrime/Components/CRealNumberGOC.hpp"
#include "MetroidPrime/Components/CUIListViewGOC.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"
#include "MetroidPrime/Components/ITimerGOC.hpp"
#include "MetroidPrime/Components/SceneNodeHelpers.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/NGOCUtils.hpp"
#include "MetroidPrime/NRenderGOC.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "MetroidPrime/ScriptLoader/SLdrStringActionPayload.hpp"
#include "MetroidPrime/NUITextPaneGOC.hpp"
#include "MetroidPrime/ScriptLoader/SLdrTextPane.hpp"

static const NScriptMsg::EScriptAction skSA_SetText = {0x9e91cd67};
static const NScriptMsg::EScriptEvent skSE_CharacterShown = {0xa09541ca}; // the names are guesses
static const NScriptMsg::EScriptEvent skSE_AllShown = {0x48c7a2da};
static const EComponentInterfaceType skTimerInterface = EComponentInterfaceType(0x862d63f4);
static const NScriptMsg::EScriptLink skSourceLinks[5] = {
    {0xad267dfe}, {0x1787f659}, {0x0f401195}, {0x2e33b723}, {0x9a842041}};
// By NUITextPaneGOC::ETextPaneSourceType.
static const EComponentInterfaceType skSourceInterfaces[15] = {
    EComponentInterfaceType(0x42414444), EComponentInterfaceType(0xf34edd1f), EComponentInterfaceType(0xa7db53c1),
    EComponentInterfaceType(0x5445f685), EComponentInterfaceType(0x5445f685), EComponentInterfaceType(0x5445f685),
    EComponentInterfaceType(0x4c183ebb), EComponentInterfaceType(0x862d63f4), EComponentInterfaceType(0x862d63f4),
    EComponentInterfaceType(0x862d63f4), EComponentInterfaceType(0x862d63f4), EComponentInterfaceType(0x862d63f4),
    EComponentInterfaceType(0x862d63f4), EComponentInterfaceType(0x862d63f4), EComponentInterfaceType(0xd855b36e)};

COMPONENT_CASTS_SOURCE(CTextPaneGOC, 0x38acaaf1)

COMPONENT_TYPE_SOURCE(CTextPaneGOC, 0x38acaaf1)

void CTextPaneGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x9e91cd67:
    OnAction_SetText(mgr, msg, PayloadOf< SLdrStringActionPayload >(msg));
    break;
  case 0xa1f829a3:
    OnAction_UpdateFromSource(mgr, msg);
    break;
  case 0xc86ceadb:
    OnAction_RestartTypeWriteEffect(mgr, msg);
    break;
  }
}

void CTextPaneGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mPane = rstl::ncrc_ptr< CTextPane >();
  mThinkSlot.Disconnect();
  mUpdateRenderStateSlot.Disconnect();
}

void CTextPaneGOC::OnAction_SetText(CStateManager& mgr, const CScriptMsg& msg, const SLdrStringActionPayload& payload) {
  SetText(mgr, payload.x8_);
}

void CTextPaneGOC::OnAction_RestartTypeWriteEffect(CStateManager& mgr, const CScriptMsg& msg) {
  mAge = 0.f;
  mNumShown = 0;
  mAllShown = false;
  UpdateThinkHandle(IsReallyActive());
}

void CTextPaneGOC::OnAction_UpdateFromSource(CStateManager& mgr, const CScriptMsg& msg) { UpdateFromAllSources(mgr); }

CTextPaneGOC::CTextPaneGOC(SGOComponentInfo& info)
: ITextPaneGOC(info)
, mThinkSlot(*this, &CTextPaneGOC::Think)
, mUpdateRenderStateSlot(*this, &CTextPaneGOC::UpdateRenderState)
, mText(Properties< SLdrTextPane >().x8_)
, mDiffuseColor(1.f, 1.f, 1.f, 1.f)
, mHasBounds(false)
, mSources(5, kInvalidUniqueId)
, mAge(0.f)
, mNumShown(0)
, mAllShown(false) {}

void CTextPaneGOC::Think(CStateManager& mgr, float dt) {
  if (Properties< SLdrTextPane >().x119_) {
    UpdateFromAllSources(mgr);
  }
  if (Properties< SLdrTextPane >().x118_) {
    const int count = mPane->SceneNodePtr()->GetNumCharacters();
    if (count < 1) {
      return;
    }
    mAge += dt;
    const int shown = int(mAge * Properties< SLdrTextPane >().xf8_) + 1;
    if (shown != mNumShown) {
      QueueScriptMsgs(skSE_CharacterShown, mgr);
      mNumShown = shown;
    }
    if (mAge >= float(count) / Properties< SLdrTextPane >().xf8_ + Properties< SLdrTextPane >().xf4_) {
      mAllShown = true;
      QueueScriptMsgs(skSE_AllShown, mgr);
      UpdateThinkHandle(IsReallyActive());
    }
  }
}

void CTextPaneGOC::UpdateRenderState(const CStateManager& mgr) {
  if (HasNode()) {
    mPane->SceneNodePtr()->SetActive(IsReallyActive());
    mPane->SceneNodePtr()->SetTransform(ScaledTransformOf(*EntityGOC()));
    if (Properties< SLdrTextPane >().x118_) {
      mPane->SceneNodePtr()->SetAge(mAge);
    }
  }
}

CTextPaneGOC::~CTextPaneGOC() {}

void CTextPaneGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  if (IsReallyActive()) {
    RebuildFromScriptData(mgr);
  }
}

[[gnu::weak]] void CTextPaneGOC::RebuildFromScriptData(const CStateManager& mgr) {
  const CEntityGOC& entity = *EntityGOC();
  const SLdrTextPane& properties = Properties< SLdrTextPane >();
  CVector2f extents = CVector2f::skZeroVector;
  if (properties.x10e_ && properties.xe8_ > 0.f && properties.xec_ > 0.f) {
    extents = CVector2f(properties.xe8_, properties.xec_);
  }
  NRenderText::SFontColors colors(properties.x30_, properties.x50_);
  colors.mFontBottom = properties.x40_;
  colors.mOutlineBottom = properties.x60_;
  colors.mShadow = properties.x70_;
  const int horizontal = int(properties.mTextPaneJustHorz);
  const int vertical = int(properties.mTextPaneJustVert);
  NRenderText::TTextOptions options;
  options.Set(NRenderText::kTO_Bold, properties.x10c_);
  options.Set(NRenderText::kTO_Italic, properties.x10d_);
  options.Set(NRenderText::kTO_AlignLeft, horizontal == 0);
  options.Set(NRenderText::kTO_AlignCenter, horizontal == 1);
  options.Set(NRenderText::kTO_AlignRight, horizontal == 2);
  options.Set(NRenderText::ETextOptions(5), vertical == 0);
  options.Set(NRenderText::kTO_AlignTop, vertical == 1);
  options.Set(NRenderText::kTO_AlignMiddle, vertical == 2);
  options.Set(NRenderText::kTO_AlignBottom, vertical == 3);
  options.Set(NRenderText::kTO_Gradient, properties.x10f_);
  options.Set(NRenderText::kTO_Outline, properties.x110_);
  options.Set(NRenderText::kTO_Outline11, properties.x111_);
  options.Set(NRenderText::kTO_OutlineGradient, properties.x112_);
  options.Set(NRenderText::kTO_Shadow, properties.x113_);
  options.Set(NRenderText::kTO_Additive, properties.x115_);
  options.Set(NRenderText::kTO_BlendMode9, properties.x116_);
  options.Set(NRenderText::kTO_PixelPerfect, true);
  options.Set(NRenderText::kTO_SnapToPixels, properties.x117_);
  options.Set(NRenderText::kTO_FaceCamera, properties.x114_);
  options.Set(NRenderText::kTO_TypeWrite, properties.x118_);

  const SLdrTextPane& data = Properties< SLdrTextPane >();
  mPane = rstl::make_ncrc_ptr< CTextPane >(
      GetText(), data.x20_, entity.GetAreaAssetId(), data.xfc_, extents, colors, data.xf0_, data.x80_, data.xf4_, data.xf8_,
      options, ScaledTransformOf(entity), *gpResourceStore,
      NGOCUtils::get_render_scene(mgr, *this, static_cast< NRenderGOC::ERenderTargetScene >(data.mRenderTargetScene)),
      NControlMapper::GetCommandImageVector(mgr.GetFinalInput()));
  mPane->SetActive(IsReallyActive());
  if (mPane->SceneNodePtr().get() != nullptr) {
    mPane->SceneNodePtr()->SetDiffuseColor(mDiffuseColor);
  }
}

void CTextPaneGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  const bool active = IsReallyActive();
  EntityGOC()->GetArea()->RenderState().Connect(mUpdateRenderStateSlot);
  mUpdateRenderStateSlot.SetActive(active);
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(false);
}

void CTextPaneGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  for (int i = 0; i < 5; ++i) {
    mSources[i] = GetSourceId(mgr, i);
  }
  if (HaveValidSource()) {
    UpdateFromAllSources(mgr);
  }
  UpdateThinkHandle(IsReallyActive());
}

TUniqueId CTextPaneGOC::GetSourceId(const CStateManager& mgr, int source) const {
  if (uint(source) < 5) {
    const int type = int(Properties< SLdrTextPane >().x90_[source]);
    if (type != NUITextPaneGOC::kTPST_None) {
      return FindLinkedComponent(mgr.GetObjectManager(), skSourceLinks[source], skSourceInterfaces[type]);
    }
  }
  return kInvalidUniqueId;
}

bool CTextPaneGOC::HaveValidSource() const {
  return mSources[0] != kInvalidUniqueId || mSources[1] != kInvalidUniqueId || mSources[2] != kInvalidUniqueId ||
         mSources[3] != kInvalidUniqueId || mSources[4] != kInvalidUniqueId;
}

void CTextPaneGOC::UpdateFromAllSources(CStateManager& mgr) {
  TParams params;
  GetParamFromSource(mgr, 0, params);
  GetParamFromSource(mgr, 1, params);
  GetParamFromSource(mgr, 2, params);
  GetParamFromSource(mgr, 3, params);
  GetParamFromSource(mgr, 4, params);
  SetText(mgr, Properties< SLdrTextPane >().x8_, params);
}

void CTextPaneGOC::UpdateThinkHandle(bool active) {
  bool think = false;
  if (active) {
    const SLdrTextPane& properties = Properties< SLdrTextPane >();
    if (properties.x119_ && HaveValidSource()) {
      think = true;
    } else if (properties.x118_) {
      think = !mAllShown;
    }
  }
  mThinkSlot.SetActive(think);
}

void CTextPaneGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  const bool active = IsReallyActive();
  if (active) {
    if (HaveValidSource()) {
      UpdateFromAllSources(mgr);
    } else if (!HasNode()) {
      RebuildFromScriptData(mgr);
    }
  }
  if (HasNode()) {
    mPane->SetActive(active);
  }
  UpdateThinkHandle(active);
  mUpdateRenderStateSlot.SetActive(active);
}

void CTextPaneGOC::SetText(CStateManager& mgr, const rstl::string& text) { SetText(mgr, text, TParams()); }

void CTextPaneGOC::SetColorEffect(IRenderMethod::EColorEffect effect, const CColor4f& color) {
  mDiffuseColor = color;
  if (HasNode()) {
    mPane->SceneNodePtr()->SetDiffuseColor(mDiffuseColor);
  }
}

bool CTextPaneGOC::GetBounds(CAABox& bounds) {
  if (!HasNode()) {
    return false;
  }
  if (mPane->SceneNodePtr()->GetBoundsIfChanged(mBounds)) {
    mHasBounds = true;
  } else if (!mHasBounds) {
    return false;
  }
  bounds = mBounds.GetTransformedAABox(ScaledTransformOf(*EntityGOC()));
  return true;
}

// The game has it inline in the functions that call it.
[[gnu::always_inline]] void CTextPaneGOC::SetText(CStateManager& mgr, const rstl::string& text, const TParams& params) {
  mText.clear();
  mText = text;
  mParams = params;
  mAge = 0.f;
  mNumShown = 0;
  mAllShown = false;
  RebuildFromScriptData(mgr);
}

rstl::u16string CTextPaneGOC::GetText() const { return GetText(mText); }

rstl::u16string CTextPaneGOC::GetText(const rstl::string& text) const {
  if (text.empty()) {
    return CStringExtras::ConvertToU16String(text);
  }
  rstl::u16string found;
  CMessageTableManager::Instance()->GetString(text.data(), mParams, CMessageTableManager::kADS_No, found);
  return found;
}

NScriptMsg::EScriptAction CTextPaneGOC::GetSetTextAction() { return skSA_SetText; }

void CTextPaneGOC::GetParamFromSource(const CStateManager& mgr, int source, TParams& params) const {
  if (uint(source) > 4) {
    return;
  }
  const TUniqueId id = mSources[source];
  if (id == kInvalidUniqueId) {
    return;
  }
  const CStateManagerObject& objects = mgr.GetObjectManager();
  const int type = int(Properties< SLdrTextPane >().x90_[source]);
  CMessageTableManager::STextParam param;
  int value = 0;
  switch (type) {
  case NUITextPaneGOC::kTPST_InventoryItem: {
    const CInventoryItemGOC* const item = CInventoryItemGOC::CastToConstPtr(objects.GetComponentById(id));
    if (item == nullptr) {
      return;
    }
    value = item->GetCurrentInventoryCount(mgr);
    break;
  }
  case NUITextPaneGOC::kTPST_Counter: {
    const CCounterGOC* const counter = CCounterGOC::CastToConstPtr(objects.GetComponentById(id));
    if (counter == nullptr) {
      return;
    }
    value = counter->GetValue();
    break;
  }
  case NUITextPaneGOC::kTPST_ListText:
  case NUITextPaneGOC::kTPST_ListValue:
  case NUITextPaneGOC::kTPST_ListSize: {
    const CUIListViewGOC* const list = CUIListViewGOC::CastToConstPtr(objects.GetComponentById(id));
    if (list == nullptr) {
      return;
    }
    if (type == NUITextPaneGOC::kTPST_ListText) {
      param.mText = GetText(list->GetCurrentString());
      params.push_back(param);
      return;
    }
    value = type == NUITextPaneGOC::kTPST_ListSize ? list->GetNumItems() : list->GetCurrentValue();
    break;
  }
  case NUITextPaneGOC::kTPST_EnvironmentVar: {
    const CEnvironmentVarQueryGOC* const query = CEnvironmentVarQueryGOC::CastToConstPtr(objects.GetComponentById(id));
    if (query == nullptr) {
      return;
    }
    const rstl::optional_object< int > found = query->GetEnvironmentVarValue(mgr);
    if (!found.valid()) {
      return;
    }
    value = *found;
    break;
  }
  case NUITextPaneGOC::kTPST_TimerMilliseconds:
  case NUITextPaneGOC::kTPST_TimerTotalSeconds:
  case NUITextPaneGOC::kTPST_TimerSeconds:
  case NUITextPaneGOC::kTPST_TimerTotalMilliseconds:
  case NUITextPaneGOC::kTPST_TimerMinutes:
  case NUITextPaneGOC::kTPST_TimerTotalMinutes:
  case NUITextPaneGOC::kTPST_TimerHours: {
    const CGameObjectComponent* const component = objects.GetComponentById(id);
    if (component == nullptr || component->GetInterfaceType() != skTimerInterface) {
      return;
    }
    const uint time = uint(CMath::CeilingF(static_cast< const ITimerGOC* >(component)->GetTime() * 1000.f));
    switch (type) {
    case NUITextPaneGOC::kTPST_TimerMilliseconds:
      value = int(time % 1000);
      break;
    case NUITextPaneGOC::kTPST_TimerTotalSeconds:
      value = int(time / 1000);
      break;
    case NUITextPaneGOC::kTPST_TimerSeconds:
      value = int(time / 1000 - time / 60000 * 60);
      break;
    case NUITextPaneGOC::kTPST_TimerTotalMilliseconds:
      value = int(time);
      break;
    case NUITextPaneGOC::kTPST_TimerMinutes:
      value = int(time / 60000 - time / 3600000 * 60);
      break;
    case NUITextPaneGOC::kTPST_TimerTotalMinutes:
      value = int(time / 60000);
      break;
    case NUITextPaneGOC::kTPST_TimerHours:
      value = int(time / 3600000);
      break;
    }
    break;
  }
  case NUITextPaneGOC::kTPST_RealNumber: {
    const CRealNumberGOC* const number = CRealNumberGOC::CastToConstPtr(objects.GetComponentById(id));
    if (number == nullptr) {
      return;
    }
    const CMessageTableManager::SReal real = {number->GetValue(), 0, 1, Properties< SLdrTextPane >().xb8_[source]};
    param.mReal = real;
    params.push_back(param);
    return;
  }
  default:
    return;
  }
  const CMessageTableManager::SInteger integer = {value, Properties< SLdrTextPane >().xb8_[source]};
  param.mNumber = integer;
  params.push_back(param);
}

COMPONENT_CONSTRUCT(CTextPaneGOC)
COMPONENT_SIZE(CTextPaneGOC)
