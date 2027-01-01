#include "MetroidPrime/CActorParametersMP1.hpp"

static const CColor4f kWhite(1.f, 1.f, 1.f, 1.f);

CActorParametersMP1::CActorParametersMP1()
: mXRay(CObjectId::Invalid(), CObjectId::Invalid())
, mInfra(CObjectId::Invalid(), CObjectId::Invalid())
, mFrozen(CObjectId::Invalid())
, mVisor(CVisorParametersMP1::None())
, mUseGlobalRenderTime(true)
, mHotInThermal(false)
, mForceRenderUnsorted(false)
, x94_3_(false)
, x94_4_(false)
, mNoSortThermal(false)
, x94_6_(false)
, x94_7_(false)
, mFadeInTime(0.f)
, mFadeOutTime(0.f)
, mThermalHeat(0.f)
, mParticleThermalHeat(1.f)
, mSortBias(0.f)
, mWaterSortType(NGameWater::EWaterSortType(0)) {}

CActorParametersMP1::CActorParametersMP1(
    const CLightParametersMP1& light, const CScannableParametersMP1& scan, const TModelIds& xray,
    const TModelIds& infra, const CObjectId& frozen, const CVisorParametersMP1& visor,
    bool globalTimeProvider, float fadeIn, float fadeOut, bool x94_7, bool hotInThermal,
    bool renderUnsorted, bool x94_3, bool x94_4, bool noSortThermal, bool x94_6, float thermalHeat,
    float particleThermalHeat, float sortBias, NGameWater::EWaterSortType waterSort)
: mLight(light)
, mScan(scan)
, mXRay(xray)
, mInfra(infra)
, mFrozen(frozen)
, mVisor(visor)
, mUseGlobalRenderTime(globalTimeProvider)
, mHotInThermal(hotInThermal)
, mForceRenderUnsorted(renderUnsorted)
, x94_3_(x94_3)
, x94_4_(x94_4)
, mNoSortThermal(noSortThermal)
, x94_6_(x94_6)
, x94_7_(x94_7)
, mFadeInTime(fadeIn)
, mFadeOutTime(fadeOut)
, mThermalHeat(thermalHeat)
, mParticleThermalHeat(particleThermalHeat)
, mSortBias(sortBias)
, mWaterSortType(waterSort) {}

CActorParametersMP1 CActorParametersMP1::Scannable(const CScannableParametersMP1& scan) const {
  CActorParametersMP1 result(*this);
  result.mScan = scan;
  return result;
}

CActorParametersMP1 CActorParametersMP1::HotInThermal(bool hot) const {
  CActorParametersMP1 result(*this);
  result.mHotInThermal = hot;
  return result;
}

CActorParametersMP1 CActorParametersMP1::ThermalHeat(float heat) const {
  CActorParametersMP1 result(*this);
  result.mThermalHeat = heat;
  return result;
}

CActorParametersMP1 CActorParametersMP1::ParticleThermalHeat(float heat) const {
  CActorParametersMP1 result(*this);
  result.mParticleThermalHeat = heat;
  return result;
}

CActorParametersMP1
CActorParametersMP1::VisorParameters(const CVisorParametersMP1& visor) const {
  CActorParametersMP1 result(*this);
  result.mVisor = visor;
  return result;
}

CLightParametersMP1::CLightParametersMP1(const CColor4f& a, const CColor4f& b, bool c, bool d,
                                         bool e)
: mColor(a), x18_(b), x28_0_(c), x28_1_(d), x28_2_(e) {}

CLightParametersMP1::CLightParametersMP1()
: mColor(kWhite), x18_(kWhite), x28_0_(false), x28_1_(false), x28_2_(false) {}

CLightParametersMP1::~CLightParametersMP1() {}
