#pragma once

#include "Kyoto/Alloc/IAllocator.hpp"
#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "rstl/tracked_allocator.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// A texture and the part of it to show.
class CUVElement : public IElement {
public:
  inline CUVElement(NEvaluator::EType type, const CToken& texture)
  : IElement(NEvaluator::kVT_Texture, type), mTexture(texture) {
    mTexture.Lock();
  }

  const CToken* GetValueTexture() const override;
  bool GetAllAssets(rstl::vector< CToken >& assets) const override;
  int GetAssetCount() const override;

protected:
  TToken< CGraphicsTextureToken > mTexture;
};
CHECK_SIZEOF(CUVElement, 0x28);

class CUVElement_Sub1 : public IElement_Sub1 {
public:
  inline CUVElement_Sub1(NEvaluator::EType type, const CToken& texture,
                         const CElementTypeBase& input1)
  : IElement_Sub1(NEvaluator::kVT_Texture, type, input1), mTexture(texture) {
    mTexture.Lock();
  }

  const CToken* GetValueTexture() const override;
  bool GetAllAssets(rstl::vector< CToken >& assets) const override;
  int GetAssetCount() const override;

protected:
  typedef rstl::vector< SUVElementSet, rstl::tracked_allocator< IAllocator::ECategory(15),
                                                                IAllocator::EHint(0), 8 > >
      TElements;

  TToken< CGraphicsTextureToken > mTexture;
};
CHECK_SIZEOF(CUVElement_Sub1, 0x30);

// All of it.
class CUVEConstant : public CUVElement {
public:
  inline explicit CUVEConstant(const CToken& texture)
  : CUVElement(NEvaluator::kET_UVEConstant, texture) {}

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVElementSet& out) const override;
  bool GetConstValue(SUVElementSet& out) const override;
  bool IsNodeConst() const override { return true; }
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CUVEConstant, 0x28);

// One tile after another, from the lowest row up.
class CUVEAnimTexture : public CUVElement_Sub1 {
public:
  CUVEAnimTexture(const CToken& texture, int tileWidth, int tileHeight, int strideX, int strideY,
                  CElementTypeReal& cycleFrames, bool loop);
  CUVEAnimTexture(const CToken& texture, int columns, int rows, CElementTypeReal& cycleFrames,
                  bool loop);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVElementSet& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mTiles;
  float mTileCount; // the same
  bool mLoop;
  TElements mElements;
};
CHECK_SIZEOF(CUVEAnimTexture, 0x50);

// The tile a number from 0 to 1 stands for.
class CUVETexturePalette : public CUVElement_Sub1 {
public:
  CUVETexturePalette(const CToken& texture, int tileWidth, int tileHeight,
                     CElementTypeReal& percent);
  CUVETexturePalette(const CToken& texture, CElementTypeReal& percent, int columns, int rows);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVElementSet& out) const override;
  bool GetConstValue(SUVElementSet& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  int mTileWidth;
  int mTileHeight;
  int mTiles;
  TElements mElements;
};
CHECK_SIZEOF(CUVETexturePalette, 0x50);

// The same two with an array texture.
class CUVEAnimFlipBookTexture : public CUVElement_Sub1 {
public:
  CUVEAnimFlipBookTexture(const CToken& texture, CElementTypeReal& cycleFrames, bool loop);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVElementSet& out) const override;
  bool IsNodeUsingTime() const override { return true; }
  bool GetConstOverride(bool& constant) const override {
    constant = false;
    return true;
  }

private:
  int mSlices;
  bool mLoop;
  TElements mElements;
};
CHECK_SIZEOF(CUVEAnimFlipBookTexture, 0x48);

class CUVETextureFlipBook : public CUVElement_Sub1 {
public:
  CUVETextureFlipBook(const CToken& texture, CElementTypeReal& percent);

  inline IElement* GetPercent() const { return mInput1; }

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVElementSet& out) const override;
  bool GetConstValue(SUVElementSet& out) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  int mSlices;
  TElements mElements;
};
CHECK_SIZEOF(CUVETextureFlipBook, 0x48);
