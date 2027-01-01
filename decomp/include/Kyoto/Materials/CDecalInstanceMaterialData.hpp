#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/vector.hpp"

struct SDecalInstanceDataPOD {
  inline SDecalInstanceDataPOD()
  : x0_(0.0f, 0.0f, 0.0f, 0.0f)
  , mTransform(CTransform4f::skIdentity)
  , x40_(0.0f, 0.0f, 0.0f, 0.0f)
  , x50_(0.0f, 0.0f, 0.0f, 0.0f) {}

  CVector4f x0_;
  CTransform4f mTransform;
  CVector4f x40_;
  CVector4f x50_;
};
CHECK_SIZEOF(SDecalInstanceDataPOD, 0x60);

struct SDecalInstanceData : public SDecalInstanceDataPOD {
  SDecalInstanceData();
};

class CDecalInstanceMaterialData : public CMaterialData {
public:
  CDecalInstanceMaterialData(EMaterialDataId id, uint maxInstances);
  ~CDecalInstanceMaterialData() override;

  inline uint GetInstanceCount() const { return mCount; }
  inline const SDecalInstanceDataPOD* GetInstances() const { return mInstances.data(); }
  inline SDecalInstanceDataPOD* Instances() { return mInstances.data(); }
  inline void ClearInstances() { mCount = 0; }
  inline uint AddInstance() { return ++mCount; } // how many there are now

private:
  rstl::vector< SDecalInstanceDataPOD > mInstances; // as many as there is room for
  uint mCount;                                      // of the ones in use
};
CHECK_SIZEOF(CDecalInstanceMaterialData, 0x28);
