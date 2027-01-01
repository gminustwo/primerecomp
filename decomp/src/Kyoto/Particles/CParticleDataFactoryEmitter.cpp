#include "Kyoto/Particles/CEmitterElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

namespace {

template < typename E >
inline E* InitSections(CBuildContext& ctx, E* element, const CElementTypeInt& a,
                       const CElementTypeInt& b, CSectionedElementData::NeedsShuffling shuffling) {
  IElement* counts[] = {a.get(), b.get()};
  element->mSections.Init(ctx, counts, 2, shuffling);
  return element;
}

} // namespace

CElementTypeEmitter CParticleDataFactory::GetEmitterElement(CBuildContext& ctx, CInputStream& in,
                                                            bool& isKeyframed) {
  const uint id = in.ReadUint32();
  isKeyframed = false;
  const int was = ctx.xf0_;
  ctx.xf0_ = was | 1;
  IElement* element = nullptr;
  switch (id) {
  case 'ASPH': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeReal xBias = GetRealElement(ctx, in);
    CElementTypeReal yBias = GetRealElement(ctx, in);
    CElementTypeReal xAngle = GetRealElement(ctx, in);
    CElementTypeReal yAngle = GetRealElement(ctx, in);
    CElementTypeReal radius = GetRealElement(ctx, in);
    CElementTypeReal speed = GetRealElement(ctx, in);
    element = new ("NA", nullptr)
        CVEAngleSphere_Deprecated(center, radius, speed, xBias, yBias, xAngle, yAngle);
    break;
  }
  case 'ASPR': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeRotation rotation = GetRotationElement(ctx, in);
    CElementTypeReal xAngle = GetRealElement(ctx, in);
    CElementTypeReal yAngle = GetRealElement(ctx, in);
    CElementTypeReal radius = GetRealElement(ctx, in);
    CElementTypeReal speed = GetRealElement(ctx, in);
    element = new ("NA", nullptr) CVEAngleSphere(center, radius, speed, rotation, xAngle, yAngle);
    break;
  }
  case 'ASPV': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeRotation rotation = GetRotationElement(ctx, in);
    CElementTypeReal minAngle = GetRealElement(ctx, in);
    CElementTypeReal maxAngle = GetRealElement(ctx, in);
    CElementTypeInt sections = ReadIntElement(ctx, in);
    CElementTypeReal variance = GetRealElement(ctx, in);
    CElementTypeReal aroundAngle = GetRealElement(ctx, in);
    CElementTypeInt aroundSections = ReadIntElement(ctx, in);
    CElementTypeReal aroundVariance = GetRealElement(ctx, in);
    CElementTypeReal radius = GetRealElement(ctx, in);
    CElementTypeReal speed = GetRealElement(ctx, in);
    const CSectionedElementData::NeedsShuffling shuffling = ReadShuffling(in);
    element = InitSections(ctx,
                           new ("NA", nullptr) CVEAngleSphereWithVariance(
                               center, rotation, minAngle, maxAngle, sections, variance,
                               aroundAngle, aroundSections, aroundVariance, radius, speed),
                           sections, aroundSections, shuffling);
    break;
  }
  case 'CODE':
    isKeyframed = true;
    break;
  case 'ELPS': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeVector radii = GetVectorElement(ctx, in);
    CElementTypeVector rotation = GetVectorElement(ctx, in);
    CElementTypeReal speed = GetRealElement(ctx, in);
    const bool onSurface = GetBool(in);
    element = new ("NA", nullptr) CVEEllipsoid(center, radii, rotation, speed, onSurface);
    break;
  }
  case 'ELPV': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeVector radii = GetVectorElement(ctx, in);
    CElementTypeVector rotation = GetVectorElement(ctx, in);
    CElementTypeReal speed = GetRealElement(ctx, in);
    const bool onSurface = in.ReadBool();
    CElementTypeInt sections = ReadIntElement(ctx, in);
    CElementTypeReal variance = GetRealElement(ctx, in);
    CElementTypeInt aroundSections = ReadIntElement(ctx, in);
    CElementTypeReal aroundVariance = GetRealElement(ctx, in);
    const CSectionedElementData::NeedsShuffling shuffling = ReadShuffling(in);
    element = InitSections(ctx,
                           new ("NA", nullptr) CVEEllipsoidWithVariance(
                               center, radii, rotation, speed, onSurface, sections, variance,
                               aroundSections, aroundVariance),
                           sections, aroundSections, shuffling);
    break;
  }
  case 'PLNE': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CVector3f axis(0.0f, 1.0f, 0.0f);
    const CElementTypeVector axisElement = GetVectorElement(ctx, in);
    LoadConstant(rstl::string_l("CVEPlane_Axis"), axisElement, axis);
    CElementTypeVector velocity = GetVectorElement(ctx, in);
    CElementTypeReal xRange = GetRealElement(ctx, in);
    CElementTypeReal zRange = GetRealElement(ctx, in);
    float spreadAngle = 0.0f;
    const CElementTypeReal angleElement = GetRealElement(ctx, in);
    LoadConstant(rstl::string_l("CVEPlane_SpreadAngle"), angleElement, spreadAngle);
    element = new ("NA", nullptr) CVEPlane(center, axis, spreadAngle, velocity, xRange, zRange);
    break;
  }
  case 'PLNV': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    const CVector3f rotation = ReadVectorAsConst(rstl::string_l("CVEPlaneWithVariance_Orientation"),
                                                 ctx, in, CVector3f(0.0f, 0.0f, 0.0f));
    CElementTypeReal speed = GetRealElement(ctx, in);
    CElementTypeReal xRange = GetRealElement(ctx, in);
    CElementTypeReal zRange = GetRealElement(ctx, in);
    const float spreadAngle =
        ReadRealAsConst(rstl::string_l("CVEPlaneWithVariance_SpreadAngle"), ctx, in, 0.0f);
    CElementTypeInt xSections = ReadIntElement(ctx, in);
    CElementTypeReal xVariance = GetRealElement(ctx, in);
    CElementTypeInt zSections = ReadIntElement(ctx, in);
    CElementTypeReal zVariance = GetRealElement(ctx, in);
    const CSectionedElementData::NeedsShuffling shuffling = ReadShuffling(in);
    element =
        InitSections(ctx,
                     new ("NA", nullptr)
                         CVEPlaneWithVariance(center, rotation, speed, xRange, zRange, spreadAngle,
                                              xSections, xVariance, zSections, zVariance),
                     xSections, zSections, shuffling);
    break;
  }
  case 'SEMR':
    element = CEESimpleEmitter::LoadFromStream(ctx, in);
    break;
  case 'SLCT': {
    CElementTypeInt index = ReadIntElement(ctx, in);
    const int count = GetArraySize(in);
    CEESelection* const selection = new ("NA", nullptr) CEESelection(index, count);
    for (int i = 0; i < count; ++i) {
      bool isOneKeyframed;
      selection->Add(GetEmitterElement(ctx, in, isOneKeyframed));
    }
    element = selection;
    break;
  }
  case 'SPHE': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeReal radius = GetRealElement(ctx, in);
    CElementTypeReal speed = GetRealElement(ctx, in);
    element = new ("NA", nullptr) CVESphere(center, radius, speed);
    break;
  }
  case 'SPEV': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeReal radius = GetRealElement(ctx, in);
    CElementTypeReal speed = GetRealElement(ctx, in);
    CElementTypeInt sections = ReadIntElement(ctx, in);
    CElementTypeReal variance = GetRealElement(ctx, in);
    CElementTypeInt aroundSections = ReadIntElement(ctx, in);
    CElementTypeReal aroundVariance = GetRealElement(ctx, in);
    const CSectionedElementData::NeedsShuffling shuffling = ReadShuffling(in);
    element = InitSections(ctx,
                           new ("NA", nullptr)
                               CVESphereWithVariance(center, radius, speed, sections, variance,
                                                     aroundSections, aroundVariance),
                           sections, aroundSections, shuffling);
    break;
  }
  default:
    break;
  }
  const CElementTypeEmitter result(element);
  ctx.xf0_ = was;
  return result;
}
