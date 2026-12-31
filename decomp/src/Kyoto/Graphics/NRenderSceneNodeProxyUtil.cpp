#include "Kyoto/Graphics/NRenderSceneNodeProxyUtil.hpp"

#include "Kyoto/CToken.hpp"
#include "Kyoto/Graphics/CGraphicsTextureToken.hpp"
#include "Kyoto/Graphics/CModelDataSource.hpp"
#include "Kyoto/Graphics/CModelSceneNodeProxy.hpp"
#include "Kyoto/Graphics/CRenderModel.hpp"
#include "Kyoto/Graphics/CRenderSkinnedModel.hpp"
#include "Kyoto/Graphics/CRenderWorldModel.hpp"
#include "Kyoto/Graphics/CVertAnimModelDataSource.hpp"
#include "Kyoto/Graphics/NModelFormat.hpp"
#include "Kyoto/Graphics/NTextureFormat.hpp"
#include "Kyoto/IObjectStore.hpp"
#include "Kyoto/Math/CVector2i.hpp"

namespace NRenderSceneNodeProxyUtil {
static inline bool HasSortedMeshes(const CRenderModel& model) {
  for (const SRenderModelLOD& lod : model.GetLods()) {
    if (lod.mMeshes[kMG_Sorted].size() != 0) {
      return true;
    }
  }
  return false;
}

static inline const CModelDataSource* FindDataSource(const CRenderModel& model, CFourCC type) {
  for (const rstl::rc_ptr< CModelDataSource >& source : model.GetDataSources()) {
    if (source->GetType() == type) {
      return source.get();
    }
  }
  return nullptr;
}

static inline bool HasDataSource(const CRenderModel& model, CFourCC type) {
  for (const rstl::rc_ptr< CModelDataSource >& source : model.GetDataSources()) {
    if (source->GetType() == type) {
      return true;
    }
  }
  return false;
}

const CAABox& get_local_model_render_bounds(IObjectStore& store, const CObjectId& model, const CObjectId& area) {
  const TLockedToken< CRenderModel > token(store.GetObj(NModelFormat::build_model_tag(model, area)));
  return token->GetBounds();
}

const CAABox& get_local_model_render_bounds(const CToken& model) {
  const TLockedToken< CRenderModel > token(model);
  return token->GetBounds();
}

bool get_model_has_sorted_meshes(const CToken& model) {
  const TLockedToken< CRenderModel > token(model);
  return HasSortedMeshes(**token);
}

bool get_skinned_model_has_sorted_meshes(const CToken& model) {
  const TLockedToken< CRenderSkinnedModel > token(model);
  return HasSortedMeshes(**token);
}

int get_model_mesh_count(const CToken& model) {
  const TLockedToken< CRenderModel > token(model);
  return token->GetMeshes().size();
}

const CAABox& get_local_world_model_render_bounds(IObjectStore& store, const CObjectId& model, const CObjectId& area) {
  const TLockedToken< CRenderWorldModel > token(store.GetObj(NModelFormat::build_world_model_tag(model, area)));
  return token->GetBounds();
}

const CAABox& get_local_skinned_model_render_bounds(IObjectStore& store, const CObjectId& model,
                                                    const CObjectId& area) {
  const TLockedToken< CRenderSkinnedModel > token(store.GetObj(NModelFormat::build_skinned_model_tag(model, area)));
  return token->GetBounds();
}

CVector2i get_texture_dimensions(IObjectStore& store, const CObjectId& texture, const CObjectId& area) {
  const TLockedToken< CGraphicsTextureToken > token(store.GetObj(NTextureFormat::build_texture_tag(texture, area)));
  return CVector2i(token->GetWidth(), token->GetHeight());
}

uint get_texture_depth(IObjectStore& store, const CObjectId& texture, const CObjectId& area) {
  const TLockedToken< CGraphicsTextureToken > token(store.GetObj(NTextureFormat::build_texture_tag(texture, area)));
  return token->GetDepthRange().mCount;
}

bool model_has_data_source(CFourCC type, const CModelSceneNodeProxy& node) {
  const TLockedToken< CRenderModel > token(node.GetModel());
  return HasDataSource(**token, type);
}

bool skinned_model_has_data_source(CFourCC type, IObjectStore& store, const CObjectId& model, const CObjectId& area) {
  const TLockedToken< CRenderSkinnedModel > token(store.GetObj(NModelFormat::build_skinned_model_tag(model, area)));
  return HasDataSource(**token, type);
}

const rstl::vector< NVertAnimUtil::SClipRange >* find_vert_anim_clip_ranges(IObjectStore& store, const CObjectId& model,
                                                                            const CObjectId& area) {
  const TLockedToken< CRenderModel > token(store.GetObj(NModelFormat::build_model_tag(model, area)));
  const CModelDataSource* source = FindDataSource(**token, kDataSourceVertAnim);
  return source != nullptr ? &static_cast< const CVertAnimModelDataSource* >(source)->GetClipRanges() : nullptr;
}
} // namespace NRenderSceneNodeProxyUtil
