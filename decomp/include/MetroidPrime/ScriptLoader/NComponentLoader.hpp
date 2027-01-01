#pragma once

#include "MetroidPrime/CScriptLayer.hpp"
#include "MetroidPrime/SGOComponentInfo.hpp"
#include "types.h"

class CGameObjectComponent;
class CInputStream;
class CObjectId;
class CScriptDataCache;
class CScriptLoadContext;
struct SGOComponentProperties;
enum EGOComponentType : int;

namespace NScriptLoader {

// Whether each object gets a copy of the data that belongs to it alone. The names of the values are guesses.
enum ECloneInstanceData : int { kCID_No, kCID_Yes };

bool HasComponentLoaderForScriptType(EGOComponentType type);
// Makes the components that the stream has the places of, in the cache, and adds them to the list.
void ConstructComponentFromStream(const CScriptDataCache& cache, const CObjectId& area, CScriptLayer::TIdManager& ids,
                                  CInputStream& in, ulong count, ECloneInstanceData clone,
                                  SGOComponentInfo::EActiveOnConstruction active, CScriptLayer::TObjects& out);
SGOComponentProperties* LoadComponentScriptData(CInputStream& in, CScriptLoadContext& context);
// How much memory that many of them take, behind what is already in there.
rstl::memory_description ComputeSizeForComponentProperties(rstl::memory_description size, CInputStream& in,
                                                           ulong count);

} // namespace NScriptLoader
