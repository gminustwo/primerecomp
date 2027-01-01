#pragma once

#include "Kyoto/CFourCC.hpp"
#include "Kyoto/CGuid.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "Kyoto/Materials/MaterialTypes.hpp"
#include "Kyoto/Streams/CInputStream.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/optional_object.hpp"
#include "rstl/reserved_vector.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class COutputStream;
struct SMaterialFunctionDesc;

// In files these are four letters each.
EMaterialDataType cinput_stream_helper(const TType< EMaterialDataType >& type, CInputStream& in);
void coutput_stream_helper(const EMaterialDataType& value, COutputStream& out);
EMaterialDataId cinput_stream_helper(const TType< EMaterialDataId >& type, CInputStream& in);
void coutput_stream_helper(const EMaterialDataId& value, COutputStream& out);
EMaterialFlag cinput_stream_helper(const TType< EMaterialFlag >& type, CInputStream& in);
void coutput_stream_helper(const EMaterialFlag& value, COutputStream& out);

namespace NMaterialTypeId {
bool is_invalid_or_unknown(const CGuid& type);
} // namespace NMaterialTypeId

// Every kind of material the game has, as sorted lists. Some of the parameters' names are guesses.
namespace NGraphicsMaterial {
typedef rstl::reserved_vector< rstl::memory_array< const SMaterialFunctionDesc >, 2 > TDescriptions;

// Without a match -1, and no letters.
EMaterialDataType MaterialDataTypeFromFourCC(const CFourCC& code);
rstl::optional_object< CFourCC > FourCCFromMaterialDataType(EMaterialDataType type);
EMaterialDataId MaterialDataIdFromFourCC(const CFourCC& code);
rstl::optional_object< CFourCC > FourCCFromMaterialDataId(EMaterialDataId id);
EMaterialFlag MaterialFlagFromFourCC(const CFourCC& code);
rstl::optional_object< CFourCC > FourCCFromMaterialFlag(EMaterialFlag flag);

void SetMaterialDescriptions(const TDescriptions& descriptions);
const SMaterialFunctionDesc* FindMaterialFunctionDesc(const CGuid& type);
void VisitMaterialFunctionDescs(void (*visit)(const SMaterialFunctionDesc& desc, void* context), void* context);
bool IsCoreMaterialType(const CGuid& type);
EMaterialDataType MaterialDataTypeFromMaterialDataId(EMaterialDataId id);
bool IsColorPass(EMaterialPass pass);
bool IsSortedGeometryPass(EMaterialPass pass);
rstl::vector< CGuid > EnumerateCoreExportableMaterials();
} // namespace NGraphicsMaterial
