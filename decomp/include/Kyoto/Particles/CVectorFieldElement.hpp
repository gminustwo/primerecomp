#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

class CVector3f;
class CVectorField;

// A field of vectors from a file.
class CVectorFieldElement : public IElement {
public:
  explicit CVectorFieldElement(const CToken& token);
  ~CVectorFieldElement() override;

  void Evaluate(const CVector3f& position, CVector3f& out) const;

  bool GetAllAssets(rstl::vector< CToken >& assets) const override;
  int GetAssetCount() const override { return 1; }
  bool IsNodeConst() const override { return false; }
  bool IsNodeUsingTime() const override { return false; }

private:
  TLockedToken< CVectorField > mField;
};
CHECK_SIZEOF(CVectorFieldElement, 0x30);
