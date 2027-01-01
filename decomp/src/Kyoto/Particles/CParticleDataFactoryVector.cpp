#include "Kyoto/CGuid.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "Kyoto/Particles/CVectorElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

namespace {

// Where the particle is, whatever kind of effect it is.
CElementTypeVector GetLocation(const CParticleDescription& description) {
  CElementTypeVector element(nullptr);
  switch (description.mType) {
  case NParticle::kPT_Element:
    element.reset(new ("NA", nullptr) CVEParticleSystemSpaceLocation_PART());
    break;
  case NParticle::kPT_Swoosh:
    element.reset(new ("NA", nullptr) CVEParticleSystemSpaceLocation_SWSH());
    break;
  default:
    element.reset(new ("NA", nullptr) CVEFastConstant(CVector3f(0.0f, 0.0f, 0.0f)));
    break;
  }
  return element;
}

inline CElementTypeVector ReadSystemVector(CBuildContext& ctx, int id) {
  return CElementTypeVector(
      ctx.SystemVarBuilder()->AddRefVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, id));
}

} // namespace

CElementTypeVector CParticleDataFactory::GetVectorElement(CBuildContext& ctx, CInputStream& in) {
  const uint id = in.ReadUint32();
  switch (id) {
  case 'ABS_': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEAbsoluteValue(a));
  }
  case 'ADD_': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEAdd(a, b));
  }
  case 'AEXT': {
    const rstl::string name = ReadName(in);
    const NEvaluator::SAddVarAddress address = FindNamedVar(name);
    if (address.mHasId) {
      return CElementTypeVector(
          ctx.VarBuilder(NEvaluator::EVarContext(address.mContext), 0xffff)->AddRefVar(address));
    }
    return CElementTypeVector(new ("NA", nullptr) CVEFastConstant(CVector3f(1.0f, 1.0f, 1.0f)));
  }
  case 'ANCM': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEAngleConeMinMax(a, b, c, d));
  }
  case 'ANCR': {
    CElementTypeRotation a = GetRotationElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEAngleCone(a, b, c, d));
  }
  case 'ANCV': {
    CElementTypeRotation rotation = GetRotationElement(ctx, in);
    CElementTypeReal minAngle = GetRealElement(ctx, in);
    CElementTypeReal maxAngle = GetRealElement(ctx, in);
    CElementTypeReal length = GetRealElement(ctx, in);
    CElementTypeInt angleSections = ReadIntElement(ctx, in);
    CElementTypeReal angleVariance = GetRealElement(ctx, in);
    CElementTypeInt aroundSections = ReadIntElement(ctx, in);
    CElementTypeReal aroundVariance = GetRealElement(ctx, in);
    const CSectionedElementData::NeedsShuffling shuffling = ReadShuffling(in);
    CVEAngleConeMinMaxWithVariance* const element = new ("NA", nullptr)
        CVEAngleConeMinMaxWithVariance(rotation, minAngle, maxAngle, length, angleSections,
                                       angleVariance, aroundSections, aroundVariance);
    IElement* counts[] = {angleSections.get(), aroundSections.get()};
    element->mSections.Init(ctx, counts, 2, shuffling);
    return CElementTypeVector(element);
  }
  case 'ANGC': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    CElementTypeReal e = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEAngleCone_Deprecated(a, b, c, d, e));
  }
  case 'BNPS': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEBonePosition(a));
  }
  case 'BNSC': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEBoneScale(a));
  }
  case 'CCLU': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    const CVector3f axis =
        ReadVectorAsConst(rstl::string_l("Axis"), ctx, in, CVector3f(1.0f, 1.0f, 1.0f));
    const int count = GetIntElementAsConst(rstl::string_l("NumClusters"), ctx, in, 1);
    CElementTypeReal spread = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVECircleCluster(center, axis, count, spread));
  }
  case 'CHAN': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeInt c = ReadIntElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVETimeChain(a, b, c));
  }
  case 'CIRC': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CVector3f axis =
        ReadVectorAsConst(rstl::string_l("CVECircle_Axis"), ctx, in, CVector3f(1.0f, 1.0f, 1.0f));
    axis.Normalize();
    CElementTypeReal startAngle = GetRealElement(ctx, in);
    CElementTypeReal speed = GetRealElement(ctx, in);
    CElementTypeReal radius = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr)
                                  CVECircle(center, axis, startAngle, speed, radius));
  }
  case 'CMPS':
    return CElementTypeVector(new ("NA", nullptr) CVECameraPositionInWorldSpace());
  case 'CNST': {
    const CElementTypeReal x = GetRealElement(ctx, in);
    const CElementTypeReal y = GetRealElement(ctx, in);
    const CElementTypeReal z = GetRealElement(ctx, in);
    float xValue;
    float yValue;
    float zValue;
    if (x.get() != nullptr && y.get() != nullptr && z.get() != nullptr && x->IsConstant(nullptr) &&
        y->IsConstant(nullptr) && z->IsConstant(nullptr) && x->GetConstValue(xValue) &&
        y->GetConstValue(yValue) && z->GetConstValue(zValue)) {
      delete z.get();
      delete y.get();
      delete x.get();
      return CElementTypeVector(new ("NA", nullptr)
                                    CVEFastConstant(CVector3f(xValue, yValue, zValue)));
    }
    return CElementTypeVector(new ("NA", nullptr) CVEConstant(x, y, z));
  }
  case 'CONE': {
    CVector3f axis(0.0f, 1.0f, 0.0f);
    const CElementTypeVector ray = GetVectorElement(ctx, in);
    LoadConstant(rstl::string_l("CVECone_Ray"), ray, axis);
    axis.Normalize();
    CElementTypeReal radius = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVECone(axis, radius));
  }
  case 'CRCV': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CVector3f axis = ReadVectorAsConst(rstl::string_l("CVECircleWithVariance_Axis"), ctx, in,
                                       CVector3f(1.0f, 1.0f, 1.0f));
    axis.Normalize();
    CElementTypeReal startAngle = GetRealElement(ctx, in);
    CElementTypeInt sections = ReadIntElement(ctx, in);
    CElementTypeReal variance = GetRealElement(ctx, in);
    CElementTypeReal radius = GetRealElement(ctx, in);
    const CSectionedElementData::NeedsShuffling shuffling = ReadShuffling(in);
    CVECircleWithVariance* const element = new ("NA", nullptr)
        CVECircleWithVariance(center, axis, startAngle, sections, variance, radius);
    element->mSections.Init(ctx, sections, shuffling);
    return CElementTypeVector(element);
  }
  case 'CRSS': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVECross(a, b));
  }
  case 'CTVC': {
    CElementTypeColor a = GetColorElement(ctx, in, NEvaluator::EVarContext(-1));
    return CElementTypeVector(new ("NA", nullptr) CVEColorToVector(a));
  }
  case 'CVEC': {
    CElementTypeBool a = GetBoolElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeVector c = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEConditional(a, b, c));
  }
  case 'DOML':
    return CElementTypeVector(new ("NA", nullptr) CVEDominantLightDirectionInWorldSpace());
  case 'DPVV': {
    const CGuid guid(in);
    const NEvaluator::SAddVarAddress address(NEvaluator::kVC_System, NEvaluator::kVT_Vector, -1);
    const CVector3f fallback =
        ReadVectorAsConst(rstl::string_l("Fallback"), ctx, in, CVector3f(1.0f, 1.0f, 1.0f));
    CVEParentAdditionalValue* const element =
        new ("NA", nullptr) CVEParentAdditionalValue(address, fallback);
    ctx.AddDirectParentExtVarRef(element, guid);
    return CElementTypeVector(element);
  }
  case 'EMRV':
    return CElementTypeVector(
        ctx.SystemVarBuilder()->AddRefVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0x16));
  case 'EXTS':
    return CElementTypeVector(ReadSystemVector(ctx, 10).get());
  case 'EXTT':
    return CElementTypeVector(ReadSystemVector(ctx, 0xb).get());
  case 'FV3F': {
    const float x = in.ReadReal32();
    const float y = in.ReadReal32();
    const float z = in.ReadReal32();
    return CElementTypeVector(new ("NA", nullptr) CVEFastConstant(CVector3f(x, y, z)));
  }
  case 'INTS': {
    IElement* const element =
        ctx.SystemVarBuilder()->AddRefVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0xc);
    ctx.AddAddlVarRefToPotentiallyRemap(static_cast< CElementAddVar* >(element));
    return CElementTypeVector(element);
  }
  case 'PSTR':
  case 'SLOC':
  case 'INTT': {
    IElement* const element =
        ctx.SystemVarBuilder()->AddRefVar(NEvaluator::kVC_System, NEvaluator::kVT_Vector, 0xd);
    ctx.AddAddlVarRefToPotentiallyRemap(static_cast< CElementAddVar* >(element));
    return CElementTypeVector(element);
  }
  case 'IRTV': {
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeRotation a = GetRotationElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEInvRotateVector(a, b));
  }
  case 'ISWT': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEInitialSwitch(a, b));
  }
  case 'KESP':
    return CElementTypeVector(new ("NA", nullptr) CVEKeyframeEmitter(in));
  case 'KYWS':
  case 'KEWS':
    return CElementTypeVector(ReadWholeSwooshKeyframes< CVEKeyframeWholeSwoosh >(ctx, in));
  case 'KEYE':
    return CElementTypeVector(new ("NA", nullptr) CVEKeyframeEmitter(in));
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
      return CElementTypeVector(new ("NA", nullptr)
                                    CVEKeyframeInput(ctx, in, loop, count, loopStart, start, rate));
    }
    return CElementTypeVector(new ("NA", nullptr) CNullElement(NEvaluator::kVT_Vector));
  }
  case 'KEYP':
    return CElementTypeVector(new ("NA", nullptr) CVEKeyframeEmitter(in));
  case 'KPIN': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEKeepInitial(a));
  }
  case 'LINV': {
    CElementTypeVector from = GetVectorElement(ctx, in);
    CElementTypeVector to = GetVectorElement(ctx, in);
    CElementTypeInt sections = ReadIntElement(ctx, in);
    CElementTypeReal variance = GetRealElement(ctx, in);
    const CSectionedElementData::NeedsShuffling shuffling = ReadShuffling(in);
    CVELineWithVariance* const element =
        new ("NA", nullptr) CVELineWithVariance(from, to, sections, variance);
    element->mSections.Init(ctx, sections, shuffling);
    return CElementTypeVector(element);
  }
  case 'MCBS': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) MPT_CVEConvertScaleToXLeftYUpZForward(a));
  }
  case 'MPAC': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    CElementTypeReal c = GetRealElement(ctx, in);
    CElementTypeReal d = GetRealElement(ctx, in);
    CElementTypeReal e = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) MPT_CVEAngleCone(a, b, c, d, e));
  }
  case 'MPCB': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) MPT_CVEConvertToXLeftYUpZForward(a));
  }
  case 'MPCN': {
    CElementTypeVector ray = GetVectorElement(ctx, in);
    CElementTypeReal radius = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) MPT_CVECone(ray, radius));
  }
  case 'MULT': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEMultiply(a, b));
  }
  case 'NDOF': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVESwooshSplineNodeOffset(a, b));
  }
  case 'NEXT': {
    const rstl::string name = ReadName(in);
    return CElementTypeVector(GetVectorElement(ctx, in).get());
  }
  case 'NORM': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVENormalizeVector(a));
  }
  case 'ORDR': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEOrderAfter(a, b));
  }
  case 'PAP1':
  case 'PAP2':
  case 'PAP3':
  case 'PAP4':
    return CElementTypeVector(ctx.NodeVarBuilder()->AddRefVar(
        NEvaluator::kVC_Particle, NEvaluator::kVT_Vector, int(id - 'PAP1')));
  case 'PESL': {
    const CElementTypeVector location = GetLocation(*ctx.mDescription);
    return CElementTypeVector(new ("NA", nullptr) CVEParticleEmitterSpaceLocation(location));
  }
  case 'PEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEProxyValue(a, index));
  }
  case 'PLCD':
    return CElementTypeVector(new ("NA", nullptr) CVEParticleLocationDelta());
  case 'PLCO':
    return CElementTypeVector(new ("NA", nullptr) CVEParticleOldLocation());
  case 'PLOC':
    return CElementTypeVector(GetLocation(*ctx.mDescription).get());
  case 'PNCV':
    return CElementTypeVector(new ("NA", nullptr) CVENormalizedCompensatedVelocity());
  case 'PSOF':
    return CElementTypeVector(new ("NA", nullptr) CVEInternalOrientationForward());
  case 'PSOR':
    return CElementTypeVector(new ("NA", nullptr) CVEInternalOrientationRight());
  case 'PSOU':
    return CElementTypeVector(new ("NA", nullptr) CVEInternalOrientationUp());
  case 'PULS': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    CElementTypeInt b = ReadIntElement(ctx, in);
    CElementTypeVector c = GetVectorElement(ctx, in);
    CElementTypeVector d = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEPulse(a, b, c, d));
  }
  case 'PVEL':
    switch (ctx.mDescription->mType) {
    case NParticle::kPT_Element:
      return CElementTypeVector(new ("NA", nullptr) CVEParticleVelocity_PART());
    case NParticle::kPT_Swoosh:
      return CElementTypeVector(new ("NA", nullptr) CVEParticleVelocity_SWSH());
    default:
      return CElementTypeVector(new ("NA", nullptr) CVEFastConstant(CVector3f(0.0f, 0.0f, 0.0f)));
    }
  case 'PWSL': {
    const CElementTypeVector location = GetLocation(*ctx.mDescription);
    return CElementTypeVector(new ("NA", nullptr) CVEParticleWorldSpaceLocation(location));
  }
  case 'RNDV': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVERandomVector(a));
  }
  case 'ROTV': {
    CElementTypeVector b = GetVectorElement(ctx, in);
    CElementTypeRotation a = GetRotationElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVERotateVector(a, b));
  }
  case 'RTOV': {
    CElementTypeReal a = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVERealToVector(a));
  }
  case 'SCLE': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEScale(a, b));
  }
  case 'SLCT':
    return CElementTypeVector(ReadSelection< CVESelection >(ctx, in, GetVectorElement));
  case 'SPAV': {
    const uchar index = in.ReadUint8();
    const CVector3f fallback =
        ReadVectorAsConst(rstl::string_l("Fallback"), ctx, in, CVector3f(0.0f, 0.0f, 0.0f));
    const NEvaluator::SAddVarAddress address = ParentAddress(NEvaluator::kVT_Vector, index);
    CVEParentAdditionalValue* const element =
        new ("NA", nullptr) CVEParentAdditionalValue(address, fallback);
    ctx.AddParentAddlVarRef(element);
    return CElementTypeVector(element);
  }
  case 'SPNT':
    return CElementTypeVector(ReadSystemVector(ctx, 0x14).get());
  case 'SPSS':
    return CElementTypeVector(ReadSystemVector(ctx, 0x13).get());
  case 'SUB_': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    CElementTypeVector b = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVESubtract(a, b));
  }
  case 'PTAV':
  case 'SBAV':
  case 'SYAV':
    return CElementTypeVector(ReadAdditionalVar(ctx, in, id, NEvaluator::kVT_Vector));
  case 'TPVV': {
    const CGuid guid(in);
    const NEvaluator::SAddVarAddress address(NEvaluator::kVC_System, NEvaluator::kVT_Vector, -1);
    const CVector3f fallback =
        ReadVectorAsConst(rstl::string_l("Fallback"), ctx, in, CVector3f(1.0f, 1.0f, 1.0f));
    CVETopmostAdditionalValue* const element =
        new ("NA", nullptr) CVETopmostAdditionalValue(address, fallback);
    ctx.AddTopmostParentExtVarRef(element, guid);
    return CElementTypeVector(element);
  }
  case 'VARV':
    return CElementTypeVector(ReadDeclaredVar(ctx, in, kPVT_Vector3));
  case 'VEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeVector(new ("NA", nullptr) CVEExternalValue(a, index));
  }
  case 'CPSS':
    return CElementTypeVector(SetupCameraInSystemSpaceEvaluator(ctx).release());
  case 'CRLN':
    return CElementTypeVector(ReadCurlNoiseVectorParticleEvaluator(ctx, in));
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
    return CElementTypeVector(ctx.SystemVarBuilder()->AddRefVar(
        NEvaluator::kVC_System, NEvaluator::kVT_Vector, int(id - 'PSA0')));
  default:
    return CElementTypeVector(nullptr);
  }
}
