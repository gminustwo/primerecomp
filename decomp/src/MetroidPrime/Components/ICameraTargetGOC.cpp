#include "MetroidPrime/Components/ICameraTargetGOC.hpp"

#include "MetroidPrime/ScriptLoader/SLdrCappedCylinderShapeData.hpp"

rstl::optional_object< CAABox >
ICameraTargetGOC::BuildOptionalBounds(const ICameraTargetGOC& target,
                                      const SLdrCappedCylinderShapeData& shape) {
  const CVector3f extent(shape.mRadius, shape.mLength * 0.5f, shape.mRadius);
  return CAABox(shape.mOffset - extent, shape.mOffset + extent);
}

ICameraTargetGOC::ICameraTargetGOC(SGOComponentInfo& info) : CGameObjectComponent(info) {}

ICameraTargetGOC::~ICameraTargetGOC() {}

COMPONENT_INTERFACE_SOURCE(ICameraTargetGOC, 0x7aa90231)
