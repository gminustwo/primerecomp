#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"

CModelSceneNodeCreateData::CModelSceneNodeCreateData(const CRenderSceneNodeCreateData& data, IObjectStore* store,
                                                     const CObjectId& model, const CObjectId& area,
                                                     const CModelLightingData& lighting,
                                                     const NBakedLighting::SAtlasLookup& atlas,
                                                     const SRenderMaterialOverrideData& materials,
                                                     const SRenderDepthBiasOverrideData& depthBias,
                                                     NModelSceneNode::TFlags flags, float x84, uint occlusionId)
: mRenderData(data)
, mStore(store)
, mModel(model)
, mArea(area)
, mLighting(lighting)
, mAtlas(atlas)
, mMaterials(materials)
, mDepthBias(depthBias)
, mFlags(flags)
, x84_(x84)
, mOcclusionId(occlusionId) {}

CModelLightingData CModelLightingData::Default() { return CModelLightingData(TFlags()); }

CModelLightingData::CModelLightingData(TFlags flags) : mFlags(flags) {}

CRenderSceneNodeCreateData::CRenderSceneNodeCreateData(const char*) {}

CRenderSceneNodeCreateData::~CRenderSceneNodeCreateData() {}
