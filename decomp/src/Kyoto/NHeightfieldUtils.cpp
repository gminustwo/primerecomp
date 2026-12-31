#include "Kyoto/NHeightfieldUtils.hpp"

#include "Kyoto/Math/CUnitVector3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"

namespace NHeightfieldUtils {
CPlane get_heightfield_plane(const SSimpleHeightfieldData& data) {
  const CVector3f position = data.mTransform.GetColumn(3);
  const CUnitVector3f normal(data.mTransform.GetColumn(1));
  return CPlane(normal, CVector3f::Dot(position, normal));
}
} // namespace NHeightfieldUtils
