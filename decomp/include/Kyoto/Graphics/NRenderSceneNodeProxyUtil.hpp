#pragma once

#include "Kyoto/CFourCC.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CAABox;
class CModelSceneNodeProxy;
class CObjectId;
class CToken;
class CVector2i;
class IObjectStore;

namespace NVertAnimUtil {
class SClipRange;
} // namespace NVertAnimUtil

namespace NRenderSceneNodeProxyUtil {
// What a model can have beside its shape; the names are guesses.
static const uint kDataSourceAnimUv = 0x56554e41;
static const uint kDataSourceVertAnim = 0x41545256;

const CAABox& get_local_model_render_bounds(IObjectStore& store, const CObjectId& model, const CObjectId& area);
const CAABox& get_local_model_render_bounds(const CToken& model);
const CAABox& get_local_skinned_model_render_bounds(IObjectStore& store, const CObjectId& model, const CObjectId& area);
bool model_has_data_source(CFourCC type, const CModelSceneNodeProxy& node);
bool skinned_model_has_data_source(CFourCC type, IObjectStore& store, const CObjectId& model, const CObjectId& area);
int get_model_mesh_count(const CToken& model);
bool get_model_has_sorted_meshes(const CToken& model);
bool get_skinned_model_has_sorted_meshes(const CToken& model);
const CAABox& get_local_world_model_render_bounds(IObjectStore& store, const CObjectId& model, const CObjectId& area);
CVector2i get_texture_dimensions(IObjectStore& store, const CObjectId& texture, const CObjectId& area);
uint get_texture_depth(IObjectStore& store, const CObjectId& texture, const CObjectId& area);
// Null for a model without them.
const rstl::vector< NVertAnimUtil::SClipRange >* find_vert_anim_clip_ranges(IObjectStore& store, const CObjectId& model, const CObjectId& area);
} // namespace NRenderSceneNodeProxyUtil
