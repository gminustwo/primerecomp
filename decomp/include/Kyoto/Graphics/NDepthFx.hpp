#pragma once

#include "Kyoto/Math/CAABox.hpp"
#include "types.h"

class CMaterialInstance;
class CMaterialInstanceData;
class CSceneRenderContext;
class CTransform4f;

// Fog and the like, which what is transparent has to be drawn with as well.
namespace NDepthFx {
// The names are guesses from the functions that look for them.
enum EDepthFxType : ushort { kDFT_Volumetric, kDFT_Analytic };

// The names of the fields are guesses.
struct SDepthFxData {
  SDepthFxData(EDepthFxType type, short priority, const CAABox& bounds, const CMaterialInstanceData& material,
               const CMaterialInstanceData& additiveMaterial);

  EDepthFxType mType;
  short mPriority; // the lowest one counts where several overlap
  CAABox mBounds;
  const CMaterialInstanceData* mMaterial;
  const CMaterialInstanceData* mAdditiveMaterial; // for what is added to the picture
};
CHECK_SIZEOF(SDepthFxData, 0x30);

// The box along with the room behind it, seen from the camera.
CAABox extrude_volume_bounds(const CAABox& bounds, const CTransform4f& camera);
CAABox make_universal_bounds();

// They add the data of what is around the bounds: whether there was any.
bool inject_volumetric_depth_fx_data(const CSceneRenderContext& context, const CAABox& bounds,
                                     CMaterialInstance& instance);
bool inject_volumetric_depth_fx_data_additive(const CSceneRenderContext& context, const CAABox& bounds,
                                              CMaterialInstance& instance);
bool inject_analytic_depth_fx_data(const CSceneRenderContext& context, CMaterialInstance& instance);
bool inject_analytic_depth_fx_data_additive(const CSceneRenderContext& context, CMaterialInstance& instance);
} // namespace NDepthFx
