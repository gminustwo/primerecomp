#include "GuiSys/CGuiWidget.hpp"

#include "GuiSys/CGuiFrame.hpp"
#include "Kyoto/Basics/COsContext.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "Kyoto/Streams/COutputStream.hpp"

static const rstl::reserved_vector< uint, 32 > skNoMeshIndexes;

void CGuiWidget::Initialize(const CGuiFrame* frame) {}

void CGuiWidget::ProcessControllerInput(const NGuiUtils::SWidgetInput& input) {}

void CGuiWidget::Touch(IObjectStore& store, const IFactory& factory, const CObjectId& id,
                       const rstl::ncrc_ptr< CSceneProxy >& scene,
                       const rstl::ncrc_ptr< rstl::vector< CObjectId, rstl::rmemory_allocator > >& ids) {}

void CGuiWidget::ReleaseSceneNodeProxies() {}

bool CGuiWidget::AddWorkerWidget(CGuiWidget* worker) { return false; }

CGuiWidget::EGuiRenderGroup CGuiWidget::GetRenderGroup() const { return kRG_None; }

void CGuiWidget::OnToggleActive() {}

void CGuiWidget::OnToggleVisible() {}

CGuiWidget* CGuiWidget::Create(CInputStream& in, CGuiFrame* frame) {
  return NEW CGuiWidget(in, frame);
}

void CGuiWidget::PutTo(COutputStream& out, int selfId, int parentId, int workerId, rstl::string name,
                       bool visible, bool active, bool cullFaces, CColor4f color,
                       EGuiModelDrawFlags drawFlags, ELanguageRequirement language, CTransform4f xf) {
  out.WriteInt32(selfId);
  out.WriteInt32(parentId);
  out.WriteInt32(workerId);
  name.PutTo(out);
  out.WriteBool(visible);
  out.WriteBool(active);
  out.WriteBool(cullFaces);
  color.PutTo(out);
  out.WriteInt32(drawFlags);
  out.WriteInt32(language);
  xf.PutTo(out);
}

inline bool CGuiWidget::IsForLanguage(ELanguageRequirement requirement) {
  const COsContext::ELanguage language = COsContext::GetLanguage();
  switch (requirement) {
  case kLR_European:
    return language >= COsContext::kLA_English && language <= COsContext::kLA_Dutch;
  case kLR_Japanese:
    return language == COsContext::kLA_Japanese;
  case kLR_ChineseKorean:
    return language >= COsContext::kLA_SimplifiedChinese && language <= COsContext::kLA_Korean;
  default:
    return true;
  }
}

CGuiWidget::CGuiWidget()
: mSelfId(0)
, mParentId(-1)
, mWorkerId(-1)
, mName("ROOT_WIDGET")
, mIsVisible(false)
, mIsActive(false)
, mCullFaces(false)
, mColor(1.f, 1.f, 1.f, 1.f)
, mDrawFlags(kGMDF_Alpha)
, mLanguage(kLR_None)
, mIdleXf(CTransform4f::skIdentity)
, mColor2(mColor)
, mIsEnabled(true)
, mDepthGreater(false)
, mDepthTest(true)
, mDepthWrite(false)
, mWritesDepth(false)
, mColorContributes(false)
, mForLanguage(IsForLanguage(mLanguage)) {
  RecalcColorContribution();
}

void CGuiWidget::RecalcColorContribution() {
  mWritesDepth = mDrawFlags == kGMDF_Shadeless || mDrawFlags == kGMDF_Opaque || mDepthWrite;
  mColorContributes = mWritesDepth;
  if (mColorContributes) {
    return;
  }
  switch (mDrawFlags) {
  case kGMDF_Alpha:
    mColorContributes = !(__builtin_fabsf(mColor2.GetAlpha()) < 1e-5f);
    break;
  case kGMDF_Additive:
  case kGMDF_AlphaAdditiveOverdraw:
    mColorContributes = !(__builtin_fabsf(mColor2.GetAlpha()) < 1e-5f) &&
                        !(__builtin_fabsf(mColor2.GetRed() * mColor2.GetRed() +
                                          mColor2.GetGreen() * mColor2.GetGreen() +
                                          mColor2.GetBlue() * mColor2.GetBlue()) < 1e-5f);
    break;
  default:
    break;
  }
}

