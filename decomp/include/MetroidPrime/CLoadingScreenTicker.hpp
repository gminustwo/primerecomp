#pragma once

#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector2i.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGraphicsDeviceContext;
class CMaterialInstanceData;
struct SLdrLoadingScreenSetup;

// The small picture that turns, or the pictures that take turns, while the game loads. The names of the fields are
// guesses.
class CLoadingScreenTicker {
public:
  CLoadingScreenTicker();
  ~CLoadingScreenTicker();

  void Initialize(const SLdrLoadingScreenSetup& setup);
  void Update(float time);
  bool GetImagesLoaded() const;
  void Render(CGraphicsDeviceContext& context, float alpha);

private:
  rstl::vector< rstl::single_ptr< CMaterialInstanceData > > mImages;
  float mTime;
  float mAngle; // in degrees
  CVector2f mPosition; // of its center, on a screen of the size below
  CVector2i mScreenSize;
  float mPeriod; // of a turn, in seconds
  float mFrameRate;
  int mImage;
};
CHECK_SIZEOF(CLoadingScreenTicker, 0x38);
