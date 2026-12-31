#include "MetroidPrime/HUD/CReticleGrapple.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/CAreaGameLogicMP1.hpp"
#include "MetroidPrime/InvalidIds.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "MetroidPrime/Player/CPlayerStateMP1.hpp"
#include "MetroidPrime/ScriptObjects/CScriptGrapplePointMP1.hpp"
#include "MetroidPrime/TMP1ObjectIterator.hpp"
#include "MetroidPrime/Tweaks/CTweakTargetingMP1.hpp"
#include "rstl/algorithm.hpp"
#include "rstl/string.hpp"

using namespace NGuiReticlesMP1;

static const float kMinSelection = 1.1920929e-07f;

CReticleGrapple::SGrappleInstance::SGrappleInstance()
: mId(kInvalidUniqueId)
, mColor(1.0f, 1.0f, 1.0f, 1.0f)
, mPosition(CVector3f::skZeroVector)
, mScale(1.0f)
, mVisibility(1.0f)
, x28_(false) {}

CReticleGrapple::CReticleGrapple()
: CReticle(TFlags(1 << kF_Second),
           TReticleStates(1 << kRS_Combat | 1 << kRS_XRay | 1 << kRS_Thermal))
, mModel(gpResourceStore->GetObj("CMDL_Grapple"))
, mSelected(kInvalidUniqueId)
, mLastSelected(kInvalidUniqueId)
, mSelection(0.0f)
, mLastSelection(0.0f) {
  mModel.mFlags = CModelFlagsMPT::AlphaBlended(gpTweakTargeting->mReticule.x1dc_)
                      .DepthCompareUpdate(false, false)
                      .CullModeOff();
}

CReticleGrapple::~CReticleGrapple() {}

void CReticleGrapple::Touch(IObjectStore& store, const CObjectId& area,
                            const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (mModel.mProxy.get() == nullptr) {
    mModel.InitializeProxy(store, area, scene, rstl::string_l("ReticleGrapple").data());
  }
}

void CReticleGrapple::Update(float dt, const CStateManager& mgr, SUpdateData& data) {
  const CStateManagerGameLogicMP1& logic = GameLogicMP1(mgr);
  const bool shouldRender = logic.GetPlayerState()->HasPowerUp(CPlayerStateMP1::kIT_GrappleBeam) &&
                            mModel.IsValid() && ValidReticleState(data.mState);
  ResetGrappleInstances();
  if (shouldRender) {
    if (data.mIsNextGrappleTarget) {
      if (data.mNextOrbitTarget != mSelected) {
        const float selection = data.mOrbitTarget == mLastSelected
                                    ? CMath::NeonMax(mLastSelection, kMinSelection)
                                    : kMinSelection;
        mLastSelected = mSelected;
        mLastSelection = mSelection;
        mSelection = selection;
        mSelected = data.mNextOrbitTarget;
      }
    } else if (mSelected != kInvalidUniqueId) {
      mLastSelected = mSelected;
      mLastSelection = mSelection;
      mSelection = 0.0f;
      mSelected = kInvalidUniqueId;
    }

    const float step = dt * 2.0f;
    if (mSelection > 0.0f) {
      mSelection = CMath::NeonMin(mSelection + step, 1.0f);
    }
    if (mLastSelection > 0.0f) {
      const float selection = mLastSelection - step;
      if (selection <= 0.0f) {
        mLastSelected = kInvalidUniqueId;
      }
      mLastSelection = CMath::NeonMax(selection, 0.0f);
    }

    const CPlayerMP1* player = logic.GetPlayer();
    for (TMP1ObjectIterator< TGrapplePointMP1List > it(
             logic.GetGameObjectSmallList(kGOL_GrapplePoint));
         const IMP1EntityBaseGOC* object = it.Next();) {
      const CScriptGrapplePointMP1& point =
          static_cast< const CScriptGrapplePointMP1& >(*object->GetEntityMP1());
      if (!point.GetActive()) {
        continue;
      }
      const TAreaId area = point.GetAreaId();
      if (area != kInvalidAreaUniqueId) {
        const rstl::ncrc_ptr< const CAreaGameLogicMP1 > areaLogic = logic.GetAreaGameLogic(area);
        if (logic.GetAreaGameLogic(area)->GetOcclusionState() != NGameAreaMP1::kOS_Visible) {
          continue;
        }
      }
      float selection = 0.0f;
      if (point.GetUniqueId() == mSelected) {
        selection = mSelection;
      } else if (point.GetUniqueId() == mLastSelected) {
        selection = mLastSelection;
      }
      // Under the X-ray visor only the selected one shows.
      const bool visible =
          player->IsScanOrGrapplePointVisible(point.GetUniqueId()) &&
          (data.mState != kRS_XRay || !(__builtin_fabsf(selection) < 1e-5f));
      AddGrappleInstance(mgr, point, selection, data.mAlpha, visible, dt);
    }
  }
  SetShouldRender(shouldRender);
}

