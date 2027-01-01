#include "Kyoto/CGuid.hpp"
#include "Kyoto/CStringHashedCase.hpp"
#include "Kyoto/Particles/CIntElement.hpp"
#include "Kyoto/Particles/CRealElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

namespace {

inline CElementTypeInt ReadRandom(CBuildContext& ctx, CInputStream& in) {
  TRandomInputs< int > inputs;
  inputs.Read(ctx, in);
  if (inputs.mIsConstant) {
    inputs.Delete();
    if (inputs.mMinValue < 0) {
      return CElementTypeInt(new ("NA", nullptr) CIERandom2());
    }
    return CElementTypeInt(new ("NA", nullptr)
                               CIERandomConstant(inputs.mMinValue, inputs.mMaxValue));
  }
  const CElementTypeInt a(inputs.mMin);
  const CElementTypeInt b(inputs.mMax);
  return CElementTypeInt(new ("NA", nullptr) CIERandom(a, b));
}

inline CElementTypeInt ReadInitialRandom(CBuildContext& ctx, CInputStream& in) {
  TRandomInputs< int > inputs;
  inputs.Read(ctx, in);
  if (inputs.mIsConstant) {
    inputs.Delete();
    return CElementTypeInt(new ("NA", nullptr)
                               CIEInitialRandomConstant(inputs.mMinValue, inputs.mMaxValue));
  }
  const CElementTypeInt a(inputs.mMin);
  const CElementTypeInt b(inputs.mMax);
  return CElementTypeInt(new ("NA", nullptr) CIEInitialRandom(a, b));
}

} // namespace

CElementTypeInt CParticleDataFactory::GetIntElement(CBuildContext& ctx, CInputStream& in) {
  const uint id = in.ReadUint32();
  return GetIntElement(ctx, id, in);
}

