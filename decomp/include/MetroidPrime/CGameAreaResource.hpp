#pragma once

#include "Kyoto/CGuid.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Graphics/CModelSceneNodeCreateData.hpp"
#include "MetroidPrime/CGameAreaDockManager.hpp"
#include "MetroidPrime/CLayerManager.hpp"
#include "MetroidPrime/CPerformanceGroupManagerResourceData.hpp"
#include "MetroidPrime/CScriptDataCache.hpp"
#include "MetroidPrime/CScriptLoadUnitResourceData.hpp"
#include "MetroidPrime/SGameAreaHeader.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CFormDescriptor;
class CMemoryInStream;

// An area's file. The names of the fields are guesses.
class CGameAreaResource {
public:
  typedef rstl::key_value_vector< CGuid, NBakedLighting::SAtlasLookup > TAtlasLookups;

  CGameAreaResource(const CFormDescriptor& form, CMemoryInStream& in);
  ~CGameAreaResource();

  static uint CurrentVersion();
  static uint ResType();

  uint mVersion;
  NGameArea::SGameAreaHeader mHeader;
  CPerformanceGroupManagerResourceData mPerformanceGroups;
  rstl::vector< CLayerManager::SGeneratedObjectToLayerPair > mGeneratedObjects; // ordered by the object
  rstl::vector< CGameAreaDockPairing > mDocks;
  CObjectId mBakedLightingTexture;
  CObjectId mBakedLightingProbes;
  TAtlasLookups mAtlasLookups; // where each object's part of the texture is
  rstl::vector< CScriptLoadUnitResourceData > mLoadUnits;
  CScriptDataCache mScriptData;
};
CHECK_SIZEOF(CGameAreaResource, 0x228);
CHECK_OFFSETOF(CGameAreaResource, mScriptData, 0x110);
