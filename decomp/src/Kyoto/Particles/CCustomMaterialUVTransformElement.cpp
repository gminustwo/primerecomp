#include "Kyoto/Particles/CCustomMaterialUVTransformElement.hpp"

#include "Kyoto/Math/CMath.hpp"
#include "Kyoto/Math/CRelAngle.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "Kyoto/Particles/CParticleDataFactory.hpp"
#include "Kyoto/Particles/NParticleSceneNode.hpp"
#include "rstl/new.hpp"

CCustomMaterialUVTransformElement::CCustomMaterialUVTransformElement(
    CElementTypeReal& offsetX, CElementTypeReal& offsetY, CElementTypeReal& scaleX,
    CElementTypeReal& scaleY, CElementTypeReal& rotation, CElementTypeReal& mode)
: IElement_Sub6(NEvaluator::kVT_CustomMaterialTextureTransform,
                NEvaluator::kET_CustomMaterialUVTransformElement, offsetX, offsetY, scaleX, scaleY,
                rotation, mode) {}

CCustomMaterialUVTransformElement*
CCustomMaterialUVTransformElement::LoadFromStream(CBuildContext& ctx, CInputStream& in) {
  CElementTypeReal offsetX = CParticleDataFactory::GetRealElement(ctx, in);
  CElementTypeReal offsetY = CParticleDataFactory::GetRealElement(ctx, in);
  CElementTypeReal scaleX = CParticleDataFactory::GetRealElement(ctx, in);
  CElementTypeReal scaleY = CParticleDataFactory::GetRealElement(ctx, in);
  CElementTypeReal rotation = CParticleDataFactory::GetRealElement(ctx, in);
  CElementTypeReal mode = CParticleDataFactory::GetRealElement(ctx, in);
  return new ("NA", nullptr)
      CCustomMaterialUVTransformElement(offsetX, offsetY, scaleX, scaleY, rotation, mode);
}

bool CCustomMaterialUVTransformElement::GetValue(const NEvaluator::CVarContext& ctx, int frame,
                                                 CVector4f& out) const {
  float offsetX;
  float offsetY;
  float scaleX;
  float scaleY;
  float rotation;
  float mode;
  mInput1->GetValue(ctx, frame, offsetX);
  mInput2->GetValue(ctx, frame, offsetY);
  mInput3->GetValue(ctx, frame, scaleX);
  mInput4->GetValue(ctx, frame, scaleY);
  mInput5->GetValue(ctx, frame, rotation);
  mInput6->GetValue(ctx, frame, mode);
  out = NParticleSceneNode::pack_texture_transform(offsetX, offsetY, scaleX, scaleY,
                                                   CRelAngle::FromDegrees(rotation),
                                                   uint(CMath::NeonMax(mode, 0.f)));
  return true;
}
