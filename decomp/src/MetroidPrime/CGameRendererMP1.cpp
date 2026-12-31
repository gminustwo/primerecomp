#include "MetroidPrime/CGameRendererMP1.hpp"

#include "Kyoto/Alloc/CMemory.hpp"
#include "Kyoto/Graphics/CRenderJobMsg.hpp"
#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "Kyoto/Graphics/CSceneProxy.hpp"
#include "Kyoto/Math/CAABox.hpp"
#include "Kyoto/Math/CAABoxOptional.hpp"
#include "Kyoto/Math/CPlane.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CParticleGen.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/CDisplayManager.hpp"
#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CGameAreaManager.hpp"
#include "MetroidPrime/CGameAuxRenderJob.hpp"
#include "MetroidPrime/CGameDrawState.hpp"
#include "MetroidPrime/CGameGraphics.hpp"
#include "MetroidPrime/CGameRenderBucketsMP1.hpp"
#include "MetroidPrime/CGameRenderCommandState.hpp"
#include "MetroidPrime/CGameRenderJobMP1.hpp"
#include "MetroidPrime/CGuiRenderCommandState.hpp"
#include "MetroidPrime/CHUDIOWin.hpp"
#include "MetroidPrime/CHUDIOWinMP1.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/Cameras/CGameCameraFilter.hpp"
#include "MetroidPrime/Cameras/CGameCameraLetterbox.hpp"
#include "MetroidPrime/NGameAuxRenderJob.hpp"
#include "MetroidPrime/NParticleUtilsMP1.hpp"
#include "MetroidPrime/Player/CMorphBallMP1.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/SCallbackContextData.hpp"
#include "MetroidPrime/Weapons/CGameProjectileMP1.hpp"
#include "rstl/ncrc_ptr.hpp"

CGameRendererMP1::CGameRendererMP1()
: mCallback(nullptr)
, mCallbackContext(nullptr)
, mCameraToWorld(CTransform4f::skIdentity)
, mViewPlane(CUnitVector3f(0.f, 0.f, 1.f), 0.f)
, mBuckets(NEW CGameRenderBucketsMP1())
, mPvsMode(0) {}

CGameRendererMP1::~CGameRendererMP1() {}

void CGameRendererMP1::Initialize() {
  {
    const rstl::ncrc_ptr< IRenderJobBuilder > builder =
        rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CGameRenderJobMP1 > >();
    mGameJob.reset(NEW CRenderJobProxy(builder));
  }
  {
    const rstl::ncrc_ptr< IRenderJobBuilder > builder =
        rstl::make_ncrc_ptr< CTemplatedRenderJobBuilder< CGameAuxRenderJob > >();
    mAuxJob.reset(NEW CRenderJobProxy(builder));
  }
}

void CGameRendererMP1::Shutdown() {
  mGameJob.reset();
  mAuxJob.reset();
}

void CGameRendererMP1::SetClearScreenColor(bool clear) {
  if (mGameJob.get() != nullptr) {
    CGameRenderJob::TClearFlags flags = CGameRenderJob::skDefaultClearFlags;
    flags.Set(kCT_Color, clear);
    mGameJob->SendMsg(CGameRenderJob::MakeChangeDefaultClearFlagsMsg(flags));
  }
}

void CGameRendererMP1::SetFxaaQuality(NFXAA::EQuality quality) {
  if (mGameJob.get() != nullptr) {
    mGameJob->SendMsg(CGameRenderJob::MakeSetFxaaParamsMsg(quality));
  }
}

void CGameRendererMP1::SetZoneAndRoomGroupIds(uchar zone, uchar room) {
  if (mGameJob.get() != nullptr) {
    mGameJob->SendMsg(CGameRenderJob::MakeCurrentGroupIdMsg(zone, room));
  }
}

void CGameRendererMP1::RenderScene(CStateManager& mgr, const CGameDrawState& state,
                                   rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mPvsMode == 0) {
    mGameJob->SendMsg(CGameRenderJob::MakeChangeRenderGroupPassMsg(CGameRenderJob::ERenderGroupPass(0)));
    mGameJob->Execute(scene);
    if (gpGameGraphics->GetX10()) {
      mGameJob->SendMsg(CGameRenderJob::MakeRenderFxaaMsg());
    }
    gpGameGraphics->SetX10(true);
  }
  if (const CHUDIOWinMP1* const hud = static_cast< CHUDIOWinMP1* >(CHUDIOWin::Instance())) {
    hud->SetupCopyUISceneLightingMsg(mGameJob);
  }
  mGameJob->SendMsg(CGameRenderJob::MakeChangeRenderGroupPassMsg(CGameRenderJob::ERenderGroupPass(2)));
  mGameJob->Execute(scene);
  mgr.DisplayManager()->CameraFilter()->Render();
  mgr.DisplayManager()->CameraLetterBox()->Render();
  if (state.GetHardwareMode() == 0) {
    mAuxJob->SendMsg(NGameAuxRenderJob::build_exec_task_msg(NGameAuxRenderJob::build_copy_content_to_main_task()));
  }
}

