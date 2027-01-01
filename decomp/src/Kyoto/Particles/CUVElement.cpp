#include "Kyoto/Particles/CUVElement.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/FastReciprocal.hpp"
#include "rstl/algorithm.hpp"

using NEvaluator::CVarContext;

typedef TLockedToken< CGraphicsTextureToken > TTexture;
typedef rstl::vector<
    SUVElementSet, rstl::tracked_allocator< IAllocator::ECategory(15), IAllocator::EHint(0), 8 > >
    TElements;

const CToken* CUVElement::GetValueTexture() const { return &mTexture; }

bool CUVElement::GetAllAssets(rstl::vector< CToken >& assets) const {
  assets.reserve(1);
  assets.push_back(mTexture);
  return true;
}

int CUVElement::GetAssetCount() const { return 1; }

const CToken* CUVElement_Sub1::GetValueTexture() const { return &mTexture; }

bool CUVElement_Sub1::GetAllAssets(rstl::vector< CToken >& assets) const {
  assets.reserve(1);
  assets.push_back(mTexture);
  return true;
}

int CUVElement_Sub1::GetAssetCount() const { return 1; }

static inline SUVElementSet MakeElement(float minX, float minY, float maxX, float maxY,
                                        float slice) {
  const SUVElementSet set = {minX, minY, maxX, maxY, slice};
  return set;
}

// The slice stays as it was.
static inline void SetWhole(SUVElementSet& out) {
  out.mMinX = 0.f;
  out.mMinY = 0.f;
  out.mMaxX = 1.f;
  out.mMaxY = 1.f;
}

bool CUVEConstant::GetValue(const CVarContext& ctx, int frame, SUVElementSet& out) const {
  SetWhole(out);
  return true;
}

bool CUVEConstant::GetConstValue(SUVElementSet& out) const {
  SetWhole(out);
  return true;
}

CUVEAnimTexture::CUVEAnimTexture(const CToken& texture, int tileWidth, int tileHeight, int strideX,
                                 int strideY, CElementTypeReal& cycleFrames, bool loop)
: CUVElement_Sub1(NEvaluator::kET_UVEAnimTexture, texture, cycleFrames)
, mTiles(0)
, mTileCount(0.f)
, mLoop(loop) {
  const TTexture loaded(mTexture);
  const int width = loaded->GetFullTextureWidth();
  const int height = loaded->GetFullTextureHeight();
  const int columns = rstl::max_val(width / strideX, 1);
  const int rows = rstl::max_val(height / strideY, 1);
  mTiles = rows * columns;
  mTileCount = float(mTiles);
  mElements.reserve(mTiles);
  for (int y = rows - 1; y >= 0; --y) {
    for (int x = 0; x < columns; ++x) {
      mElements.push_back(MakeElement(
          float(x * strideX) / float(width), float(y * strideY) / float(height),
          float(x * strideX + tileWidth) / float(width),
          float(y * strideY + tileHeight) / float(height), 0.f));
    }
  }
}

// The name is a guess. Tiles of equal size that fill the texture.
static void BuildTiles(int width, int height, int columns, int rows, int& tiles,
                       TElements& elements) {
  tiles = rows * columns;
  elements.reserve(tiles);
  const float tileWidth = float(width) / float(columns);
  const float tileHeight = float(height) / float(rows);
  const float perWidth = 1.f / float(width);
  const float perHeight = 1.f / float(height);
  for (int y = rows - 1; y >= 0; --y) {
    for (int x = 0; x < columns; ++x) {
      elements.push_back(MakeElement(perWidth * (tileWidth * float(x)),
                                     perHeight * (tileHeight * float(y)),
                                     perWidth * (tileWidth + tileWidth * float(x)),
                                     perHeight * (tileHeight + tileHeight * float(y)), 0.f));
    }
  }
}

CUVEAnimTexture::CUVEAnimTexture(const CToken& texture, int columns, int rows,
                                 CElementTypeReal& cycleFrames, bool loop)
: CUVElement_Sub1(NEvaluator::kET_UVEAnimTexture, texture, cycleFrames)
, mTiles(0)
, mTileCount(0.f)
, mLoop(loop) {
  const TTexture loaded(mTexture);
  const int width = loaded->GetFullTextureWidth();
  const int height = loaded->GetFullTextureHeight();
  columns = rstl::max_val(columns, 1);
  rows = rstl::max_val(rows, 1);
  mTiles = rows * columns;
  mTileCount = float(mTiles);
  BuildTiles(width, height, columns, rows, mTiles, mElements);
}

// Which tile it is after some frames.
static inline int GetTile(float tile, int tiles, bool loop) {
  int index = int(tile);
  if (loop) {
    index = index < 0 ? 0 : index;
    if (index >= tiles) {
      index %= tiles;
    }
  } else if (index >= tiles) {
    index = tiles - 1;
  }
  return index;
}

