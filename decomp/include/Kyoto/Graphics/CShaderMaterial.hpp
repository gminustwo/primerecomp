#pragma once

#include "types.h"

class CMaterialInstance;

// Where a shader's variables come from.
class CShaderMaterial {
public:
  CShaderMaterial(const CMaterialInstance& instance);

  inline const CMaterialInstance& GetInstance() const { return *mInstance; }

private:
  const CMaterialInstance* mInstance;
};
