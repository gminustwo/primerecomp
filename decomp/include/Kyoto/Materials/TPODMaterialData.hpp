#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"

// Data of any type, passed to the shader as it is.
template < typename T >
class TPODMaterialData : public CPODMaterialData {
public:
  inline TPODMaterialData(EMaterialDataId id, const T& value) : CPODMaterialData(id), mValue(value) {}

  const void* GetData() const override { return &mValue; }
  uint GetDataLength() const override { return sizeof(T); }

  inline const T& Get() const { return mValue; }
  inline T& Get() { return mValue; }

private:
  T mValue;
};
