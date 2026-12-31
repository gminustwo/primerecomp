#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

// How the rain on the gun moves. The name is a guess; the node makes the SRainSystemParams of the shader from it.
struct SGunRainParams {
  CVector3f x0_;
  CVector3f xc_;
  CVector3f x18_;
  float x24_; // how strong it is, guess
  float x28_;
};
CHECK_SIZEOF(SGunRainParams, 0x2c);

// What is special about how the arm cannon is drawn. The names of the fields are guesses.
struct SGunRenderParams {
  bool mHologram; // the gun when it's being put together: only what is behind the plane is drawn
  rstl::optional_object< SGunRainParams > mRain;
  rstl::optional_object< CVector4f > mClipPlane;
};
CHECK_SIZEOF(SGunRenderParams, 0x48);
