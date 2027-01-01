#pragma once

#include "Kyoto/Graphics/CGraphicsTransformCache.hpp"
#include "Kyoto/Graphics/CGraphicsVertexBufferToken.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CShaderPart;
struct SBuildShaderParams;

// What shaders call the things the engine gives them.
class CShaderUtil {
public:
  static const rstl::string& GetGLSLNameForVertexComponent(EVertexComponent component);
  // -1 when there is none of that name.
  static EVertexComponent GetVertexComponentForGLSLName(const rstl::string& name);
  static const rstl::string& GetCachedTransformName(ECachedGraphicsTransform transform);
  static ECachedGraphicsTransform GetCachedTransformForName(const rstl::string& name);
  static const rstl::string& GetMultiTexCoordDefine();
  static const rstl::string& Get1BitAlphaTestDefine();
  // The vertex part, or the compute part.
  static const CShaderPart* GetRepresentativePart(const SBuildShaderParams& params);
};
