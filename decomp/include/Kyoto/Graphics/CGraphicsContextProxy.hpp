#pragma once

#include "Kyoto/Graphics/IGraphicsContext.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "types.h"

class CAABox2i;

// A graphics context, for the game's own thread: what is done to it goes to the graphics thread.
class CGraphicsContextProxy {
public:
  enum EStatusFlags { kSF_Enabled = 1, kSF_Updating = 2 }; // the names are guesses

  explicit CGraphicsContextProxy(const rstl::ncrc_ptr< IGraphicsContext >& context);
  ~CGraphicsContextProxy();

  void Bind();
  void Resize(const CAABox2i& bounds);
  uint GetStatusFlags() const;
  void SetStatusFlags(uint flags);
  bool IsEnabled() const;
  void SetEnabled(bool enabled);
  void SetStatusMask(uint mask, bool on);
  bool IsUpdating() const;
  void SetUpdating(bool updating);

private:
  rstl::ncrc_ptr< IGraphicsContext > mContext;
  uint mStatusFlags;
};
CHECK_SIZEOF(CGraphicsContextProxy, 0x18);