CGuiWidget::CGuiWidget(CInputStream& in, CGuiFrame* frame)
: mSelfId(in.ReadInt32())
, mParentId(in.ReadInt32())
, mWorkerId(in.ReadInt32())
, mName(in)
, mIsVisible(in.ReadBool())
, mIsActive(in.ReadBool())
, mCullFaces(in.ReadBool())
, mColor(in)
, mDrawFlags(static_cast< EGuiModelDrawFlags >(in.ReadInt32()))
, mLanguage(static_cast< ELanguageRequirement >(in.ReadInt32()))
, mIdleXf(in)
, mColor2(mColor)
, mIsEnabled(true)
, mDepthGreater(false)
, mDepthTest(true)
, mDepthWrite(false)
, mWritesDepth(false)
, mColorContributes(false)
, mForLanguage(IsForLanguage(mLanguage)) {
  SetO2PTransform(mIdleXf);
  CGuiWidget* parent = frame->FindWidget(mParentId);
  if (mWorkerId != -1 && !parent->AddWorkerWidget(this)) {
    mWorkerId = -1;
  }
  RecalcColorContribution();
  parent->AddChildWidget(this, false, true);
}

void CGuiWidget::AddChildWidget(CGuiWidget* widget, bool makeWorldLocal, bool atEnd) {
  AddChildObject(widget, makeWorldLocal, atEnd);
}

CGuiWidget::~CGuiWidget() {}

void CGuiWidget::Update(float dt) {
  if (ChildObject() != nullptr) {
    ChildObject()->Update(dt);
  }
  if (NextSibling() != nullptr) {
    NextSibling()->Update(dt);
  }
}

void CGuiWidget::InitializeRecursive(const CGuiFrame* frame) {
  Initialize(frame);
  if (ChildWidget() != nullptr) {
    ChildWidget()->InitializeRecursive(frame);
  }
  if (NextWidget() != nullptr) {
    NextWidget()->InitializeRecursive(frame);
  }
}

CGuiWidget* CGuiWidget::FindWidget(int id) {
  if (mSelfId == id) {
    return this;
  }
  if (ChildWidget() != nullptr) {
    CGuiWidget* found = ChildWidget()->FindWidget(id);
    if (found != nullptr) {
      return found;
    }
  }
  if (NextWidget() != nullptr) {
    CGuiWidget* found = NextWidget()->FindWidget(id);
    if (found != nullptr) {
      return found;
    }
  }
  return nullptr;
}

CGuiWidget* CGuiWidget::FindWidget(const rstl::string& name) {
  if (mForLanguage) {
    bool found;
    if (mLanguage == kLR_Japanese) {
      found = mName == name + "_JP";
    } else if (mLanguage == kLR_ChineseKorean) {
      found = mName == name + "_CK";
    } else {
      found = mName == name;
    }
    if (found) {
      return this;
    }
  }
  if (ChildWidget() != nullptr) {
    CGuiWidget* found = ChildWidget()->FindWidget(name);
    if (found != nullptr) {
      return found;
    }
  }
  if (NextWidget() != nullptr) {
    CGuiWidget* found = NextWidget()->FindWidget(name);
    if (found != nullptr) {
      return found;
    }
  }
  return nullptr;
}

void CGuiWidget::SetColor(const CColor4f& color) {
  mColor = color;
  RecalcWidgetColor(NGuiUtils::kTM_Children);
}