void CReticleGrapple::ResetGrappleInstances() {
  mLastInstances = mInstances;
  mInstances.clear();
}

void CReticleGrapple::AddGrappleInstance(const CStateManager& mgr,
                                         const CScriptGrapplePointMP1& point, float selection,
                                         float alpha, bool visible, float dt) {
  SGrappleInstance instance;
  const bool found = FindGrappleInstance(point.GetUniqueId(), instance);
  const CVector3f position = point.GetScanObjectIndicatorPosition(mgr);
  const CColor4f& selectColor = point.GetGrappleParameters().GetLockSwingTurn()
                                    ? gpTweakTargeting->mLockedGrapplePointSelectColor
                                    : gpTweakTargeting->mGrapplePointSelectColor;
  const float selectScale = gpTweakTargeting->mGrappleSelectScale;
  const float scale = gpTweakTargeting->mGrappleScale;
  const CColor4f& color = gpTweakTargeting->mGrapplePointColor;
  const float clampedScale =
      calculate_clamped_scale(position, 0.85f, gpTweakTargeting->mGrappleClampMin,
                              gpTweakTargeting->mGrappleClampMax, mgr);
  if (found) {
    const float duration = gpTweakTargeting->x240_;
    float time =
        CMath::FastMin(CMath::FastMax(0.0f, instance.mVisibility * duration), duration);
    if (visible) {
      time = rstl::min_val(time + dt, duration);
    } else {
      time = CMath::NeonMax(time - dt, 0.0f);
    }
    instance.mVisibility = time / duration;
  } else {
    instance.mId = point.GetUniqueId();
    instance.mVisibility = 0.0f;
  }
  instance.mColor = CColor4f::Lerp(color, selectColor, selection);
  instance.mColor.SetAlpha(instance.mVisibility * alpha * instance.mColor.GetAlpha());
  instance.mPosition = position;
  instance.mScale = ((1.0f - selection) * scale + selectScale * selection) * clampedScale;
  if (mInstances.size() < mInstances.capacity()) {
    mInstances.push_back(instance);
  }
}

void CReticleGrapple::Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                           const SUpdateData& data) const {
  if (data.mFlags.Has(kF_Second)) {
    return;
  }
  CGuiRenderCommandState& state = *GameLogicMP1(mgr).GuiRenderCommandState();
  for (const SGrappleInstance& instance : mInstances) {
    if (instance.mScale > 0.1f && instance.mColor.GetAlpha() > 0.0f) {
      const CTransform4f xf(rotation * build_scale(instance.mScale), instance.mPosition);
      static const CModelFlagsMPT::TFlags skFlags(1 << 10);
      mModel.RenderPreHUDWithFlags(state, xf,
                                   CModelFlagsMPT::AlphaBlended(instance.mColor)
                                       .DepthCompareUpdate(true, false)
                                       .WithOtherFlags(skFlags));
    }
  }
}

bool CReticleGrapple::FindGrappleInstance(TUniqueId id, SGrappleInstance& instance) const {
  for (const SGrappleInstance& last : mLastInstances) {
    if (last.mId == id) {
      instance = last;
      return true;
    }
  }
  return false;
}
