#pragma once

#include "Kyoto/Graphics/CRenderJobProxy.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

// A small graph at the lower right that shows how long each of the last 60 frames took.
namespace NProductionMetrics {

// In seconds; negative: not measured. The names are guesses.
struct SFrameTimes {
  inline SFrameTimes() : mGame(-1.0f), mRender(-1.0f), mGpu(-1.0f) {}

  float mGame;
  float mRender;
  float mGpu;
};
CHECK_SIZEOF(SFrameTimes, 0xC);

struct SOptions {
  inline SOptions() : mOtherColors(false) {}

  bool mOtherColors; // the name is a guess
};
CHECK_SIZEOF(SOptions, 0x1);

class CContainer {
public:
  CContainer();
  ~CContainer();

  void CommitFrameTimes();
  void CommitOptions();
  void Render();

  inline SFrameTimes& FrameTimes() { return mFrameTimes; } // the names are guesses
  inline SOptions& Options() { return mOptions; }

private:
  SFrameTimes mFrameTimes; // of the frame that runs now
  SOptions mOptions;
  rstl::ncrc_ptr< CRenderJobProxy > mRenderJob;
};
CHECK_SIZEOF(CContainer, 0x20);

} // namespace NProductionMetrics
