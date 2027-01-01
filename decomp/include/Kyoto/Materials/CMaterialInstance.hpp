#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/initializer_list.hpp"
#include "types.h"

// The data a thing is drawn with, from up to twenty places. A piece is taken from the first that has
// it: those at the top in order, then those at the bottom, which are kept from the end backwards.
class CMaterialInstance {
public:
  // How many there were, to go back to.
  struct SMaterialInstanceLinkState {
    ushort mTopCount;
    ushort mBottomCount;
  };

  inline CMaterialInstance() : mMaterial(kInvalidMaterialHandle), mState(), mParts() {}
  CMaterialInstance(const std::initializer_list< const CMaterialInstance* >& parts);
  CMaterialInstance(const std::initializer_list< const CMaterialInstanceData* >& parts);
  CMaterialInstance(const CMaterialInstance& other);
  CMaterialInstance(CMaterialInstance&& other);
  CMaterialInstance& operator=(const CMaterialInstance& other);
  CMaterialInstance& operator=(const CMaterialInstance&& other);

  void Append(const CMaterialInstance* other);
  void Append(const CMaterialInstanceData* data);
  void AppendBottom(const CMaterialInstanceData* data);
  void Prepend(const CMaterialInstanceData* data);
  void PrependBottom(const CMaterialInstanceData* data);

  // Only some of the data and flags. What the parts have isn't changed.
  CMaterialInstance MakeMaskedView(const TMaterialDataMask& data,
                                   const TMaterialFlags& flags) const;
  CMaterialInstance MakeViewWithoutMtrlType(uint handle) const;

  bool IsReady() const;
  bool IsMaterialDataReady(EMaterialDataId id, EMaterialDataType type) const;
  const CMaterialTextureData* GetTextureData(EMaterialDataId id) const;
  const CMaterialData* GetComplexData(EMaterialDataId id) const;
  const CMaterialData* GetDebugData(EMaterialDataId id) const;
  const CColor4f* GetColor(EMaterialDataId id) const;
  const float* GetScalar(EMaterialDataId id) const;
  const int* GetInt(EMaterialDataId id) const;
  const CVector4i* GetInt4(EMaterialDataId id) const;
  const CMatrix4f* GetMatrix4(EMaterialDataId id) const;
  CMaterialData* ComplexData(EMaterialDataId id);

  SMaterialInstanceLinkState GetState() const;
  void RestoreState(SMaterialInstanceLinkState state);
  void RecacheMaterialHandle();
  void RecacheMasks();

  inline TMaterialHandle GetMaterialHandle() const { return mMaterial; }
  inline TMaterialDataMask GetDataMask() const { return mDataMask; }
  inline const TMaterialDataMask& DataMask() const { return mDataMask; }
  inline TMaterialFlags GetFlags() const { return mFlags; }
  inline bool HasParts() const { return mState.mTopCount + mState.mBottomCount != 0; }

private:
  static const uint kMaxParts = 20;

  void CopyArrays(const CMaterialInstance& other);
  inline void AddFrom(const CMaterialInstanceData* data);

  TMaterialHandle mMaterial; // of the first part that has one
  TMaterialDataMask mDataMask;
  TMaterialFlags mFlags;
  SMaterialInstanceLinkState mState;
  TMaterialDataMask mPartMasks[kMaxParts];
  const CMaterialInstanceData* mParts[kMaxParts];
};
CHECK_SIZEOF(CMaterialInstance, 0x200);