CElementTypeInt CParticleDataFactory::GetIntElement(CBuildContext& ctx, const uint& id,
                                                    CInputStream& in) {
  switch (id) {
  case 'ABS_': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEAbsoluteValue(a));
  }
  case 'ADD_': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEAdd(a, b));
  }
  case 'BNID': {
    const CStringHashedCase name(ReadName(in));
    const bool canMirror = GetBool(in);
    return CElementTypeInt(new ("NA", nullptr) CIEBoneIndex(name, canMirror));
  }
  case 'CHAN': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    CElementTypeInt c = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIETimeChain(a, b, c));
  }
  case 'CLMP': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    CElementTypeInt c = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEClamp(a, b, c));
  }
  case 'CNST':
    return CElementTypeInt(new ("NA", nullptr) CIEConstant(in.ReadInt32()));
  case 'DETH': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEDeath(a, b));
  }
  case 'DIVD': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEDivide(a, b));
  }
  case 'DPVI': {
    const CGuid guid(in);
    const NEvaluator::SAddVarAddress address(NEvaluator::kVC_System, NEvaluator::kVT_Int, -1);
    const int fallback = GetIntElementAsConst(rstl::string_l("Fallback"), ctx, in, 0);
    CIEParentAdditionalValue* const element =
        new ("NA", nullptr) CIEParentAdditionalValue(address, fallback);
    ctx.AddDirectParentExtVarRef(element, guid);
    return CElementTypeInt(element);
  }
  case 'FIAT': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    CElementTypeInt c = ReadIntElement(ctx, in);
    const bool loop = GetBool(in);
    return CElementTypeInt(new ("NA", nullptr) CIEFrameIndexFromAnimationTime(a, b, c, loop));
  }
  case 'GAPC':
    return CElementTypeInt(new ("NA", nullptr) CIEGetParticleCountRecursiveGeneric());
  case 'GEMT':
    return CElementTypeInt(new ("NA", nullptr) CIEEmitterTime());
  case 'GTCP':
    return CElementTypeInt(new ("NA", nullptr) CIEGetTotalCreatedParticleCount());
  case 'ILPT': {
    CElementTypeReal lifetime(new ("NA", nullptr)
                                  CREParticleLifetime(ctx.GetDefaultVarContextTime()));
    CElementTypeReal factor = GetIntAsReal(ctx, in, 0.01f);
    IElement* product;
    float value;
    if (TakeConstant(factor, value)) {
      product = new ("NA", nullptr) CREMultiplyAddConstant(lifetime, value, 0.5f);
    } else {
      CElementTypeReal half(new ("NA", nullptr) CREConstant(0.5f));
      product = new ("NA", nullptr) CREMultiplyAdd(lifetime, factor, half);
    }
    return CElementTypeInt(new ("NA", nullptr) CIERealToInt(CElementTypeReal(product)));
  }
  case 'IMPL': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEImpulse(a));
  }
  case 'IRND':
    return CElementTypeInt(ReadInitialRandom(ctx, in).get());
  case 'ISWT': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEInitialSwitch(a, b));
  }
  case 'KYWS':
  case 'KEWS':
    return CElementTypeInt(ReadWholeSwooshKeyframes< CIEKeyframeWholeSwoosh >(ctx, in));
  case 'KYFD':
  case 'KEYF':
    return CElementTypeInt(ReadKeyframes< CIEKeyframeInput >(ctx, in, NEvaluator::kVT_Int));
  case 'KPIN': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEKeepInitial(a));
  }
  case 'MODU': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEModulus(a, b));
  }
  case 'MPRD': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    int min;
    if (a.get() != nullptr && a->IsConstant(nullptr) && a->GetConstValue(min)) {
      IElement* element = nullptr;
      int max;
      if (min <= 0) {
        element = new ("NA", nullptr) CIERandom2();
      } else if (b.get() != nullptr && b->IsConstant(nullptr) && b->GetConstValue(max)) {
        element = new ("NA", nullptr) CIERandomConstant(min, max);
      }
      if (element != nullptr) {
        delete a.get();
        delete b.get();
        return CElementTypeInt(element);
      }
    }
    return CElementTypeInt(new ("NA", nullptr) MPT_CIERandom(a, b));
  }
  case 'MULT': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEMultiply(a, b));
  }
  case 'PAP0':
    return CElementTypeInt(
        ctx.NodeVarBuilder()->AddRefVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Int, 0));
  case 'PAP1':
    return CElementTypeInt(
        ctx.NodeVarBuilder()->AddRefVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Int, 1));
  case 'PAP2':
    return CElementTypeInt(
        ctx.NodeVarBuilder()->AddRefVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Int, 2));
  case 'PAP3':
    return CElementTypeInt(
        ctx.NodeVarBuilder()->AddRefVar(NEvaluator::kVC_Particle, NEvaluator::kVT_Int, 3));
  case 'PCRT':
    return CElementTypeInt(new ("NA", nullptr) CIEParticleCreationTime());
  case 'PDET':
    return CElementTypeInt(new ("NA", nullptr) CIEParticleDeathTime());
  case 'PELT':
    return CElementTypeInt(new ("NA", nullptr) CIEElapsedTicks(NEvaluator::EVarContextTime(1)));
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
    return CElementTypeInt(ctx.SystemVarBuilder()->AddRefVar(
        NEvaluator::kVC_System, NEvaluator::kVT_Int, int(id - 'PSA0')));
  case 'PSI0':
  case 'PSI1':
    return CElementTypeInt(ctx.SystemVarBuilder()->AddRefVar(
        NEvaluator::kVC_System, NEvaluator::kVT_Int, int(id - 'PSI0')));
  case 'PULS': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    CElementTypeInt c = ReadIntElement(ctx, in);
    CElementTypeInt d = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIEPulse(a, b, c, d));
  }
  case 'RAND':
    return CElementTypeInt(ReadRandom(ctx, in).get());
  case 'RTOI': {
    CElementTypeReal a = GetRealMultiply(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIERealToInt(a));
  }
  case 'S2T_': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIESecondsToTicks(a));
  }
  case 'SELT':
    return CElementTypeInt(new ("NA", nullptr) CIEElapsedTicks(NEvaluator::EVarContextTime(0)));
  case 'SLCT':
    return CElementTypeInt(ReadSelection< CIESelection >(ctx, in, ReadIntElement));
  case 'SPAI': {
    const uchar index = in.ReadUint8();
    const int fallback = GetIntElementAsConst(rstl::string_l("Fallback"), ctx, in, 0);
    const NEvaluator::SAddVarAddress address = ParentAddress(NEvaluator::kVT_Int, index);
    CIEParentAdditionalValue* const element =
        new ("NA", nullptr) CIEParentAdditionalValue(address, fallback);
    ctx.AddParentAddlVarRef(element);
    return CElementTypeInt(element);
  }
  case 'SUB_': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIESubtract(a, b));
  }
  case 'PTAV':
  case 'SBAV':
  case 'SYAV':
    return CElementTypeInt(ReadAdditionalVar(ctx, in, id, NEvaluator::kVT_Int));
  case 'TPVI': {
    const CGuid guid(in);
    const NEvaluator::SAddVarAddress address(NEvaluator::kVC_System, NEvaluator::kVT_Int, -1);
    const int fallback = GetIntElementAsConst(rstl::string_l("Fallback"), ctx, in, 0);
    CIETopmostAdditionalValue* const element =
        new ("NA", nullptr) CIETopmostAdditionalValue(address, fallback);
    ctx.AddTopmostParentExtVarRef(element, guid);
    return CElementTypeInt(element);
  }
  case 'TSCL': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeInt(new ("NA", nullptr) CIETimescale(a));
  }
  case 'KESP':
  case 'KEYD':
  case 'KEYE':
  case 'KEYP':
  case 'KYPD':
  case 'KYSP':
    return CElementTypeInt(CIEKeyframeEmitter::LoadFromStream(in));
  case 'VARI':
    return CElementTypeInt(ReadDeclaredVar(ctx, in, kPVT_Int32));
  default:
    return CElementTypeInt(nullptr);
  }
}
