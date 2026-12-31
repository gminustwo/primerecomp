#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Particles/CModVectorElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

CElementTypeVelocityMod CParticleDataFactory::GetModVectorElement(CBuildContext& ctx,
                                                                  CInputStream& in) {
  switch (in.ReadUint32()) {
  case 'BNCE': {
    CElementTypeVector point = GetVectorElement(ctx, in);
    CVector3f axis(0.0f, 1.0f, 0.0f);
    const CElementTypeVector element = GetVectorElement(ctx, in);
    LoadConstant(rstl::string_l("CMVEBounce_Axis"), element, axis);
    CElementTypeReal restitution = GetRealElement(ctx, in);
    CElementTypeReal friction = GetRealElement(ctx, in);
    const bool dies = GetBool(in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVEBounce(
        point, static_cast< const CUnitVector3f& >(axis), restitution, friction, dies));
  }
  case 'BOXV': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeVector size = GetVectorElement(ctx, in);
    CElementTypeVelocityMod mod = GetModVectorElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVEBoxVolume(center, size, mod));
  }
  case 'CHAN': {
    CElementTypeVelocityMod first = GetModVectorElement(ctx, in);
    CElementTypeVelocityMod second = GetModVectorElement(ctx, in);
    CElementTypeInt frames = ReadIntElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVETimeChain(first, second, frames));
  }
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
      IElement* const element =
          new ("NA", nullptr) CMVEFastConstant(CVector3f(xValue, yValue, zValue));
      delete x.get();
      delete y.get();
      delete z.get();
      return CElementTypeVelocityMod(element);
    }
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVEConstant(x, y, z));
  }
  case 'CRLN': {
    CElementTypeVector noise = GetVectorElement(ctx, in);
    const uchar mode = in.ReadUint8();
    CElementTypeReal blend = GetRealElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVECurlNoise(noise, blend, mode));
  }
  case 'EMPL': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeReal strength = GetRealElement(ctx, in);
    CElementTypeReal range = GetRealElement(ctx, in);
    CElementTypeReal killRange = GetRealElement(ctx, in);
    const bool kills = GetBool(in);
    return CElementTypeVelocityMod(
        new ("NA", nullptr) CMVEExponentialImplosion(center, strength, range, killRange, kills));
  }
  case 'EXPL': {
    CElementTypeReal speed = GetRealElement(ctx, in);
    CElementTypeReal factor = GetRealElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVEExplode(speed, factor));
  }
  case 'GRAV': {
    CElementTypeVector acceleration = GetVectorElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVEGravity(acceleration));
  }
  case 'IMPL': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeReal strength = GetRealElement(ctx, in);
    CElementTypeReal range = GetRealElement(ctx, in);
    CElementTypeReal killRange = GetRealElement(ctx, in);
    const bool kills = GetBool(in);
    return CElementTypeVelocityMod(new ("NA", nullptr)
                                       CMVEImplosion(center, strength, range, killRange, kills));
  }
  case 'LMPL': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeReal strength = GetRealElement(ctx, in);
    CElementTypeReal range = GetRealElement(ctx, in);
    CElementTypeReal killRange = GetRealElement(ctx, in);
    const bool kills = GetBool(in);
    return CElementTypeVelocityMod(
        new ("NA", nullptr) CMVELinearImplosion(center, strength, range, killRange, kills));
  }
  case 'PULS': {
    CElementTypeInt first = ReadIntElement(ctx, in);
    CElementTypeInt second = ReadIntElement(ctx, in);
    CElementTypeVelocityMod firstMod = GetModVectorElement(ctx, in);
    CElementTypeVelocityMod secondMod = GetModVectorElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr)
                                       CMVEPulse(first, second, firstMod, secondMod));
  }
  case 'SPHV': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeReal radius = GetRealElement(ctx, in);
    CElementTypeVelocityMod mod = GetModVectorElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVESphereVolume(center, radius, mod));
  }
  case 'SPOS': {
    CElementTypeVector position = GetVectorElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVESetPosition(position));
  }
  case 'SWLC':
    // Not used anymore.
    delete GetRealElement(ctx, in).get();
    delete GetRealElement(ctx, in).get();
    return CElementTypeVelocityMod(nullptr);
  case 'SWRL': {
    CElementTypeVector center = GetVectorElement(ctx, in);
    CElementTypeVector axis = GetVectorElement(ctx, in);
    CElementTypeReal blend = GetRealElement(ctx, in);
    CElementTypeReal speed = GetRealElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVESwirl(center, axis, blend, speed));
  }
  case 'WIND': {
    CElementTypeVector velocity = GetVectorElement(ctx, in);
    CElementTypeReal factor = GetRealElement(ctx, in);
    return CElementTypeVelocityMod(new ("NA", nullptr) CMVEWind(velocity, factor));
  }
  default:
    return CElementTypeVelocityMod(nullptr);
  }
}
