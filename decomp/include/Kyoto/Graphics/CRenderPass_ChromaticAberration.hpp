#pragma once

#include "Kyoto/Materials/CMaterialInstanceData.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CGraphicsFrameBufferToken;

// The names of the fields are guesses.
struct SChromaticAberrationParams {
  SChromaticAberrationParams();
  SChromaticAberrationParams(float strength, float start, float range, float power);

  float mStrength;
  float mStart;
  float mRange;
  float mPower;
};
CHECK_SIZEOF(SChromaticAberrationParams, 0x10);

// Pulls the colors apart towards the edges of the picture.
class CRenderPass_ChromaticAberration {
public:
  CRenderPass_ChromaticAberration();
  ~CRenderPass_ChromaticAberration();

  // Draws into the other frame buffer and copies it back.
  void Render(CGraphicsDeviceContext& context, const SChromaticAberrationParams& params,
              CGraphicsFrameBufferToken& target, CGraphicsFrameBufferToken& spare);

private:
  void Initialize();

  rstl::single_ptr< CMaterialInstanceData > mMaterial; // the names are guesses
  rstl::single_ptr< CMaterialInstanceData > mCopyMaterial;
};
CHECK_SIZEOF(CRenderPass_ChromaticAberration, 0x10);
