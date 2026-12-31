#pragma once

#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CRenderSceneNodeProxy.hpp"
#include "rstl/enum_bit_field.hpp"
#include "types.h"

class CInputStream;
class COutputStream;
class CVector2f;
class IObjectStore;

enum EModelLightingFlag { kMLF_Last = 3 };

// Which lights a model gets.
class CModelLightingData {
public:
  typedef rstl::enum_bit_field< EModelLightingFlag, uchar, kMLF_Last > TFlags;

  static CModelLightingData Default();
  CModelLightingData(TFlags flags);
  inline TFlags GetFlags() const { return mFlags; } // the name is a guess
  inline bool Has(int bit) const { return mFlags.Has(EModelLightingFlag(bit)); } // this one, too

private:
  TFlags mFlags;
};
CHECK_SIZEOF(CModelLightingData, 0x1);

namespace NBakedLighting {
// Where in the texture with a room's baked light a model has its part.
struct SAtlasLookup {
  inline SAtlasLookup() : mOffsetX(0.f), mOffsetY(0.f), mScaleX(-1.f), mScaleY(0.f) {}
  SAtlasLookup(float offsetX, float offsetY, float scaleX, float scaleY);
  SAtlasLookup(CInputStream& in);
  void PutTo(COutputStream& out) const;
  bool IsValid() const;
  CVector2f Transform(const CVector2f& uv) const;

  // The names are guesses. Without a part the x scale is negative.
  float mOffsetX;
  float mOffsetY;
  float mScaleX;
  float mScaleY;
};
CHECK_SIZEOF(SAtlasLookup, 0x10);
} // namespace NBakedLighting

namespace NModelSceneNode {
enum EFlag { kF_Last = 16 };
typedef rstl::enum_bit_field< EFlag, ushort, kF_Last > TFlags;
} // namespace NModelSceneNode

namespace NModelSceneNodeUtil {
uchar get_sort_type_from_flags(NModelSceneNode::TFlags flags); // a NSceneRenderSort::ESortType
uchar get_gbuffer_render_flags(NModelSceneNode::TFlags flags);
} // namespace NModelSceneNodeUtil

// What a node with a model is made from. The names are guesses.
class CModelSceneNodeCreateData {
public:
  CModelSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore* store, const CObjectId& model,
                            const CObjectId& area, const CModelLightingData& lighting,
                            const NBakedLighting::SAtlasLookup& atlas, const SRenderMaterialOverrideData& materials,
                            const SRenderDepthBiasOverrideData& depthBias, NModelSceneNode::TFlags flags, float x84,
                            uint occlusionId);

  inline operator const CRenderSceneNodeCreateData&() const { return mRenderData; } // the name is a guess

private:
  friend class CModelSceneNode;
  friend class CModelSceneNodeProxy;
  friend class CModelSceneNodeProxyMP1;
  friend class CSkinnedModelSceneNode;
  friend class CSkinnedModelSceneNodeProxy;
  friend class CSkinnedModelSceneNodeProxyMP1;
  friend class CWorldModelSceneNode;

  CRenderSceneNodeCreateData mRenderData;
  IObjectStore* mStore;
  CObjectId mModel;
  CObjectId mArea;
  CModelLightingData mLighting;
  NBakedLighting::SAtlasLookup mAtlas;
  SRenderMaterialOverrideData mMaterials;
  SRenderDepthBiasOverrideData mDepthBias;
  NModelSceneNode::TFlags mFlags;
  float x84_;
  uint mOcclusionId;
};
CHECK_SIZEOF(CModelSceneNodeCreateData, 0x90);
