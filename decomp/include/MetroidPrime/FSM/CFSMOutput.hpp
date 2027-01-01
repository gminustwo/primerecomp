#pragma once

#include "rstl/string.hpp"
#include "types.h"

class CInputStream;

// Where a way out of a node leads. The members' names are guesses.
class CFSMOutput {
public:
  CFSMOutput(CInputStream& in);

  // The exit junction of a sub flow that it goes with; empty for all others.
  inline const rstl::string& GetExitJunction() const { return mExitJunction; }
  // The enter junction to go on from when it leads to a sub flow.
  inline const rstl::string& GetEnterJunction() const { return mEnterJunction; }
  inline int GetNode() const { return mNode; }

private:
  rstl::string mEnterJunction;
  rstl::string mExitJunction;
  int mNode; // its kind (CFSMObject::EType) in the top byte, which one below
};
CHECK_SIZEOF(CFSMOutput, 0x38);
