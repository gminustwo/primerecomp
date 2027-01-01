#include "Kyoto/CGuid.hpp"
#include "Kyoto/Particles/CBoolElement.hpp"
#include "Kyoto/Particles/CRealElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

namespace {

inline CElementTypeReal ReadRandom(CBuildContext& ctx, CInputStream& in) {
  TRandomInputs< float > inputs;
  inputs.Read(ctx, in);
  if (inputs.mIsConstant) {
    inputs.Delete();
    return CElementTypeReal(new ("NA", nullptr) CRERandomConstant(
        inputs.mMinValue, inputs.mMaxValue - inputs.mMinValue));
  }
  const CElementTypeReal a(inputs.mMin);
  const CElementTypeReal b(inputs.mMax);
  return CElementTypeReal(new ("NA", nullptr) CRERandom(a, b));
}

inline CElementTypeReal ReadInitialRandom(CBuildContext& ctx, CInputStream& in) {
  TRandomInputs< float > inputs;
  inputs.Read(ctx, in);
  if (inputs.mIsConstant) {
    inputs.Delete();
    return CElementTypeReal(new ("NA", nullptr) CREInitialRandomConstant(
        inputs.mMinValue, inputs.mMaxValue - inputs.mMinValue));
  }
  const CElementTypeReal a(inputs.mMin);
  const CElementTypeReal b(inputs.mMax);
  return CElementTypeReal(new ("NA", nullptr) CREInitialRandom(a, b));
}

} // namespace

