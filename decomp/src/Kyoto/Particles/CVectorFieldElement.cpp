#include "Kyoto/Particles/CVectorFieldElement.hpp"

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CVectorField.hpp"

CVectorFieldElement::CVectorFieldElement(const CToken& token)
: IElement(NEvaluator::kVT_Vector, NEvaluator::kET_VectorFieldElement), mField(token) {}

CVectorFieldElement::~CVectorFieldElement() {}

bool CVectorFieldElement::GetAllAssets(rstl::vector< CToken >& assets) const {
  assets.reserve(ulong(assets.size()) + 1);
  assets.push_back(mField);
  return true;
}

void CVectorFieldElement::Evaluate(const CVector3f& position, CVector3f& out) const {
  mField->ComputeFieldVector(position, out);
}
