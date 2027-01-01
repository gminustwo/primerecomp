#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CScriptLoadUnit.hpp"
#include "rstl/ncrc_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CInputStream;

// What the area's file says about a load unit. The names of the fields are guesses.
struct CScriptLoadUnitResourceData {
  CScriptLoadUnitResourceData(CInputStream& in);

  // The variable that turns it on and off.
  inline const CGuid& GetVariableId() const { return mVariableId != CGuid::skInvalidGuidBase ? mVariableId : mId; }

  CGuid mId;
  CGuid mVariableId; // often invalid: then its own id is meant
  CScriptLoadUnit::TFlags mFlags;
  rstl::vector< CObjectId > mAssets;
  rstl::vector< CGuid > mLayers;
  rstl::ncrc_ptr< rstl::vector< uchar > > mLogic; // whether it is to be loaded; see NScriptLoadUnitUtils
};
CHECK_SIZEOF(CScriptLoadUnitResourceData, 0x58);
