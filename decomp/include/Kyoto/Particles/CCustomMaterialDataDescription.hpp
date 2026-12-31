#pragma once

#include "Kyoto/Alloc/vector_pooled_pod.hpp"
#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

// The variables of an effect that a material of its own reads. The names of the members are guesses.
class CCustomMaterialDataDescription : public IElement {
public:
  // Where a variable goes: the effect's into the material's data, a particle's into what comes with each one.
  struct SPackingData {
    void InitFromStream(NEvaluator::EVarContext context, CBuildContext& ctx, CInputStream& in);

    union {
      struct {
        EMaterialDataId mId;
        uchar mColor; // which one of the colors that numbers and vectors share
        uchar mColorComponent;
      };
      struct {
        uchar mSlot; // four numbers each
        uchar mSlotComponent;
        uchar x2_;
      };
    };
  };
  struct SVariable {
    NEvaluator::SAddVarAddress mAddress;
    SPackingData mPacking;
  };

  CCustomMaterialDataDescription(NEvaluator::EVarContext context, CBuildContext& ctx,
                                 CInputStream& in);
  ~CCustomMaterialDataDescription() override;

  void FinalizeRef(CBuildContext& ctx) override;

  int CountNumInstancingSlots(const CBuildContext& ctx) const;
  rstl::single_ptr< CMaterialInstanceData > BuildUniformMaterialData(const NEvaluator::CVarContext& ctx,
                                                                     const CMaterialInstanceData* material) const;
  void FillInUniformMaterialData(const NEvaluator::CVarContext& ctx, CMaterialInstanceData& data) const;
  void FillInInstanceMaterialData(NEvaluator::CVarContext& ctx, int count, uint slotCount, int varCount, float* vars,
                                  vector_pooled_pod< float, IAllocator::ECategory(15) >& out) const;
  void FillInInstanceMaterialData_Electric2(NEvaluator::CVarContext& ctx, const uint* bolts, int boltCount,
                                            int nodeCount, uint slotCount, int varCount, float* vars,
                                            vector_pooled_pod< float, IAllocator::ECategory(15) >& out) const;
  void CopyAdditionalVariablesToInstanceData(const NEvaluator::CVarContext& ctx, float* out) const;

private:
  void SetUpMaterialColorDataForFloats(const CBuildContext& ctx);

  rstl::vector< SVariable > mVariables; // numbers, vectors, whole numbers, colors
  rstl::vector< EMaterialDataId > mSharedColors;
  uchar mRealCount;
  uchar mVectorCount;
  uchar mIntCount;
  uchar mColorCount;
};
CHECK_SIZEOF(CCustomMaterialDataDescription::SVariable, 0xc);
CHECK_SIZEOF(CCustomMaterialDataDescription, 0x40);

// Where the textures of such a material are moved, scaled and turned.
class CTextureTransformCustomMaterialDataDescription : public IElement {
public:
  CTextureTransformCustomMaterialDataDescription(NEvaluator::EVarContext context,
                                                 CBuildContext& ctx, CInputStream& in);
  ~CTextureTransformCustomMaterialDataDescription() override;

  void FinalizeRef(CBuildContext& ctx) override;

  uint GetPerElementStorageSizeInVector4fs() const;
  void FillInSystemTextureTransformMaterialData(NEvaluator::CVarContext& ctx,
                                                rstl::memory_array< CVector4f >& out) const;
  void FillInParticleTextureTransformMaterialData(NEvaluator::CVarContext& ctx, float* vars, int count, int varCount,
                                                  rstl::memory_array< CVector4f >& out) const;
  void FillInParticleTextureTransformMaterialData_WithParticleIndices(NEvaluator::CVarContext& ctx, float* vars,
                                                                      const uint* indices, int count, int varCount,
                                                                      rstl::memory_array< CVector4f >& out) const;

  inline int GetTransformCount() const { return mTransforms.size(); }

private:
  rstl::vector< NEvaluator::SAddVarAddress,
                rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::EHint(0), 8 > >
      mTransforms;
};
CHECK_SIZEOF(CTextureTransformCustomMaterialDataDescription, 0x28);
