#pragma once

#include "Kyoto/Materials/CPermutation.hpp"
#include "Kyoto/Materials/MaterialTechnique.hpp"
#include "types.h"

class CMaterial;
class CShader;

// Goes through the shaders the materials have. The names of the function and what it is given are guesses.
class IMaterialShaderVisitor {
public:
  virtual ~IMaterialShaderVisitor() {}
  virtual void VisitShader(const CMaterial& material, EMaterialTechnique technique,
                           const NMaterialUtil::CPermutation& permutation, const CShader* shader, int references,
                           bool used) = 0;
};
