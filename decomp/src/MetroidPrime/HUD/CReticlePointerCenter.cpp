#include "MetroidPrime/HUD/CReticlePointerCenter.hpp"

#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/CStateManagerGameLogicMP1.hpp"
#include "MetroidPrime/NControlMapper.hpp"
#include "MetroidPrime/Player/CPlayerMP1.hpp"
#include "rstl/string.hpp"

using namespace NGuiReticlesMP1;

static const float kOutsideDuration = 0.5f;
static const float kBlinkPeriod = 0.15f;
static const float kBlinkOnTime = 0.05f;
static const float kMeterRange = 0.65f;
static const float kMeterSpacing = 0.16f;
static const CColor4f skInsideColor(1.0f, 1.0f, 1.0f, 1.0f);
static const CColor4f skOutsideColor(1.0f, 1.0f, 0.0f, 1.0f);

CReticlePointerCenter::CReticlePointerCenter()
: CReticle(TFlags(0), TReticleStates(0xff))
, mCenter(gpResourceStore->GetObj("CMDL_PointerCenter"))
, mBlinkTime(0.0f)
, mOutsideTime(0.0f)
, mBlinking(false) {
  mHorizontalMeters.emplace_back(gpResourceStore->GetObj("CMDL_PointerDistanceMeter"));
  mVerticalMeters.emplace_back(gpResourceStore->GetObj("CMDL_PointerDistanceMeter"));
}

void CReticlePointerCenter::Touch(IObjectStore& store, const CObjectId& area,
                                  const rstl::ncrc_ptr< CSceneProxy >& scene) {
  if (!mCenter.IsValid()) {
    mCenter.InitializeProxy(store, area, scene, rstl::string_l("CReticlePointerCenter").data());
  }
  for (SModelData& meter : mHorizontalMeters) {
    if (!meter.IsValid()) {
      meter.InitializeProxy(store, area, scene,
                            rstl::string_l("CReticlePointerDistanceMeter").data());
    }
  }
  for (SModelData& meter : mVerticalMeters) {
    if (!meter.IsValid()) {
      meter.InitializeProxy(store, area, scene,
                            rstl::string_l("CReticlePointerDistanceMeter").data());
    }
  }
}

static inline void set_flags(SModelData& model) {
  model.mFlags = CModelFlagsMPT::AlphaBlended(with_alpha(model.mColor, model.mAlpha))
                     .DepthCompareUpdate(false, false)
                     .CullModeOff();
}

static inline float get_meter_distance(float offset) {
  return __builtin_sqrtf(CMath::FastMax(0.0f, offset * kMeterRange)); // powf(..., 0.5f) in the game
}

static inline void update_meter(SModelData& meter, const SModelData& center, float distance,
                                bool hidden, const SUpdateData& data) {
  meter.mScale =
      CMath::FastMin(CMath::FastMax(0.4f, distance * (1.0f / kMeterRange)), 0.8f);
  meter.mColor = center.mColor;
  meter.mAlpha =
      (hidden ? 0.0f : CMath::FastMin(center.mAlpha, distance * (100.0f / kMeterRange))) *
      data.mAlpha;
  set_flags(meter);
}

