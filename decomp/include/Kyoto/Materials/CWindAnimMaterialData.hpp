#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Math/CVector4f.hpp"

struct SWindImpulseDataPOD {
  SWindImpulseDataPOD();

  CVector3f mFrom;
  float xc_;
  CVector3f mTo;
  float x1c_;
  CVector2f mFadeScaleBias; // with the distance, as a light does
  float x28_;
  float x2c_;
  CVector4f mFadeCoefficients;
};
CHECK_SIZEOF(SWindImpulseDataPOD, 0x40);

// What the shaders that bend plants read. The names of the fields that no function tells are open.
struct SWindDataPOD {
  static const CVector3f skDefaultDirection;
  static const float skDefaultMagnitude;

  SWindDataPOD();

  CVector3f mDirection; // times the strength
  float mMagnitude;
  CVector3f mAmplitude;
  float mTime;
  CVector3f x20_;
  float x2c_;
  CVector3f x30_;
  float x3c_;
  SWindImpulseDataPOD mImpulses[2];
};
CHECK_SIZEOF(SWindDataPOD, 0xc0);

class CWindAnimMaterialData : public CMaterialData {
public:
  CWindAnimMaterialData(EMaterialDataId id);

  void SetImpulse(uint which, const CVector3f& from, const CVector3f& to, float attnEnd,
                  float attnStart, float param2, float param3);

  inline const SWindDataPOD& GetWindAnimData() const { return mData; }
  inline SWindDataPOD& WindAnimData() { return mData; } // the name is a guess

private:
  SWindDataPOD mData;
};
CHECK_SIZEOF(CWindAnimMaterialData, 0xd0);