void CGuiWidget::RecalcWidgetColor(NGuiUtils::ETraversalMode mode) {
  const CGuiWidget* parent = static_cast< const CGuiWidget* >(GetParent());
  if (parent != nullptr) {
    mColor2 = CColor4f::Modulate(mColor, parent->mColor2);
  } else {
    mColor2 = mColor;
  }
  switch (mode) {
  case NGuiUtils::kTM_ChildrenAndSiblings:
    if (NextWidget() != nullptr) {
      NextWidget()->RecalcWidgetColor(NGuiUtils::kTM_ChildrenAndSiblings);
    }
  case NGuiUtils::kTM_Children:
    if (ChildWidget() != nullptr) {
      ChildWidget()->RecalcWidgetColor(NGuiUtils::kTM_ChildrenAndSiblings);
    }
    break;
  case NGuiUtils::kTM_Single:
    break;
  }
  RecalcColorContribution();
}

const rstl::reserved_vector< uint, 32 >& CGuiWidget::GetMeshIndexes() const { return skNoMeshIndexes; }

void CGuiWidget::SetVisibility(bool visible, NGuiUtils::ETraversalMode mode) {
  switch (mode) {
  case NGuiUtils::kTM_ChildrenAndSiblings:
    if (ChildWidget() != nullptr) {
      ChildWidget()->SetVisibility(visible, NGuiUtils::kTM_ChildrenAndSiblings);
    }
    if (NextWidget() != nullptr) {
      NextWidget()->SetVisibility(visible, NGuiUtils::kTM_ChildrenAndSiblings);
    }
    break;
  case NGuiUtils::kTM_Children:
    if (ChildWidget() != nullptr) {
      ChildWidget()->SetVisibility(visible, NGuiUtils::kTM_ChildrenAndSiblings);
    }
    break;
  case NGuiUtils::kTM_Single:
    break;
  }
  SetIsVisible(visible);
}

void CGuiWidget::SetIsVisible(bool visible) {
  mIsVisible = visible;
  OnToggleVisible();
}

void CGuiWidget::SetIdlePosition(const CVector3f& pos, bool reapply) {
  mIdleXf.SetTranslation(pos);
  if (reapply) {
    ReapplyXform();
  }
}

void CGuiWidget::ReapplyXform() {
  RotateReset();
  SetLocalPosition(CVector3f::skZeroVector);
  MultiplyO2P(mIdleXf);
}

CVector3f CGuiWidget::GetIdlePosition() const { return mIdleXf.GetColumn(3); }

CVector3f CGuiWidget::GetCurrentPosition() const { return GetWorldTransform().GetColumn(3); }

void CGuiWidget::Translate(const CVector3f& offset, bool reapply) {
  mIdleXf.AddTranslation(offset);
  if (reapply) {
    ReapplyXform();
  }
}

void CGuiWidget::Scale(const CVector3f& scale, bool reapply) {
  mIdleXf = mIdleXf * CTransform4f(scale.GetX(), 0.f, 0.f, 0.f, 0.f, scale.GetY(), 0.f, 0.f, 0.f, 0.f,
                                   scale.GetZ(), 0.f);
  if (reapply) {
    ReapplyXform();
  }
}

bool CGuiWidget::GetIsVisible() const { return mIsVisible; }

bool CGuiWidget::GetIsActive() const { return mIsActive; }

void CGuiWidget::SetIsActive(bool active) {
  if (mIsActive != active) {
    mIsActive = active;
    OnToggleActive();
  }
}

void CGuiWidget::SetIsEnabled(bool enabled) { mIsEnabled = enabled; }

bool CGuiWidget::GetIsEnabled() const { return mIsEnabled; }

bool CGuiWidget::ShouldDraw(bool transparent) const {
  return mIsVisible && mColorContributes && IsTransformValid() && (transparent || mWritesDepth);
}

CGuiWidget::EWidgetType CGuiWidget::GetWidgetType() const { return kWT_Widget; }

void CGuiWidget::Draw(const CGuiFrame& frame, CGuiRenderCommandState& state,
                      const CGuiWidgetDrawParms& parms) const {}