void CReticlePointerCenter::Update(float dt, const CStateManager& mgr, SUpdateData& data) {
  const CCommandFrame& commands = mgr.GetCommandFrame();
  const CFinalInput& input = mgr.GetFinalInput();
  bool shouldRender = commands.GetDigitalHeldInput(
                          NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_ShowPointerCenter),
                          input, CCommandFrame::kFM_Unfiltered) &&
                      mCenter.IsValid();
  for (const SModelData& meter : mHorizontalMeters) {
    if (!meter.IsValid()) {
      shouldRender = false;
      break;
    }
  }
  for (const SModelData& meter : mVerticalMeters) {
    if (!meter.IsValid()) {
      shouldRender = false;
      break;
    }
  }
  SetShouldRender(shouldRender);
  if (!shouldRender) {
    return;
  }

  const float inner = commands.GetAnalogInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_PointerInnerRange), input,
      CCommandFrame::kFM_Unfiltered);
  const float outer = commands.GetAnalogInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_PointerOuterRange), input,
      CCommandFrame::kFM_Unfiltered);
  const CAimingCursorMP1& cursor = GameLogicMP1(mgr).GetPlayer()->GetAimingCursor();
  const float x = __builtin_fabsf(cursor.GetCursor2DInternalPosNormalizedOffset().GetX());
  mBlinking = x > outer || (mBlinking && x > inner);
  if (x > inner) {
    mOutsideTime = CMath::FastMin(mOutsideTime + dt, kOutsideDuration);
  } else {
    mOutsideTime = CMath::FastMax(0.0f, mOutsideTime - dt);
  }
  const float outside = mOutsideTime / kOutsideDuration;
  if (mBlinking) {
    mBlinkTime += dt;
    if (mBlinkTime >= kBlinkPeriod) {
      mBlinkTime -= kBlinkPeriod;
    }
  } else {
    mBlinkTime = 0.0f;
  }
  const bool hidden = mBlinkTime >= kBlinkOnTime;

  mCenter.mPosition = cursor.GetCursorOnPlaneScreenBounded();
  mCenter.mScale = 0.25f;
  mCenter.mColor = CColor4f::Lerp(skInsideColor, skOutsideColor, outside);
  const float fromY =
      __builtin_fabsf(cursor.GetCursor2DInternalPosNormalizedOffset().GetY()) * 25.0f;
  const float fromX =
      __builtin_fabsf(cursor.GetCursor2DInternalPosNormalizedOffset().GetX()) * 44.444443f;
  mCenter.mAlpha = CMath::FastMax(fromY, fromX) + 0.3f;
  mCenter.mAlpha =
      (hidden ? 0.0f : CMath::FastMin(CMath::FastMax(0.3f, mCenter.mAlpha), 1.0f)) * data.mAlpha;
  set_flags(mCenter);

  const float rangeX = commands.GetAnalogInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_PointerRangeX), input,
      CCommandFrame::kFM_Unfiltered);
  const float rangeY = commands.GetAnalogInput(
      NControlCommands::GetDataEnumValueForCommand(NControlCommands::kC_PointerRangeY), input,
      CCommandFrame::kFM_Unfiltered);
  float offset = __builtin_fabsf(rangeY) < 1e-5f ? 0.0f : -0.01125f / rangeY;
  for (SModelData& meter : mHorizontalMeters) {
    const float distance = get_meter_distance(
        offset + __builtin_fabsf(cursor.GetCursor2DInternalPosNormalizedOffset().GetY()));
    meter.mPosition = CVector3f(distance + 0.01f, 0.0f, 0.0f);
    update_meter(meter, mCenter, distance, hidden, data);
    offset -= kMeterSpacing;
  }
  offset = __builtin_fabsf(rangeX) < 1e-5f ? 0.0f : -0.02f / rangeX;
  for (SModelData& meter : mVerticalMeters) {
    const float distance = get_meter_distance(
        offset + __builtin_fabsf(cursor.GetCursor2DInternalPosNormalizedOffset().GetX()));
    meter.mPosition = CVector3f(0.0f, distance + 0.01f, 0.0f);
    update_meter(meter, mCenter, distance, hidden, data);
    offset -= kMeterSpacing;
  }
}

void CReticlePointerCenter::Draw(const CMatrix3f& rotation, const CStateManager& mgr,
                                 const SUpdateData& data) const {
  CGuiRenderCommandState& state = *GameLogicMP1(mgr).GuiRenderCommandState();
  const CTransform4f xf(rotation, mCenter.mPosition);
  if (mCenter.mAlpha > 0.0f) {
    mCenter.RenderPreHUD(state, xf * CTransform4f::Scale(mCenter.mScale));
  }
  for (const SModelData& meter : mHorizontalMeters) {
    if (meter.mAlpha > 0.0f) {
      const CTransform4f turn(CMatrix3f::RotateZ(CRelAngle::FromRadians(1.5707964f)),
                              CVector3f::skZeroVector);
      meter.RenderPreHUD(
          state, xf * CTransform4f(build_scale(meter.mScale), meter.mPosition) * turn);
      meter.RenderPreHUD(
          state, xf * CTransform4f(build_scale(meter.mScale), -meter.mPosition) * turn);
    }
  }
  for (const SModelData& meter : mVerticalMeters) {
    if (meter.mAlpha > 0.0f) {
      meter.RenderPreHUD(state, xf * CTransform4f(build_scale(meter.mScale), meter.mPosition));
      meter.RenderPreHUD(state, xf * CTransform4f(build_scale(meter.mScale), -meter.mPosition));
    }
  }
}
