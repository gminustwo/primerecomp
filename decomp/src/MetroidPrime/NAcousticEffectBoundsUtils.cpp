#include "MetroidPrime/NAcousticEffectBoundsUtils.hpp"

#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/NTouchableUtils.hpp"
#include "MetroidPrime/ScriptLoader/SLdrAcousticEffectBounds.hpp"
#include "MetroidPrime/ScriptLoader/SLdrIPrimitiveShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CAABoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCappedCylinderShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CCapsuleShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/COBBoxShapeData.hpp"
#include "MetroidPrime/Typedefs/PrimitiveShapeData/CSphereShapeData.hpp"

namespace NAcousticEffectBoundsUtils {

rstl::vector< NAxal::SAcousticShape > GetAcousticBounds(const SLdrAcousticEffectBounds& bounds, const CTransform4f& xf,
                                                        const CVector3f& scale) {
  rstl::vector< NAxal::SAcousticShape > shapes;
  shapes.reserve(ulong(long(bounds.x10_.size())));
  const NTouchableUtils::SShapeTransformData where(xf, scale, CVector3f::skZeroVector);
  for (const rstl::rc_ptr< SLdrIPrimitiveShapeData >& data : bounds.x10_) {
    if (data.get() == nullptr) {
      continue;
    }
    switch (uint(data->GetTypedefInterfaceType())) {
    case 0x80da4f71: {
      const CAABoxShapeData shape((rstl::rc_ptr< STypedefInterfaceProperties >(data)));
      shapes.emplace_back(NTouchableUtils::TransformedCAABoxFromCAABoxShapeData(shape, where), xf);
      break;
    }
    case 0xcef3fcf1: {
      const COBBoxShapeData shape((rstl::rc_ptr< STypedefInterfaceProperties >(data)));
      shapes.emplace_back(NTouchableUtils::TransformedCOBBoxFromOBBoxShapeData(shape, where));
      break;
    }
    case 0x6c7e0ae: {
      const CCappedCylinderShapeData shape((rstl::rc_ptr< STypedefInterfaceProperties >(data)));
      shapes.emplace_back(NTouchableUtils::TransformedCCappedCylinderFromCappedCylinderShapeData(shape, where));
      break;
    }
    case 0x32fa4c2d: {
      const CCapsuleShapeData shape((rstl::rc_ptr< STypedefInterfaceProperties >(data)));
      shapes.emplace_back(NTouchableUtils::TransformedCCapsuleFromCapsuleShapeData(shape, where));
      break;
    }
    case 0x6ede23e6: {
      const CSphereShapeData shape((rstl::rc_ptr< STypedefInterfaceProperties >(data)));
      shapes.emplace_back(NTouchableUtils::TransformedSphereFromSphereShapeData(shape, where), xf);
      break;
    }
    }
  }
  return shapes;
}

} // namespace NAcousticEffectBoundsUtils