CElementTypeReal CParticleDataFactory::GetRealElement(CBuildContext& ctx, CInputStream& in) {
  const uint id = in.ReadUint32();
  switch (id) {
  case 'ABS_': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREAbsoluteValue(a));
  }
  case 'ADD_': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREAdd(a, b));
  }
  case 'CEQL': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREConditionalEquals(a, b, c, d));
  }
  case 'CEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREExternalValue(a, index));
  }
  case 'CHAN': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeInt c = ReadIntElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRETimeChain(a, b, c));
  }
  case 'CLMP': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREClamp(a, b, c));
  }
  case 'CLTN': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREConditionalLessThan(a, b, c, d));
  }
  case 'CNST':
    return CElementTypeReal(new ("NA", nullptr) CREConstant(in.ReadReal32()));
  case 'COSE': {
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRECosineWave(a, b, c));
  }
  case 'CREL': {
    CElementTypeBool a = GetBoolElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREConditional(a, b, c));
  }
  case 'CRNG': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    CElementTypeReal e = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREConditionalRange(a, b, c, d, e));
  }
  case 'DFCP': {
    CElementTypeReal nearDistance = GetRealElement(ctx, in);
    CElementTypeReal farDistance = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr)
                                CREDistanceFromCameraBlendParticle(nearDistance, farDistance));
  }
  case 'DFCS': {
    CElementTypeReal nearDistance = GetRealElement(ctx, in);
    CElementTypeReal farDistance = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr)
                                CREDistanceFromCameraBlendSystem(nearDistance, farDistance));
  }
  case 'DIVD': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREDivide(a, b));
  }
  case 'DOTP': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREDotProduct(a, b));
  }
  case 'DPVF': {
    const CGuid guid(in);
    const NEvaluator::SAddVarAddress address(NEvaluator::kVC_System, NEvaluator::kVT_Real, -1);
    const float fallback = ReadRealAsConst(rstl::string_l("Fallback"), ctx, in, 0.0f);
    CREParentAdditionalValue* const element =
        new ("NA", nullptr) CREParentAdditionalValue(address, fallback);
    ctx.AddDirectParentExtVarRef(element, guid);
    return CElementTypeReal(element);
  }
  case 'GEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("GlobalVarIdx"), ctx, in, 0);
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREGlobalValue(a, index));
  }
  case 'GPUA':
    return CElementTypeReal(new ("NA", nullptr) CREGPUAvailabilty());
  case 'GTCA': {
    CElementTypeColor a = GetColorElement(ctx, in, NEvaluator::EVarContext(-1));
    return CElementTypeReal(new ("NA", nullptr) CREGetColorComponent(a, 3));
  }
  case 'IEXP': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREInverseExposure(a));
  }
  case 'IRND':
    return CElementTypeReal(ReadInitialRandom(ctx, in).get());
  case 'IRSN': {
    CElementTypeReal a = GetRealElement(ctx, in);
    const NEvaluator::EVarContext context = NEvaluator::EVarContext(ctx.mVarContext);
    CAddVarBuilder* const vars = ctx.VarBuilder(context, 0xffff);
    const NEvaluator::SAddVarAddress address =
        vars->AddDefinedVar(context, NEvaluator::kVT_Real, vars->NewRealId(), nullptr);
    return CElementTypeReal(new ("NA", nullptr) CREInitialRandomSign(a, address, 0xffff));
  }
  case 'ISWT': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREInitialSwitch(a, b));
  }
  case 'ITEN': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    GetBool(in);
    float value = 1.0f;
    if (a->IsConstant(nullptr)) {
      a->GetConstValue(value);
    }
    delete a.get();
    delete b.get();
    return CElementTypeReal(new ("NA", nullptr) CREConstant(value));
  }
  case 'ITRL': {
    CElementTypeReal a = GetIntAsReal(ctx, in, 1.0f);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(SetupRealMultiply(a, b).get());
  }
  case 'KYWS':
  case 'KEWS':
    return CElementTypeReal(ReadWholeSwooshKeyframes< CREKeyframeWholeSwoosh >(ctx, in));
  case 'KYFD':
  case 'KEYF': {
    const SKeyframeDataHeader header(in);
    if (header.mTimeType == 2) {
      return CElementTypeReal(new ("NA", nullptr) CREKeyframeInput(
          ctx, in, header.mLoop, header.mCount, header.mLoopStart, header.mStart, header.mRate));
    }
    return CElementTypeReal(new ("NA", nullptr) CNullElement(NEvaluator::kVT_Real));
  }
  case 'KPIN': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREKeepInitial(a));
  }
  case 'LFTW':
    return CElementTypeReal(GetLifetimeTweenElement(ctx, in, ctx.GetDefaultVarContextTime()).get());
  case 'MAXV': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREMax(a, b));
  }
  case 'MINV': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREMin(a, b));
  }
  case 'MPXV': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) MPT_CREExternalValue(a, b));
  }
  case 'MULV': {
    CElementTypeReal a = GetRealElement(ctx, in);
    const int index =
        GetIntElementAsConst(rstl::string_l("MULV(AddVarIdx) - deprecated"), ctx, in, 0);
    const CElementTypeReal b(
        ctx.NodeVarBuilder()->AddRefVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Real, index - 1));
    return CElementTypeReal(new ("NA", nullptr) CREMultiply(a, b));
  }
  case 'NEGT': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRENegate(a));
  }
  case 'NEXT': {
    const rstl::string name = ReadName(in);
    return CElementTypeReal(GetRealElement(ctx, in).get());
  }
  case 'OCSP': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREOscillatingSweep(a));
  }
  case 'PAP1':
  case 'PAP2':
  case 'PAP3':
  case 'PAP4':
  case 'PAP5':
  case 'PAP6':
  case 'PAP7':
  case 'PAP8':
  case 'PAP9':
    return CElementTypeReal(ctx.NodeVarBuilder()->AddRefVar(
        NEvaluator::kVC_Particle, NEvaluator::kVT_Real, int(id - 'PAP1')));
  case 'PEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREProxyValue(a, index));
  }
  case 'PRLW':
    return CElementTypeReal(new ("NA", nullptr) CREParticleValue_Rotation_LineWidth());
  case 'PSLL':
    return CElementTypeReal(new ("NA", nullptr) CREParticleValue_Size_LineLength());
  case 'PSSZ':
    return CElementTypeReal(new ("NA", nullptr) CREParticleValue_SecondarySize());
  case 'PULS': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREPulse(a, b, c, d));
  }
  case 'RAND':
    return CElementTypeReal(ReadRandom(ctx, in).get());
  case 'RECP': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREReciprocal(a));
  }
  case 'RLPT': {
    CElementTypeReal a(new ("NA", nullptr) CREParticleLifetime(ctx.GetDefaultVarContextTime()));
    CElementTypeReal b = GetRealMultiplyConst(ctx, in, 0.01f);
    return CElementTypeReal(SetupRealMultiply(a, b).get());
  }
  case 'RSGN': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRERandomSign(a));
  }
  case 'SCAL': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRETimeScale(a));
  }
  case 'SDTR':
    return CElementTypeReal(new ("NA", nullptr) CREShutdownTimeRemaining());
  case 'SINE': {
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRESineWave(a, b, c));
  }
  case 'SLCT':
    return CElementTypeReal(ReadSelection< CRESelection >(ctx, in, GetRealElement));
  case 'SPAF': {
    const uchar index = in.ReadUint8();
    const float fallback = ReadRealAsConst(rstl::string_l("Fallback"), ctx, in, 0.0f);
    const NEvaluator::SAddVarAddress address = ParentAddress(NEvaluator::kVT_Real, index);
    CREParentAdditionalValue* const element =
        new ("NA", nullptr) CREParentAdditionalValue(address, fallback);
    ctx.AddParentAddlVarRef(element);
    return CElementTypeReal(element);
  }
  case 'SUB_': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRESubtract(a, b));
  }
  case 'SUST': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRESolveUsingSystemTime(a));
  }
  case 'PTAV':
  case 'SBAV':
  case 'SYAV':
    return CElementTypeReal(ReadAdditionalVar(ctx, in, id, NEvaluator::kVT_Real));
  case 'T2S_': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRETicksToSeconds(a));
  }
  case 'TOCS': {
    const bool bothWays = GetBool(in);
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    CElementTypeInt c = ReadIntElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CRETimeOscillatingSweep(bothWays, a, b, c));
  }
  case 'TPVF': {
    const CGuid guid(in);
    const NEvaluator::SAddVarAddress address(NEvaluator::kVC_System, NEvaluator::kVT_Real, -1);
    const float fallback = ReadRealAsConst(rstl::string_l("Fallback"), ctx, in, 0.0f);
    CRETopmostAdditionalValue* const element =
        new ("NA", nullptr) CRETopmostAdditionalValue(address, fallback);
    ctx.AddTopmostParentExtVarRef(element, guid);
    return CElementTypeReal(element);
  }
  case 'VARF':
    return CElementTypeReal(ReadDeclaredVar(ctx, in, kPVT_Real32));
  case 'VISQ': {
    GetIntElementAsConst(rstl::string_l("VisibilityQuery"), ctx, in, 0);
    CREVisibilityQuery* const query = new ("NA", nullptr) CREVisibilityQuery();
    ctx.x55_ = true;
    return CElementTypeReal(query);
  }
  case 'VMAG': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREVectorMagnitude(a));
  }
  case 'VXTR': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREVectorComponentToReal(a, 0));
  }
  case 'VYTR': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREVectorComponentToReal(a, 1));
  }
  case 'VZTR': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREVectorComponentToReal(a, 2));
  }
  case 'GTCB': {
    CElementTypeColor a = GetColorElement(ctx, in, NEvaluator::EVarContext(-1));
    return CElementTypeReal(new ("NA", nullptr) CREGetColorComponent(a, 2));
  }
  case 'GTCG': {
    CElementTypeColor a = GetColorElement(ctx, in, NEvaluator::EVarContext(-1));
    return CElementTypeReal(new ("NA", nullptr) CREGetColorComponent(a, 1));
  }
  case 'GTCR': {
    CElementTypeColor a = GetColorElement(ctx, in, NEvaluator::EVarContext(-1));
    return CElementTypeReal(new ("NA", nullptr) CREGetColorComponent(a, 0));
  }
  case 'KEYP':
  case 'KYPD':
  case 'KYSP':
  case 'KESP':
    return CElementTypeReal(CREKeyframeParticle::LoadFromStream(in));
  case 'KMID':
    return CElementTypeReal(CREKeyframeMIDIBeat::LoadFromStream(ctx, in).get());
  case 'KEYD':
  case 'KEYE':
    return CElementTypeReal(CREKeyframeEmitter::LoadFromStream(in));
  case 'MULT':
    return CElementTypeReal(GetRealMultiply(ctx, in).get());
  case 'PNO1': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeInt d = ReadIntElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREPerlinNoiseOctave1d(a, b, c, d));
  }
  case 'PNO4': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    CElementTypeInt e = ReadIntElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREPerlinNoiseOctave4d(a, b, c, d, e));
  }
  case 'PRN1': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREPerlinNoise1d(a));
  }
  case 'PRN4': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREPerlinNoise4d(a, b));
  }
  case 'SLTW':
    return CElementTypeReal(GetLifetimeTweenElement(ctx, in, NEvaluator::EVarContextTime(0)).get());
  case 'GTCP':
    return CElementTypeReal(new ("NA", nullptr) CREGetTotalCreatedParticleCount());
  case 'PNO2': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    CElementTypeInt e = ReadIntElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREPerlinNoiseOctave2d(a, b, c, d, e));
  }
  case 'PNO3': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeInt d = ReadIntElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREPerlinNoiseOctave3d(a, b, c, d));
  }
  case 'PRN2': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREPerlinNoise2d(a, b));
  }
  case 'PRN3': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeReal(new ("NA", nullptr) CREPerlinNoise3d(a));
  }
  case 'PSA0':
  case 'PSA1':
  case 'PSA2':
  case 'PSA3':
  case 'PSA4':
  case 'PSA5':
  case 'PSA6':
  case 'PSA7':
  case 'PSA8':
  case 'PSA9':
    return CElementTypeReal(ctx.SystemVarBuilder()->AddRefVar(
        NEvaluator::kVC_System, NEvaluator::kVT_Real, int(id - 'PSA0')));
  default:
    return CElementTypeReal(nullptr);
  }
}