bool CUVEAnimTexture::GetValue(const CVarContext& ctx, int frame, SUVElementSet& out) const {
  float cycleFrames = 1.f;
  mInput1->GetValue(ctx, frame, cycleFrames);
  int tile = 0;
  if (cycleFrames != 0.f) {
    tile = GetTile(mTileCount * float(frame) * FastReciprocalF(cycleFrames), mTiles, mLoop);
  }
  out = mElements[tile];
  return true;
}

CUVETexturePalette::CUVETexturePalette(const CToken& texture, int tileWidth, int tileHeight,
                                       CElementTypeReal& percent)
: CUVElement_Sub1(NEvaluator::kET_UVETexturePalette, texture, percent)
, mTileWidth(tileWidth)
, mTileHeight(tileHeight)
, mTiles(1) {
  const TTexture loaded(mTexture);
  const int width = loaded->GetFullTextureWidth();
  const int height = loaded->GetFullTextureHeight();
  BuildTiles(width, height, rstl::max_val(width / mTileWidth, 1),
             rstl::max_val(height / mTileHeight, 1), mTiles, mElements);
}

CUVETexturePalette::CUVETexturePalette(const CToken& texture, CElementTypeReal& percent,
                                       int columns, int rows)
: CUVElement_Sub1(NEvaluator::kET_UVETexturePalette, texture, percent)
, mTileWidth(0)
, mTileHeight(0)
, mTiles(0) {
  const TTexture loaded(mTexture);
  const int width = loaded->GetFullTextureWidth();
  const int height = loaded->GetFullTextureHeight();
  BuildTiles(width, height, rstl::max_val(columns, 1), rstl::max_val(rows, 1), mTiles, mElements);
}

static inline int GetTileOfPercent(float percent, int tiles) {
  return int(CMath::FastMin(CMath::FastMax(0.f, percent * float(tiles)), float(tiles - 1)));
}

bool CUVETexturePalette::GetValue(const CVarContext& ctx, int frame, SUVElementSet& out) const {
  float percent = 0.f;
  mInput1->GetValue(ctx, frame, percent);
  out = mElements[GetTileOfPercent(percent, mTiles)];
  return true;
}

bool CUVETexturePalette::GetConstValue(SUVElementSet& out) const {
  float percent = 0.f;
  if (!mInput1->GetConstValue(percent)) {
    return false;
  }
  out = mElements[GetTileOfPercent(percent, mTiles)];
  return true;
}

CUVEAnimFlipBookTexture::CUVEAnimFlipBookTexture(const CToken& texture,
                                                 CElementTypeReal& cycleFrames, bool loop)
: CUVElement_Sub1(NEvaluator::kET_UVEAnimFlipBookTexture, texture, cycleFrames)
, mSlices(0)
, mLoop(loop) {
  const TTexture loaded(mTexture);
  mSlices = loaded->GetDepthRange().mCount;
  mElements.reserve(mSlices);
  for (int i = 0; i < mSlices; ++i) {
    mElements.push_back(MakeElement(0.f, 0.f, 0.f, 0.f, float(i)));
  }
}

bool CUVEAnimFlipBookTexture::GetValue(const CVarContext& ctx, int frame,
                                       SUVElementSet& out) const {
  float cycleFrames = 1.f;
  mInput1->GetValue(ctx, frame, cycleFrames);
  int slice = 0;
  if (cycleFrames != 0.f) {
    slice = GetTile(float(frame) * float(mSlices) * FastReciprocalF(cycleFrames), mSlices, mLoop);
  }
  out = mElements[slice];
  return true;
}

CUVETextureFlipBook::CUVETextureFlipBook(const CToken& texture, CElementTypeReal& percent)
: CUVElement_Sub1(NEvaluator::kET_UVETextureFlipBook, texture, percent), mSlices(0) {
  const TTexture loaded(mTexture);
  mSlices = loaded->GetDepthRange().mCount;
  mElements.reserve(mSlices);
  for (int i = 0; i < mSlices; ++i) {
    mElements.push_back(MakeElement(0.f, 0.f, 0.f, 0.f, float(i)));
  }
}

bool CUVETextureFlipBook::GetValue(const CVarContext& ctx, int frame, SUVElementSet& out) const {
  float percent = 0.f;
  mInput1->GetValue(ctx, frame, percent);
  out = mElements[GetTileOfPercent(percent, mSlices)];
  return true;
}

bool CUVETextureFlipBook::GetConstValue(SUVElementSet& out) const {
  float percent = 0.f;
  if (!mInput1->GetConstValue(percent)) {
    return false;
  }
  out = mElements[GetTileOfPercent(percent, mSlices)];
  return true;
}
