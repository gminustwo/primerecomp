#include "Kyoto/Particles/IElement.hpp"

CElementTypeBool::CElementTypeBool(IElement* element) : CElementTypeBase(element) {}
CElementTypeInt::CElementTypeInt(IElement* element) : CElementTypeBase(element) {}
CElementTypeReal::CElementTypeReal(IElement* element) : CElementTypeBase(element) {}
CElementTypeVector::CElementTypeVector(IElement* element) : CElementTypeBase(element) {}
CElementTypeRotation::CElementTypeRotation(IElement* element) : CElementTypeBase(element) {}
CElementTypeColor::CElementTypeColor(IElement* element) : CElementTypeBase(element) {}
CElementTypeEmitter::CElementTypeEmitter(IElement* element) : CElementTypeBase(element) {}
CElementTypeMover::CElementTypeMover(CMoverElement* element) : mElement(element) {}
CElementTypeMoverModifier::CElementTypeMoverModifier(CMoverModifierElement* element)
: mElement(element) {}
CElementTypeTexture::CElementTypeTexture(IElement* element) : CElementTypeBase(element) {}
CElementTypeTextureTransform::CElementTypeTextureTransform(IElement* element)
: CElementTypeBase(element) {}
CElementTypeCustomMaterialTextureTransform::CElementTypeCustomMaterialTextureTransform(
    IElement* element)
: CElementTypeBase(element) {}
CElementTypeModel::CElementTypeModel(IElement* element) : CElementTypeBase(element) {}
CElementTypeVelocityMod::CElementTypeVelocityMod(IElement* element) : CElementTypeBase(element) {}
CElementTypeComplex::CElementTypeComplex(IElement* element) : CElementTypeBase(element) {}
CElementTypeVectorField::CElementTypeVectorField(IElement* element) : CElementTypeBase(element) {}
