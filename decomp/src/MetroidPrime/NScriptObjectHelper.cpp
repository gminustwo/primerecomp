#include "MetroidPrime/NScriptObjectHelper.hpp"

#include "MetroidPrime/CEntityGOC.hpp"
#include "MetroidPrime/CGameArea.hpp"
#include "MetroidPrime/CStateManager.hpp"
#include "MetroidPrime/IMP1EntityBaseGOC.hpp"
#include "MetroidPrime/SGenerateOptions.hpp"
#include "rstl/vector.hpp"

namespace NScriptObjectHelper {

template < typename T >
const TUniqueId LoadScriptObject(CStateManager& mgr, const T& maker, CGuid object, TUniqueId parent, ushort number,
                                 CVector3f offset, float f1, float f2, bool b) {
  const CEntityGOC* const entity = maker.EntityGOC();
  NGeneration::SGenerationInfo generation;
  generation.mSetId = entity->GetInstanceData().mEditorId;
  generation.mGeneratorId = maker.GetEntityUniqueId();
  generation.x14_ = number;
  NGeneration::SGenerateOptions options(generation, parent, entity->GetAreaTransform());
  options.mOffset = offset;
  options.mRotation = CEulerAngles::skIdentity;
  options.mMinScale = f1;
  options.mMaxScale = f2;
  options.mKeepRotation = b;
  options.mSetAreaTransform = false;
  rstl::vector< TUniqueId > made;
  made.reserve(1);
  rstl::vector< CGuid > objects;
  objects.reserve(1);
  objects.push_back(object);
  entity->GetArea()->GenerateScriptObjectSet(mgr, objects, CGameArea::TTransforms(), options,
                                             CGameArea::TGeneratedCallback(), made);
  return made.empty() ? kInvalidUniqueId : made.back();
}

template const TUniqueId LoadScriptObject(CStateManager&, const IMP1EntityBaseGOC&, CGuid, TUniqueId, ushort, CVector3f, float,
                                          float, bool);

} // namespace NScriptObjectHelper
