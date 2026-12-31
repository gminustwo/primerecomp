#pragma once

#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CMaterialInstanceData;
struct SLdrLoadingScreenSetup;

// The loading screen's noise: pictures over the whole screen that take turns. The names of the fields are guesses.
class CLoadingScreenStatic {
public:
  CLoadingScreenStatic();
  ~CLoadingScreenStatic();

  void Initialize(const SLdrLoadingScreenSetup& setup);
  void Update(float time);
  bool GetImagesLoaded() const;
  void Render(CGraphicsDeviceContext& context, float alpha);

private:
  rstl::vector< rstl::single_ptr< CMaterialInstanceData > > mImages;
  float mFrameRate;
  int mImage;
};
CHECK_SIZEOF(CLoadingScreenStatic, 0x18);