void CGameRendererMP1::SetRenderCommandStates(const rstl::ncrc_ptr< CGameRenderCommandState >& state,
                                              const rstl::ncrc_ptr< CGuiRenderCommandState >& guiState) {
  if (mGameJob.get() != nullptr) {
    mGameJob->SendMsg(CGameRenderJobMP1::MakeSetCommandStateMsg(state, guiState));
  }
}

void CGameRendererMP1::SetCameraToWorldTransform(const CTransform4f& xf) {
  mCameraToWorld = xf;
  const CVector3f column = xf.GetColumn(2);
  const CUnitVector3f forward(column.GetX(), column.GetY(), column.GetZ());
  mViewPlane = CPlane(forward, CVector3f::Dot(forward, xf.GetTranslation()));
}

void CGameRendererMP1::SetDrawableCallback(TDrawableCallback callback, const void* context) {
  mCallback = callback;
  mCallbackContext = context;
}

void CGameRendererMP1::AddDrawable(const void* drawable, const CVector3f& pos, const CAABox& box, float bias,
                                   NSceneRenderSort::ESortType sort, int type, EDrawableSorting sorting) {
  if (mCallback == nullptr) {
    return;
  }
  if (sorting == kDS_UnsortedCallback) {
    mCallback(drawable, mCallbackContext, type);
  } else {
    mBuckets->Insert(pos, box, EDrawableType(type + kDT_Actor), drawable, mViewPlane, bias, sort);
  }
}

void CGameRendererMP1::AddParticleGen(const CParticleGen& gen, float bias) {
  const CAABoxOptional& bounds = gen.GetRenderBounds();
  if (bounds.valid()) {
    const CVector3f closest = (*bounds).ClosestPointAlongVector(mViewPlane.GetNormal());
    const float sortBias = gen.GetDescription()->GetSortBias() + bias;
    mBuckets->Insert(closest, *bounds, kDT_Particle, &gen, mViewPlane, sortBias,
                     NSceneRenderSort::ESortType(gen.GetDescription()->GetWaterSortMode()));
  }
}

void CGameRendererMP1::AddParticleGenExplicit(const CParticleGen& gen, const CVector3f& pos, const CAABox& box,
                                              float bias) {
  const float sortBias = gen.GetDescription()->GetSortBias() + bias;
  mBuckets->Insert(pos, box, kDT_Particle, &gen, mViewPlane, sortBias,
                   NSceneRenderSort::ESortType(gen.GetDescription()->GetWaterSortMode()));
}

void CGameRendererMP1::AddPlaneObject(const void* drawable, const CAABox& box, const CPlane& plane, int type) {
  static const CVector3f skOptimalPlane(0.f, 1.f, 0.f);

  const float closeDist = mViewPlane.GetHeight(box.ClosestPointAlongVector(mViewPlane.GetNormal()));
  const float farDist = mViewPlane.GetHeight(box.FurthestPointAlongVector(mViewPlane.GetNormal()));
  if (closeDist < 0.f && farDist < 0.f) {
    return;
  }
  const bool optimal = plane.GetNormal() == skOptimalPlane;
  const bool viewInFront = optimal ? mCameraToWorld.GetTranslation().GetY() >= plane.GetConstant()
                                   : plane.GetHeight(mCameraToWorld.GetTranslation()) >= 0.f;
  mBuckets->InsertPlaneObject(closeDist, farDist, box, viewInFront, plane, optimal, EDrawableType(type + kDT_Actor),
                              drawable);
}

void CGameRendererMP1::AddProjectile(const CGameProjectileMP1& projectile) {
  const CAABoxOptional bounds = projectile.GetProjectile().GetBounds();
  if (bounds.valid()) {
    mBuckets->Insert((*bounds).ClosestPointAlongVector(mViewPlane.GetNormal()), *bounds, kDT_Projectile, &projectile,
                     mViewPlane, 0.f, NSceneRenderSort::kST_Unsorted);
  }
}

void CGameRendererMP1::DrawSortedGeometry(const CStateManager& mgr, CGameRenderCommandState& state, uint, uint) {
  mBuckets->Sort();
  mBuckets->RenderItems(mgr, state, BucketRenderCallback, this);
  mBuckets->Clear();
}

void CGameRendererMP1::BucketRenderCallback(EDrawableType type, const void* drawable, SCallbackContextData* context) {
  if (type == kDT_Invalid) {
    return;
  }
  switch (type) {
  case kDT_Particle:
    if (drawable != nullptr) {
      NParticleUtilsMP1::render_particle(*context->mStateManager, *context->mState,
                                         *const_cast< CParticleGen* >(static_cast< const CParticleGen* >(drawable)),
                                         1.f);
    }
    break;
  case kDT_Projectile:
    if (drawable != nullptr) {
      static_cast< const CGameProjectileMP1* >(drawable)->GetProjectile().RenderParticles(*context->mStateManager);
    }
    break;
  default: {
    const CGameRendererMP1& renderer = *static_cast< const CGameRendererMP1* >(context->mContext);
    if (renderer.mCallback != nullptr) {
      renderer.mCallback(drawable, renderer.mCallbackContext, type - kDT_Actor);
    }
    break;
  }
  }
}
