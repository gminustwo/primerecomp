#pragma once

#include "rstl/growable_reserved_vector.hpp"
#include "rstl/ncrc_ptr.hpp"

class IPrimitiveShapeData;

// The shapes something can be touched on. The name is a guess.
typedef rstl::growable_reserved_vector< rstl::ncrc_ptr< IPrimitiveShapeData >, 1 > TPrimitiveShapeList;
