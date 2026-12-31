#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/single_ptr.hpp"

class CObjectId;
class IObjectStore;
struct SRenderMaterialOverrideData;

namespace NRenderSceneNodeUtil {
// Null when nothing about the materials is changed. The caller has to delete it.
CMaterialInstanceData* build_material_instance_data_from_overrides(
    IObjectStore& store, const SRenderMaterialOverrideData& overrides, const CObjectId& requester);
} // namespace NRenderSceneNodeUtil
