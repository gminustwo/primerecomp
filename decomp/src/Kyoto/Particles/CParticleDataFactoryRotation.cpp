#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CQuaternion.hpp"
#include "Kyoto/Particles/CRotationElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

namespace {

inline CElementTypeRotation ReadSystemRotation(CBuildContext& ctx, int id) {
  return CElementTypeRotation(
      ctx.SystemVarBuilder()->AddRefVar(NEvaluator::kVC_System, NEvaluator::kVT_Rotation, id));
}

} // namespace

CElementTypeRotation CParticleDataFactory::GetRotationElement(CBuildContext& ctx,
                                                              CInputStream& in) {
  const uint id = in.ReadUint32();
  switch (id) {
  case 'BNRT': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CEBoneRotation(a));
  }
  case 'CMRT':
    return CElementTypeRotation(new ("NA", nullptr) CERotationFromCamera());
  case 'CNST':
    return CElementTypeRotation(new ("NA", nullptr) CERotationConst(CQuaternion(in)));
  case 'CROT': {
    CElementTypeBool a = GetBoolElement(ctx, in);
    CElementTypeRotation b = GetRotationElement(ctx, in);
    CElementTypeRotation c = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationConditional(a, b, c));
  }
  case 'EXTR':
    return CElementTypeRotation(ReadSystemRotation(ctx, 10).get());
  case 'RLCL':
  case 'RSYS':
  case 'INTR': {
    IElement* const element =
        ctx.SystemVarBuilder()->AddRefVar(NEvaluator::kVC_System, NEvaluator::kVT_Rotation, 0xb);
    ctx.AddAddlVarRefToPotentiallyRemap(static_cast< CElementAddVar* >(element));
    return CElementTypeRotation(element);
  }
  case 'ISWT': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    CElementTypeRotation b = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationInitialSwitch(a, b));
  }
  case 'KPIN': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationKeepInitial(a));
  }
  case 'MPCB': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) MPT_CERotationConvertToXLeftYUpZForward(a));
  }
  case 'MPRE': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationEulerXYZ(a, b, c));
  }
  case 'NEXT': {
    const rstl::string name = ReadName(in);
    return CElementTypeRotation(GetRotationElement(ctx, in).get());
  }
  case 'PAP1':
  case 'PAP0':
    return CElementTypeRotation(ctx.NodeVarBuilder()->AddRefVar(
        NEvaluator::kVC_Particle, NEvaluator::kVT_Rotation, int(id - 'PAP0')));
  case 'PEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeRotation a = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationProxyValue(a, index));
  }
  case 'RADD': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    CElementTypeRotation b = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationAdd(a, b));
  }
  case 'RADN': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    CElementTypeRotation b = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationNegAdd(a, b));
  }
  case 'RAXY': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeRotation fallback = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationFromAxis(
        a, b, fallback, CERotationFromAxis::EAxisPair(0), CERotationFromAxis::ERotAxis(0),
        CERotationFromAxis::ERotAxis(1)));
  }
  case 'RAXZ': {
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeRotation fallback = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationFromAxis(
        a, b, fallback, CERotationFromAxis::EAxisPair(2), CERotationFromAxis::ERotAxis(0),
        CERotationFromAxis::ERotAxis(2)));
  }
  case 'RAYX': {
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeRotation fallback = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationFromAxis(
        a, b, fallback, CERotationFromAxis::EAxisPair(0), CERotationFromAxis::ERotAxis(1),
        CERotationFromAxis::ERotAxis(0)));
  }
  case 'RAYZ': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeRotation fallback = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationFromAxis(
        a, b, fallback, CERotationFromAxis::EAxisPair(1), CERotationFromAxis::ERotAxis(1),
        CERotationFromAxis::ERotAxis(2)));
  }
  case 'RAZX': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeRotation fallback = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationFromAxis(
        a, b, fallback, CERotationFromAxis::EAxisPair(2), CERotationFromAxis::ERotAxis(2),
        CERotationFromAxis::ERotAxis(0)));
  }
  case 'RAZY': {
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeRotation fallback = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationFromAxis(
        a, b, fallback, CERotationFromAxis::EAxisPair(1), CERotationFromAxis::ERotAxis(2),
        CERotationFromAxis::ERotAxis(1)));
  }
  case 'REUL': {
    CElementTypeReal x = GetRealElement(ctx, in);
    CElementTypeReal y = GetRealElement(ctx, in);
    CElementTypeReal z = GetRealElement(ctx, in);
    const CERotationEuler::ERotationOrder order = CERotationEuler::ERotationOrder(in.ReadUint8());
    return CElementTypeRotation(new ("NA", nullptr) CERotationEuler(x, y, z, order));
  }
  case 'RINV': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationInverse(a));
  }
  case 'RSBN': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    CElementTypeRotation b = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationNegSub(a, b));
  }
  case 'RSUB': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    CElementTypeRotation b = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationSub(a, b));
  }
  case 'RSYX':
    return CElementTypeRotation(ReadSystemRotation(ctx, 0xc).get());
  case 'SLCT':
    return CElementTypeRotation(ReadSelection< CERotationSelection >(ctx, in, GetRotationElement));
  case 'SPAR': {
    const uchar index = in.ReadUint8();
    const CQuaternion fallback = ReadRotationAsConst(rstl::string_l("Fallback"), ctx, in,
                                                     CQuaternion(1.0f, 0.0f, 0.0f, 0.0f));
    const NEvaluator::SAddVarAddress address = ParentAddress(NEvaluator::kVT_Rotation, index);
    CERotationParentAdditionalValue* const element =
        new ("NA", nullptr) CERotationParentAdditionalValue(address, fallback);
    ctx.AddParentAddlVarRef(element);
    return CElementTypeRotation(element);
  }
  case 'SPNR':
    return CElementTypeRotation(ReadSystemRotation(ctx, 0xe).get());
  case 'PTAV':
  case 'SBAV':
  case 'SYAV':
    return CElementTypeRotation(ReadAdditionalVar(ctx, in, id, NEvaluator::kVT_Rotation));
  case 'VARR':
    return CElementTypeRotation(ReadDeclaredVar(ctx, in, kPVT_Rotation));
  case 'VEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeRotation a = GetRotationElement(ctx, in);
    return CElementTypeRotation(new ("NA", nullptr) CERotationExternalValue(a, index));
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
    return CElementTypeRotation(ctx.SystemVarBuilder()->AddRefVar(
        NEvaluator::kVC_System, NEvaluator::kVT_Rotation, int(id - 'PSA0')));
  default:
    return CElementTypeRotation(nullptr);
  }
}
