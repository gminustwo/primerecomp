#pragma once

#include "types.h"

class CAABox;
class CTransform4f;

// The light that was computed in advance for points in space, however it is kept.
class IBakedLightingProbeStorage {
public:
  IBakedLightingProbeStorage();
  virtual ~IBakedLightingProbeStorage();
  virtual void SetTransform(const CTransform4f& xf) = 0;
  virtual bool HasData() const = 0;
  virtual CAABox GetLightProbeWorldBounds() const = 0;
  virtual const CTransform4f& GetWorldToStorageTransform() const = 0;
  virtual const CTransform4f& GetStorageToWorldTransform() const = 0;
};
CHECK_SIZEOF(IBakedLightingProbeStorage, 8);
