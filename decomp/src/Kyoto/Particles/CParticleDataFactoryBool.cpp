#include "Kyoto/Particles/CBoolElement.hpp"
#include "Kyoto/Particles/NParticleDataFactoryUtils.hpp"

using namespace NParticleDataFactoryUtils;

CElementTypeBool CParticleDataFactory::GetBoolElement(CBuildContext& ctx, CInputStream& in) {
  switch (in.ReadUint32()) {
  case 'CHAR': {
    CElementTypeInt a = ReadIntElement(ctx, in);
    return CElementTypeBool(new ("NA", nullptr) CBECharacterBool(a));
  }
  case 'CNST':
    return CElementTypeBool(new ("NA", nullptr) CBEConstant(in.ReadBool()));
  case 'EQUL': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeBool(new ("NA", nullptr) CBERealEqual(a, b));
  }
  case 'LNOT': {
    CElementTypeBool a = GetBoolElement(ctx, in);
    return CElementTypeBool(new ("NA", nullptr) CBENot(a));
  }
  case 'LTHN': {
    CElementTypeReal a = GetRealElement(ctx, in);
    CElementTypeReal b = GetRealElement(ctx, in);
    return CElementTypeBool(new ("NA", nullptr) CBERealLessThan(a, b));
  }
  case 'MIRR':
    return CElementTypeBool(new ("NA", nullptr) CBEMirrored());
  case 'NEXT': {
    const rstl::string name = ReadName(in);
    return GetBoolElement(ctx, in);
  }
  case 'NORM': {
    CElementTypeVector a = GetVectorElement(ctx, in);
    return CElementTypeBool(new ("NA", nullptr) CBENormalizeable(a));
  }
  case 'PEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeBool a = GetBoolElement(ctx, in);
    return CElementTypeBool(new ("NA", nullptr) CBEProxyValue(a, index));
  }
  case 'VEXT': {
    const int index = GetIntElementAsConst(rstl::string_l("ExternalVarIdx"), ctx, in, 0);
    CElementTypeBool a = GetBoolElement(ctx, in);
    return CElementTypeBool(new ("NA", nullptr) CBEExternalValue(a, index));
  }
  default:
    return CElementTypeBool(nullptr);
  }
}
