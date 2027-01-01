#include "MetroidPrime/Cameras/CGameCameraLetterbox.hpp"

#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "MetroidPrime/CHUDRenderJob.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Components/CCameraLetterBoxGOC.hpp"

CGameCameraLetterbox::CGameCameraLetterbox()
: mOwnerId(kInvalidUniqueId)
, mFrom(0.f)
, mTo(0.f)
, mHeight(0.f)
, mColor(0.f, 0.f, 0.f, 1.f)
, mTime(0.f)
, mDuration(0.f)
, mRenderJob(rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CHUDRenderJob > >()) {}

CGameCameraLetterbox::~CGameCameraLetterbox() {}

void CGameCameraLetterbox::Set(CStateManager& mgr, TUniqueId owner, float percent, const CColor4f& color,
                               float time) {
  mOwnerId = owner;
  mFrom = mHeight;
  mTo = percent / 100.f * 2.f;
  mColor = color;
  mTime = 0.f;
  mDuration = time;
  if (time == 0.f) {
    mHeight = mTo;
    SignalInterpolationFinished(mgr);
  }
}

void CGameCameraLetterbox::SignalInterpolationFinished(CStateManager& mgr) {
  CCameraLetterBoxGOC* const owner = CCameraLetterBoxGOC::CastToPtr(mgr.ObjectManager().ComponentById(mOwnerId));
  if (owner != nullptr && owner->IsReallyActive()) {
    owner->QueueScriptMsgs(mHeight > 0.f ? CCameraLetterBoxGOC::GetFullyEnabledEvent()
                                         : CCameraLetterBoxGOC::GetFullyDisabledEvent(),
                           mgr);
  }
  mOwnerId = kInvalidUniqueId;
}

void CGameCameraLetterbox::Update(CStateManager& mgr, float dt) {
  if (mTime != mDuration) {
    const float time = mTime + dt;
    mTime = time < mDuration ? time : mDuration;
    mHeight = mFrom + mTime / mDuration * (mTo - mFrom);
    if (mTime == mDuration) {
      SignalInterpolationFinished(mgr);
    }
  }
}

void CGameCameraLetterbox::Render() {
  if (!(__builtin_fabsf(mHeight) < 0.00001f)) {
    const SBlendModeState blend(mColor.GetAlpha() >= 1.f ? kBM_Opaque : kBM_Alpha);
    NHUDRenderJob::add_task(mRenderJob, NHUDRenderJob::make_draw_solid_rect_task(
                                            CAABox2f(-1.f, -1.f, 1.f, mHeight - 1.f), mColor, blend));
    NHUDRenderJob::add_task(mRenderJob, NHUDRenderJob::make_draw_solid_rect_task(
                                            CAABox2f(-1.f, 1.f - mHeight, 1.f, 1.f), mColor, blend));
    mRenderJob.Execute(rstl::ncrc_ptr< CSceneProxy >());
  }
}
