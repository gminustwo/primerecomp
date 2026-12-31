#pragma once

#include "Kyoto/Materials/MaterialTypes.hpp"
#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CColor4f;
class CGraphicsTextureSampler;
class CGraphicsTextureToken;
class CGuid;
class CMaterialData;
class CMaterialInstanceData;
class CMatrix4f;
class CVector4i;
struct STextureUsageInfo;
template < typename T >
class TCachedToken;

namespace NMaterialInstanceDataBuilder {
// What was collected. The names of the fields are guesses.
struct SData {
  SData();

  ulong mLast; // where the last piece is in the memory; each knows where the one before it is
  uint mCount;
  bool mFinalized;
  rstl::growable_reserved_vector< uchar, 1024 > mMemory;
};
} // namespace NMaterialInstanceDataBuilder

// Collects the pieces of a material's data, then puts them into one block.
class CMaterialInstanceDataBuilder {
public:
  CMaterialInstanceDataBuilder();
  ~CMaterialInstanceDataBuilder();

  CMaterialInstanceDataBuilder& AddFloat(EMaterialDataId id, float value);
  CMaterialInstanceDataBuilder& AddInt(EMaterialDataId id, int value);
  CMaterialInstanceDataBuilder& AddColor(EMaterialDataId id, const CColor4f& value);
  CMaterialInstanceDataBuilder& AddInt4(EMaterialDataId id, const CVector4i& value);
  CMaterialInstanceDataBuilder& AddMatrix4(EMaterialDataId id, const CMatrix4f& value);
  CMaterialInstanceDataBuilder&
  AddTextureRaw(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture);
  CMaterialInstanceDataBuilder&
  AddTextureRaw(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                const STextureUsageInfo& usage);
  CMaterialInstanceDataBuilder&
  AddTextureRaw(EMaterialDataId id, const rstl::ncrc_ptr< CGraphicsTextureToken >& texture,
                const rstl::rc_ptr< CGraphicsTextureSampler >& sampler, uint texCoordIndex);
  CMaterialInstanceDataBuilder&
  AddTextureToken(EMaterialDataId id, const TCachedToken< CGraphicsTextureToken >& texture,
                  const STextureUsageInfo& usage);
  CMaterialInstanceDataBuilder& AddComplexData(rstl::single_ptr< CMaterialData >&& data);
  // One that is made here. The name is a guess.
  template < typename T, typename... Args >
  inline CMaterialInstanceDataBuilder& EmplaceComplexData(Args&&... args) {
    return AddComplexData(rstl::single_ptr< CMaterialData >(new ("NA", nullptr) T(rstl::forward< Args >(args)...)));
  }

  bool HasData() const;
  // Once only.
  rstl::single_ptr< CMaterialInstanceData > Finalize(const CGuid& type, TMaterialFlags flags);

private:
  NMaterialInstanceDataBuilder::SData mPieces;
};
CHECK_SIZEOF(CMaterialInstanceDataBuilder, 0x438);
