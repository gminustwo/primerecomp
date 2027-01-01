#pragma once

#include "Kyoto/Graphics/IGraphicsCmdHandler.hpp"
#include "rstl/single_ptr.hpp"
#include "types.h"

class CGraphicsSys {
public:
  static bool Initialize(rstl::single_ptr< IGraphicsCmdHandler >&& handler);
  static bool Shutdown();
  static bool IsMainThread();
  static bool IsGraphicsThread();
};
