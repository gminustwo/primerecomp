#include "MetroidPrime/CUseConditionTarget.hpp"

#include "MetroidPrime/CEntityGOC.hpp"

const CTransform4f& CUseConditionTarget::GetTransform() const {
  return mTransform.valid() ? *mTransform : mEntity->Placement().mTransform;
}
