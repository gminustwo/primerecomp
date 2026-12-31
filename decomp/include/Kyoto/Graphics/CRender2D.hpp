#pragma once

#include "Kyoto/Graphics/CGraphicsDeviceContext.hpp"
#include "Kyoto/Graphics/RenderStates.hpp"
#include "types.h"

class CGraphicsFrameBufferToken;
class CGraphicsTransformCache;
class CMaterialInstance;
class CMaterialInstanceData;
struct SScissorTestState;

// Draws over the whole of a frame buffer. What is bound before is bound again after.
class CRender2D {
public:
  static void SetupTransforms(CGraphicsTransformCache& transforms);
  static void BindState(CGraphicsDeviceContext& context, EBlendMode mode);
  static void BindStateWithScissor(CGraphicsDeviceContext& context, EBlendMode mode, const SScissorTestState& scissor);
  static void BindStateWithBlendMode(CGraphicsDeviceContext& context, const SBlendModeState& mode);
  static void ClearTarget(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                          const CClearTargets& targets);
  static void DrawFullTarget_Untransformed(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                           const CMaterialInstance& material);
  static void DrawFullTarget_Untransformed(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                           const CMaterialInstanceData& material);
  static void DrawFullTarget_Untransformed_PositionOnly(CGraphicsDeviceContext& context,
                                                        CGraphicsFrameBufferToken& target,
                                                        const CMaterialInstance& material);
  static void DrawFullTarget_Untransformed_PositionOnly(CGraphicsDeviceContext& context,
                                                        CGraphicsFrameBufferToken& target,
                                                        const CMaterialInstanceData& material);
  static void DrawFullTarget_Transformed(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                         const CMaterialInstance& material);
  static void DrawFullTarget_Transformed(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                         const CMaterialInstanceData& material);
  static void DrawOneTriangleFullTarget(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                        const CMaterialInstance& material);
  static void DrawOneTriangleFullTarget(CGraphicsDeviceContext& context, CGraphicsFrameBufferToken& target,
                                        const CMaterialInstanceData& material);
};
