#include "MetroidPrime/Components/CAnimatedSpriteGOC.hpp"

#include "Kyoto/Math/FastReciprocal.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CScriptMsg.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCounterGOC.hpp"
#include "MetroidPrime/Components/CInventoryItemGOC.hpp"
#include "MetroidPrime/Components/CRenderGOC.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAnimatedSprite.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIntActionPayload.hpp"
#include "MetroidPrime/Typedefs/RenderMethod/CRenderTexture.hpp"
#include "MetroidPrime/Components/ComponentHelpers.hpp"

// The names are guesses.
enum { kST_InventoryItem = 1, kST_Counter }; // ELdrAnimatedSpriteSourceType

static const NScriptMsg::EScriptLink skSL_Render = {0x56338ab5};
static const NScriptMsg::EScriptLink skSL_Source = {0xc2fb7162};
static const NScriptMsg::EScriptAction skSetFrame = {0x7396f550};
static const EComponentInterfaceType skInventoryItemInterface = EComponentInterfaceType(0xf34edd1f);
static const EComponentInterfaceType skCounterInterface = EComponentInterfaceType(0xa7db53c1);

COMPONENT_CASTS_SOURCE(CAnimatedSpriteGOC, 0xd8726471)

CAnimatedSpriteGOC::CAnimatedSpriteGOC(SGOComponentInfo& info)
: CGameObjectComponent(info)
, mThinkSlot(*this, &CAnimatedSpriteGOC::Think)
, mRender(kInvalidUniqueId)
, mFrame(Properties< SLdrAnimatedSprite >().x30_)
, mFrameCount(Properties< SLdrAnimatedSprite >().x8_.size())
, mFrameTime(0.f)
, mTimeLeft(0.f)
, mAutoAnimate(Properties< SLdrAnimatedSprite >().x3c_)
, mSource(kInvalidUniqueId) {}

CAnimatedSpriteGOC::~CAnimatedSpriteGOC() {}

COMPONENT_TYPE_SOURCE(CAnimatedSpriteGOC, 0xd8726471)

COMPONENT_INTERFACE_SOURCE(CAnimatedSpriteGOC, 0xd8726471)

void CAnimatedSpriteGOC::AcceptScriptMsg(CStateManager& mgr, const CScriptMsg& msg) {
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
  case 0x7396f550:
    OnAction_SetFrame(mgr, msg, PayloadOf< SLdrIntActionPayload >(msg));
    break;
  case 0x7ac922ba:
    OnAction_StartAnimating(mgr, msg);
    break;
  case 0x9f9c508f:
    OnAction_StopAnimating(mgr, msg);
    break;
  case 0xb08f1d06:
    OnAction_UpdateFromSource(mgr, msg);
    break;
  }
}

void CAnimatedSpriteGOC::ConnectAreaFunctorsInternal(CStateManager& mgr) {
  EntityGOC()->GetArea()->Think().Connect(mThinkSlot);
  mThinkSlot.SetActive(IsReallyActive());
}

void CAnimatedSpriteGOC::OnAction_Delete(CStateManager& mgr, const CScriptMsg& msg) {
  mThinkSlot.Disconnect();
}

void CAnimatedSpriteGOC::EntityLoaded(CStateManager& mgr, const SEntityLoadedInfo& info) {
  CGameObjectComponent::EntityLoaded(mgr, info);
  mRender = FindLinkedObject(mgr.GetObjectManager(), skSL_Render);
  InitializeFromScriptData(mgr);
}

void CAnimatedSpriteGOC::InitializeFromScriptData(CStateManager& mgr) {
  const SLdrAnimatedSprite& properties = Properties< SLdrAnimatedSprite >();
  mFrameTime = FastReciprocalF(properties.x34_);
  SetAutoAnimate(properties.x3c_);
  mFrameCount = properties.x8_.size();
}

void CAnimatedSpriteGOC::AreaEntitiesLoaded(CStateManager& mgr) {
  CGameObjectComponent::AreaEntitiesLoaded(mgr);
  switch (Properties< SLdrAnimatedSprite >().mAnimatedSpriteSourceType) {
  case kST_InventoryItem:
    mSource = FindLinkedComponent(mgr.GetObjectManager(), skSL_Source, skInventoryItemInterface);
    break;
  case kST_Counter:
    mSource = FindLinkedComponent(mgr.GetObjectManager(), skSL_Source, skCounterInterface);
    break;
  }
  if (mSource != kInvalidUniqueId) {
    UpdateFromSource(mgr);
  }
}

