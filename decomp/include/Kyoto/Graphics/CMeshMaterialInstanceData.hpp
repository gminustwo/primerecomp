#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CMaterialData;

extern const CGuid skUnknownMaterialId;

// What the data sources of a model add to one of its materials, while the list of all of them is being made.
class CMeshMaterialInstanceDataFramework {
public:
  CMeshMaterialInstanceDataFramework();
  void AddMaterialData(const CMaterialData* data);

  inline const rstl::reserved_vector< const CMaterialData*, 6 >& GetMaterialData() const { return mMaterialData; }

private:
  rstl::reserved_vector< const CMaterialData*, 6 > mMaterialData;
};
CHECK_SIZEOF(CMeshMaterialInstanceDataFramework, 0x38);

// The same when it is done: a part of a list that all of the model's materials share.
class CMeshMaterialInstanceData : public CMaterialInstanceData_MaterialDataInterface {
public:
  inline CMeshMaterialInstanceData()
  : CMaterialInstanceData_MaterialDataInterface(skUnknownMaterialId, TMaterialFlags())
  , mMaterialData(nullptr)
  , mFirst(0)
  , mCount(0) {}
  CMeshMaterialInstanceData(const rstl::vector< const CMaterialData* >* materialData, ushort first, ushort count);
  ~CMeshMaterialInstanceData() override {}
  bool IsReady() const override { return true; }
  const CMaterialData* GetMaterialData(EMaterialDataId id, EMaterialDataType type) const override;

  void SetExclusionMask(TMaterialDataMask excluded);

  inline const TMaterialDataMask& ExclusionMask() const { return mExcluded; }

private:
  TMaterialDataMask mAllData; // with what is left out
  TMaterialDataMask mExcluded;
  const rstl::vector< const CMaterialData* >* mMaterialData;
  ushort mFirst;
  ushort mCount;
};
CHECK_SIZEOF(CMeshMaterialInstanceData, 0x50);
