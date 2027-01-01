#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "types.h"

class IObjectStore;

// What a CModConSceneNode is made from. The names of the fields are guesses.
class CModConSceneNodeCreateData : public CRenderSceneNodeCreateData {
public:
  CModConSceneNodeCreateData(const CRenderSceneNodeCreateData& base, IObjectStore* store, const CObjectId& modCon,
                             const CObjectId& requester, uint x30);

  IObjectStore* mStore;
  CObjectId mModCon;
  CObjectId mRequester;
  uint x30_;
};
CHECK_SIZEOF(CModConSceneNodeCreateData, 0x38);
