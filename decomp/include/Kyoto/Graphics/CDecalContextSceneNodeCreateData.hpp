#pragma once

#include "Kyoto/Graphics/CContextSceneNodeCreateData.hpp"
#include "types.h"

// What the nodes that hold marks are made from.
class CDecalContextSceneNodeCreateData : public CContextSceneNodeCreateData {
public:
  CDecalContextSceneNodeCreateData(const char* name, bool retriesGeometry);

  inline bool RetriesGeometry() const { return mRetriesGeometry; }

private:
  bool mRetriesGeometry; // asks again for the triangles below marks that had none
};
CHECK_SIZEOF(CDecalContextSceneNodeCreateData, 0x10);
