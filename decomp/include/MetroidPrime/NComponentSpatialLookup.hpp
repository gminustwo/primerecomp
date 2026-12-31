#pragma once

#include "Kyoto/CValueVersionId.hpp"
#include "MetroidPrime/TPrimitiveShapeList.hpp"
#include "rstl/ncrc_ptr.hpp"

class CComponentSpatialLookup;
class CTransform4f;
class CVector3f;

namespace NComponentSpatialLookup {

// A component's place in the lookup of its kind: it leaves with this.
class CComponentHandle {
public:
  CComponentHandle();
  CComponentHandle(rstl::ncrc_ptr< CComponentSpatialLookup > lookup, TUniqueId component,
                   TAreaId area);
  CComponentHandle(CComponentHandle&& other);
  ~CComponentHandle();
  CComponentHandle& operator=(CComponentHandle&& other);

  static CComponentHandle CreateInvalidHandle();

  void Update(const TPrimitiveShapeList* shapes, const CTransform4f& xf, const CVector3f& scale);
  void UpdateTransform(const CTransform4f& xf, const CVector3f& scale);

private:
  // The names are guesses.
  rstl::ncrc_ptr< CComponentSpatialLookup > mLookup;
  TUniqueId mComponent;
  TAreaId mArea;
};
CHECK_SIZEOF(CComponentHandle, 0x18);

} // namespace NComponentSpatialLookup