void CAnimatedSpriteGOC::OnActivationStateChange(CStateManager& mgr, const CScriptMsg& msg) {
  if (mThinkSlot.GetSignal() != nullptr) {
    const bool active = IsReallyActive();
    mThinkSlot.SetActive(active);
    if (active && Properties< SLdrAnimatedSprite >().x3e_ && mSource != kInvalidUniqueId) {
      UpdateFromSource(mgr);
    }
  }
}

void CAnimatedSpriteGOC::Think(CStateManager& mgr, float dt) {
  if (mAutoAnimate) {
    mTimeLeft -= dt;
    if (mTimeLeft <= 0.f) {
      ModifyAndWrapCurrentFrame(1);
      mTimeLeft += mFrameTime;
    }
  } else if (Properties< SLdrAnimatedSprite >().x3d_) {
    UpdateFromSource(mgr);
  }
  CRenderGOC* const render = CRenderGOC::CastToPtr(mgr.ObjectManager().ComponentById(mRender));
  if (render != nullptr && render->RenderMethod() != nullptr) {
    CRenderTexture* const texture = render->RenderMethod()->AsRenderTexture();
    if (texture != nullptr && mFrame >= 0 && mFrame < mFrameCount) {
      texture->SetOverrideTexture(Properties< SLdrAnimatedSprite >().x8_[mFrame], mgr, *render);
    }
  }
}

// The frame that the inventory item or the counter stands at.
void CAnimatedSpriteGOC::UpdateFromSource(CStateManager& mgr) {
  int frame = mFrame;
  switch (Properties< SLdrAnimatedSprite >().mAnimatedSpriteSourceType) {
  case kST_Counter: {
    const CCounterGOC* const counter = CCounterGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSource));
    if (counter == nullptr) {
      return;
    }
    frame = counter->GetValue();
    break;
  }
  case kST_InventoryItem: {
    const CInventoryItemGOC* const item = CInventoryItemGOC::CastToPtr(mgr.ObjectManager().ComponentById(mSource));
    if (item == nullptr) {
      return;
    }
    frame = item->GetCurrentInventoryCount(mgr);
    break;
  }
  }
  SetToFrame(frame);
}

void CAnimatedSpriteGOC::SetToFrame(int frame) {
  if (frame >= 0 && frame < mFrameCount) {
    mFrame = frame;
  }
}

void CAnimatedSpriteGOC::SetAutoAnimate(bool animate) {
  mAutoAnimate = animate;
  if (animate) {
    mFrame = 0;
    mTimeLeft = mFrameTime;
  }
}

void CAnimatedSpriteGOC::ModifyAndWrapCurrentFrame(int change) {
  if (mFrameCount > 0) {
    mFrame += change;
    if (mFrame >= mFrameCount) {
      mFrame %= mFrameCount;
    } else {
      while (mFrame < 0) {
        mFrame += mFrameCount;
      }
    }
  }
}

void CAnimatedSpriteGOC::QueueSetFrameAction(TUniqueId sender, int frame) {
  SLdrIntActionPayload payload;
  payload.x8_ = frame;
  QueueScriptMsg(CScriptMsg::Create(skSetFrame, sender, GetUniqueId(),
                                    AsPayload(NewPayload(payload)), NScriptMsg::skNoEvent));
}

void CAnimatedSpriteGOC::OnAction_SetFrame(CStateManager& mgr, const CScriptMsg& msg,
                                           const SLdrIntActionPayload& payload) {
  SetToFrame(payload.x8_);
}

void CAnimatedSpriteGOC::OnAction_StartAnimating(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetAutoAnimate(true);
  }
}

void CAnimatedSpriteGOC::OnAction_StopAnimating(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    SetAutoAnimate(false);
  }
}

void CAnimatedSpriteGOC::OnAction_UpdateFromSource(CStateManager& mgr, const CScriptMsg& msg) {
  if (IsReallyActive()) {
    UpdateFromSource(mgr);
  }
}

COMPONENT_CONSTRUCT(CAnimatedSpriteGOC)
COMPONENT_SIZE(CAnimatedSpriteGOC)
