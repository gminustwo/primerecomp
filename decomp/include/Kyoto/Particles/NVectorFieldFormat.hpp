#pragma once

#include "Kyoto/CObjectTag.hpp"
#include "Kyoto/SFactoryDefinition.hpp"
#include "types.h"

// The files of vector fields.
namespace NVectorFieldFormat {
uint QueryVectorFieldReaderVersion();
uint QueryVectorFieldWriterVersion();
CObjectTag build_tag(const CObjectId& id, const CObjectId& requester);
} // namespace NVectorFieldFormat

const CFactoryFnReturn FVectorFieldFactory(const CObjectTag& tag, const rstl::auto_ptr< uchar >& data, int size,
                                           IObjectStore* store);
SFactoryDefinition get_vector_field_factory();
