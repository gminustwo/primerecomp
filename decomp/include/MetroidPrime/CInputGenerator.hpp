#pragma once

#include "rstl/ncrc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"

#include "types.h"

class CArchMsgParmUserInput;
class CArchitectureQueue;
class COsContext;
class IController;

// Makes messages out of what the controllers do.
class CInputGenerator {
public:
  explicit CInputGenerator(COsContext& context);
  ~CInputGenerator();

  void Update(float dt, CArchitectureQueue& queue);
  void UpdateVibration();
  static IController* GetControllerPtr();

private:
  static IController* spController;

  rstl::single_ptr< IController > mController;
  rstl::vector< rstl::ncrc_ptr< CArchMsgParmUserInput > > mUserInput; // one for each player? a guess
};
CHECK_SIZEOF(CInputGenerator, 0x18);
