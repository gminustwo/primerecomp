#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"

class CGraphicsStorageBufferToken;

// What CFeatureStorageBuffer reads. The name is a guess.
class CStorageBufferMaterialData : public CMaterialData {
public:
  inline const CGraphicsStorageBufferToken* GetBuffer() const { return mBuffer; }

private:
  const CGraphicsStorageBufferToken* mBuffer;
};
