#pragma once

#include "Kyoto/Animation/CAnimRenderData.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CTransform4f.hpp"
#include "rstl/vector.hpp"

enum ESkinningMaterialDataInstanced : bool { kSMDI_No, kSMDI_Yes };

class CBaseSkinningMaterialData : public CMaterialData {
public:
  CBaseSkinningMaterialData(EMaterialDataId id, ESkinningMaterialDataInstanced instanced);
  bool IsInstanced() const;

private:
  ESkinningMaterialDataInstanced mInstanced;
};
CHECK_SIZEOF(CBaseSkinningMaterialData, 0x18);

// The bones a mesh is bent with: a character's, or some of its own.
class CSkinningMaterialData : public CBaseSkinningMaterialData {
public:
  CSkinningMaterialData(EMaterialDataId id, int bones);
  ~CSkinningMaterialData() override;

  void SetCharRenderData(const CAnimRenderDataRef& data);
  inline const CAnimRenderDataRef& GetCharRenderData() const { return mCharRenderData; }

  inline int GetBoneCount() const {
    return mCharRenderData.Get() != nullptr ? mCharRenderData.Get()->GetBoneCount() : mBones.size();
  }
  inline const CTransform4f* GetBones() const {
    return mCharRenderData.Get() != nullptr ? mCharRenderData.Get()->GetBones() : mBones.data();
  }

private:
  CAnimRenderDataRef mCharRenderData;
  rstl::vector< CTransform4f > mBones;
};
CHECK_SIZEOF(CSkinningMaterialData, 0x30);

// Those of several meshes that are drawn together.
class CSkinningMaterialDataInstances : public CBaseSkinningMaterialData {
public:
  CSkinningMaterialDataInstances(EMaterialDataId id);
  ~CSkinningMaterialDataInstances() override;

  void SetSkinningDataRange(const CSkinningMaterialData* const* begin,
                            const CSkinningMaterialData* const* end);
  const CSkinningMaterialData* const* GetSkinningDataBegin() const;
  const CSkinningMaterialData* const* GetSkinningDataEnd() const;

private:
  const CSkinningMaterialData* const* mBegin;
  const CSkinningMaterialData* const* mEnd;
};
CHECK_SIZEOF(CSkinningMaterialDataInstances, 0x28);
