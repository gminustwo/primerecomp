#include "Kyoto/CGuid.hpp"
#include "Kyoto/Particles/CColorElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

namespace {

inline bool IsRandom(const IElement& element) {
  switch (element.GetType()) {
  case NEvaluator::kET_IERandom:
  case NEvaluator::kET_IERandomConstant:
  case NEvaluator::kET_IERandom2:
    return true;
  default:
    return false;
  }
}

} // namespace

CElementTypeColor CParticleDataFactory::GetColorElement(CBuildContext& ctx, CInputStream& in,
                                                        NEvaluator::EVarContext context) {
  const uint id = in.ReadUint32();
  switch (id) {
  case 'AEXT': {
    const rstl::string name = ReadName(in);
    const NEvaluator::SAddVarAddress address = FindNamedVar(name);
    if (address.mHasId) {
      return CElementTypeColor(
          ctx.VarBuilder(NEvaluator::EVarContext(address.mContext), 0xffff)->AddRefVar(address));
    }
    return CElementTypeColor(ReadColorElement(ctx, in).get());
  }
  case 'CFDE': {
    CElementTypeColor a = ReadColorElement(ctx, in);
    CElementTypeColor b = ReadColorElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEFadeEnd(a, b, c, d));
  }
  case 'CFDL': {
    const CColor4f16 usual(1.0f, 1.0f, 0.0f, 1.0f);
    const CColor4f16 from =
        ReadColorAsConst(rstl::string_l("Fade Lifetime Constant - StartColor"), ctx, in, usual);
    const CColor4f16 to =
        ReadColorAsConst(rstl::string_l("Fade Lifetime Constant - EndColor"), ctx, in, usual);
    const NEvaluator::EVarContextTime context = ctx.GetDefaultVarContextTime();
    return CElementTypeColor(new ("NA", nullptr) CCEFadeLifetimeConstant(context, from, to));
  }
  case 'CHAN': {
    CElementTypeColor a = ReadColorElement(ctx, in);
    CElementTypeColor b = ReadColorElement(ctx, in);
    CElementTypeInt c = ReadIntElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCETimeChain(a, b, c));
  }
  case 'DPVC': {
    const CGuid guid(in);
    const NEvaluator::SAddVarAddress address(NEvaluator::kVC_System, NEvaluator::kVT_Color, -1);
    const CColor4f16 fallback =
        ReadColorAsConst(rstl::string_l("Fallback"), ctx, in, CColor4f16(1.0f, 1.0f, 1.0f, 1.0f));
    CCEParentAdditionalValue* const element =
        new ("NA", nullptr) CCEParentAdditionalValue(address, fallback);
    ctx.AddDirectParentExtVarRef(element, guid);
    return CElementTypeColor(element);
  }
  case 'EXTC':
    return CElementTypeColor(
        CElementTypeColor(
            ctx.SystemVarBuilder()->AddRefVar(NEvaluator::kVC_System, NEvaluator::kVT_Color, 10))
            .get());
  case 'FADE': {
    CElementTypeColor a = ReadColorElement(ctx, in);
    CElementTypeColor b = ReadColorElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEFade(a, b, c));
  }
  case 'IEXP': {
    CElementTypeColor a = ReadColorElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEInverseExposure(a));
  }
  case 'ISWT': {
    CElementTypeColor a = ReadColorElement(ctx, in);
    CElementTypeColor b = ReadColorElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEInitialSwitch(a, b));
  }
  case 'KYWS':
  case 'KEWS':
    return CElementTypeColor(ReadWholeSwooshKeyframes< CCEKeyframeWholeSwoosh >(ctx, in));
  case 'KEYF': {
    const uint timeType = in.ReadUint32();
    in.ReadUint32();
    const bool loop = in.ReadBool();
    in.ReadBool();
    const int count = in.ReadInt32();
    const float loopStart = in.ReadReal32();
    const float start = in.ReadReal32();
    const float rate = in.ReadReal32();
    if (timeType == 2) {
      return CElementTypeColor(new ("NA", nullptr)
                                   CCEKeyframeInput(ctx, in, loop, count, loopStart, start, rate));
    }
    return CElementTypeColor(new ("NA", nullptr) CNullElement(NEvaluator::kVT_Color));
  }
  case 'KEYE':
  case 'KESP':
  case 'KEYP': {
    const uint timeType = in.ReadUint32();
    in.ReadUint32();
    const bool loop = in.ReadBool();
    in.ReadBool();
    const int count = in.ReadInt32();
    const float loopStart = in.ReadReal32();
    if (id == 'KEYE') {
      return CElementTypeColor(new ("NA", nullptr)
                                   CCEKeyframeEmitter(in, loop, count, int(loopStart)));
    }
    return CElementTypeColor(new ("NA", nullptr)
                                 CCEKeyframeParticle(NParticle::EKeyframeTimeType(timeType), in));
  }
  case 'KPIN': {
    CElementTypeColor a = ReadColorElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEKeepInitial(a));
  }
  case 'MDAO': {
    CElementTypeColor a = ReadColorElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEModifyAlphaOnly(a, b));
  }
  case 'MUL2': {
    CElementTypeColor a = ReadColorElement(ctx, in);
    CElementTypeColor b = ReadColorElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEMultiply2x(a, b));
  }
  case 'MULT': {
    CElementTypeColor a = ReadColorElement(ctx, in);
    CElementTypeColor b = ReadColorElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEMultiply(a, b));
  }
  case 'NEXT': {
    const rstl::string name = ReadName(in);
    return CElementTypeColor(ReadColorElement(ctx, in).get());
  }
  case 'PCOL':
    return CElementTypeColor(new ("NA", nullptr) CCEParticleColor());
  case 'PEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeColor a = ReadColorElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEProxyValue(a, index));
  }
  case 'SLCT':
    return CElementTypeColor(ReadSelection< CCESelection >(ctx, in, ReadColorElement));
  case 'SPAC': {
    const uchar index = in.ReadUint8();
    const CColor4f16 fallback =
        ReadColorAsConst(rstl::string_l("Fallback"), ctx, in, CColor4f16::White());
    const NEvaluator::SAddVarAddress address = ParentAddress(NEvaluator::kVT_Color, index);
    CCEParentAdditionalValue* const element =
        new ("NA", nullptr) CCEParentAdditionalValue(address, fallback);
    ctx.AddParentAddlVarRef(element);
    return CElementTypeColor(element);
  }
  case 'PTAV':
  case 'SBAV':
  case 'SYAV':
    return CElementTypeColor(ReadAdditionalVar(ctx, in, id, NEvaluator::kVT_Color));
  case 'TPVC': {
    const CGuid guid(in);
    const NEvaluator::SAddVarAddress address(NEvaluator::kVC_System, NEvaluator::kVT_Color, -1);
    const CColor4f16 fallback =
        ReadColorAsConst(rstl::string_l("Fallback"), ctx, in, CColor4f16(1.0f, 1.0f, 1.0f, 1.0f));
    CCETopmostAdditionalValue* const element =
        new ("NA", nullptr) CCETopmostAdditionalValue(address, fallback);
    ctx.AddTopmostParentExtVarRef(element, guid);
    return CElementTypeColor(element);
  }
  case 'VARC':
    return CElementTypeColor(ReadDeclaredVar(ctx, in, kPVT_Color));
  case 'VEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeColor a = ReadColorElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEExternalValue(a, index));
  }
  case 'VRTC': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeColor(new ("NA", nullptr) CCEVectorAndRealToColor(a, b));
  }
  case 'CNST':
    return CElementTypeColor(GetColorFromRealChannels(ctx, in).get());
  case 'GRAD':
    return CElementTypeColor(CCEGradient::LoadFromStreamOptimized(ctx, in));
  case 'PAP0':
  case 'PAP1':
  case 'PAP2':
  case 'PAP3':
    return CElementTypeColor(ctx.NodeVarBuilder()->AddRefVar(
        NEvaluator::kVC_Particle, NEvaluator::kVT_Color, int(id - 'PAP0')));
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
    return CElementTypeColor(ctx.SystemVarBuilder()->AddRefVar(
        NEvaluator::kVC_System, NEvaluator::kVT_Color, int(id - 'PSA0')));
  case 'PULS': {
    CElementTypeInt period1 = ReadIntElement(ctx, in);
    CElementTypeInt period2 = ReadIntElement(ctx, in);
    CElementTypeColor color1 = ReadColorElement(ctx, in);
    CElementTypeColor color2 = ReadColorElement(ctx, in);
    if ((IsRandom(*period1.get()) || IsRandom(*period2.get())) &&
        context != NEvaluator::EVarContext(-1)) {
      CAddVarBuilder* const vars = ctx.VarBuilder(context, 0xffff);
      const NEvaluator::SAddVarAddress period =
          vars->AddDefinedVar(context, NEvaluator::kVT_Int, vars->NewIntId(), nullptr);
      const NEvaluator::SAddVarAddress start =
          vars->AddDefinedVar(context, NEvaluator::kVT_Int, vars->NewIntId(), nullptr);
      return CElementTypeColor(new ("NA", nullptr) CCEPulse_SupportsRandomPeriod(
          period1, period2, color1, color2, period, start));
    }
    return CElementTypeColor(new ("NA", nullptr) CCEPulse(period1, period2, color1, color2));
  }
  default:
    return CElementTypeColor(nullptr);
  }
}
