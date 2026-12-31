#include "MetroidPrime/Cameras/CGameCameraFilter.hpp"

#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "MetroidPrime/CHUDRenderJob.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCameraFilterGOC.hpp"

using namespace NCameraFilter;

static const CColor4f kBlack(0.f, 0.f, 0.f, 1.f); // the names are guesses
static const CColor4f kWhite(1.f, 1.f, 1.f, 1.f);

CGameCameraFilter::CGameCameraFilter()
: mType(kFT_None)
, mNextType(kFT_None)
, mFrom(kBlack)
, mTo(kBlack)
, mColor(kBlack)
, mTime(0.f)
, mDuration(0.f)
, mOwnerId(kInvalidUniqueId)
, mTexture(CObjectTag::Invalid())
, mRenderJob(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CHUDRenderJob > >()) {}

CGameCameraFilter::~CGameCameraFilter() {}

void CGameCameraFilter::Set(CStateManager& mgr, TUniqueId owner, EFilterType type, const CObjectTag& texture,
                            const CColor4f& color, float time) {
  if (mType == kFT_None && type == kFT_None) {
    return;
  }
  if (IsInstantType(type) || !(time > 0.f) || IsInstantType(mType)) {
    SetInstant(mgr, owner, type, texture, color);
  } else if (mType == kFT_None) {
    mType = type;
    mNextType = type;
    mTime = 0.f;
    mDuration = time;
    mOwnerId = owner;
    mTexture = texture;
    SetFromNoFilter(type, color);
  } else if (type == kFT_None) {
    mNextType = kFT_None;
    mTime = 0.f;
    mDuration = time;
    mOwnerId = owner;
    SetToNoFilter(mType);
  } else {
    SetInstant(mgr, owner, type, texture, color);
  }
}

bool CGameCameraFilter::IsInstantType(EFilterType type) const { return type == kFT_Min; }

void CGameCameraFilter::SetFromNoFilter(EFilterType type, const CColor4f& color) {
  switch (type) {
  case kFT_Add:
  case kFT_Max:
    mFrom = kBlack;
    mTo = color;
    mColor = mFrom;
    break;
  case kFT_Multiply:
    mFrom = kWhite;
    mTo = color;
    mColor = mFrom;
    break;
  case kFT_Blend:
    mFrom = CColor4f(color.GetRed(), color.GetGreen(), color.GetBlue(), 0.f);
    mTo = color;
    mColor = mFrom;
    break;
  case kFT_Min:
    mFrom = kWhite;
    mTo = kWhite;
    mColor = kWhite;
    break;
  default:
    break;
  }
}

void CGameCameraFilter::SetToNoFilter(EFilterType type) {
  switch (type) {
  case kFT_Add:
  case kFT_Max:
    mFrom = mColor;
    mTo = kBlack;
    break;
  case kFT_Multiply:
    mFrom = mColor;
    mTo = kWhite;
    break;
  case kFT_Blend:
    mFrom = mColor;
    mTo = CColor4f(0.f, 0.f, 0.f, 0.f);
    break;
  case kFT_Min:
    mFrom = kBlack;
    mTo = kBlack;
    mColor = kBlack;
    break;
  default:
    break;
  }
}

void CGameCameraFilter::SetInstant(CStateManager& mgr, TUniqueId owner, EFilterType type, const CObjectTag& texture,
                                   const CColor4f& color) {
  mType = type;
  mNextType = type;
  mTime = 0.f;
  mDuration = 0.f;
  mOwnerId = owner;
  SetFromNoFilter(type, color);
  mColor = mTo;
  mTexture = texture;
  SignalInterpolationFinished(mgr);
}

void CGameCameraFilter::Update(CStateManager& mgr, float dt) {
  if (mTime != mDuration) {
    const float time = mTime + dt;
    mTime = time < mDuration ? time : mDuration;
    mColor = CColor4f::Lerp(mFrom, mTo, mTime / mDuration);
    if (mTime == mDuration) {
      mType = mNextType;
      SignalInterpolationFinished(mgr);
      if (mType == kFT_None && mTexture.GetId() != CObjectId::Invalid()) {
        NHUDRenderJob::add_task(mRenderJob, NHUDRenderJob::make_remove_texture_task(mTexture));
        mRenderJob.Execute(rstl::ncrc_ptr< CSceneProxy >());
        mTexture = CObjectTag::Invalid();
      }
    }
  }
}

void CGameCameraFilter::SignalInterpolationFinished(CStateManager& mgr) {
  CCameraFilterGOC* const owner = CCameraFilterGOC::CastToPtr(mgr.ObjectManager().ComponentById(mOwnerId));
  if (owner != nullptr && owner->IsReallyActive()) {
    owner->QueueScriptMsgs(mType != kFT_None ? CCameraFilterGOC::GetFullyEnabledEvent()
                                             : CCameraFilterGOC::GetFullyDisabledEvent(),
                           mgr);
  }
  mOwnerId = kInvalidUniqueId;
}

void CGameCameraFilter::Render() {
  switch (mType) {
  case kFT_Add:
    RenderColorPassWithBlend(SBlendModeState(kBM_Add));
    break;
  case kFT_Max:
    RenderColorPassWithBlend(SBlendModeState(kBE_Equation4, kBF_One, kBF_One, kBE_Add, kBF_One, kBF_Zero, kWhite));
    break;
  case kFT_Multiply:
    RenderColorPassWithBlend(
        SBlendModeState(kBE_Add, kBF_Zero, kBF_SourceColor, kBE_Add, kBF_One, kBF_Zero, mColor));
    break;
  case kFT_Blend:
    RenderColorPassWithBlend(SBlendModeState(kBM_Alpha));
    break;
  case kFT_Min:
    RenderColorPassWithBlend(SBlendModeState(kBE_Equation3, kBF_One, kBF_One, kBE_Add, kBF_One, kBF_Zero, kWhite));
    break;
  default:
    break;
  }
}

void CGameCameraFilter::RenderColorPassWithBlend(const SBlendModeState& blend) {
  if (mTexture.GetId() == CObjectId::Invalid()) {
    NHUDRenderJob::add_task(mRenderJob, NHUDRenderJob::make_draw_solid_rect_task(CAABox2f(-1.f, -1.f, 1.f, 1.f),
                                                                                 mColor, blend));
  } else {
    NHUDRenderJob::add_task(mRenderJob, NHUDRenderJob::make_resolve_texture_task(gpResourceStore, mTexture));
    NHUDRenderJob::add_task(
        mRenderJob,
        NHUDRenderJob::make_draw_textured_quad_task(
            mTexture, CVector2f::skZeroVector, CVector2f(2.f, 2.f), rstl::optional_object< CRelAngle >(),
            rstl::optional_object< CAABox2f >(), mColor, blend));
  }
  mRenderJob.Execute(rstl::ncrc_ptr< CSceneProxy >());
}
