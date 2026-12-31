#pragma once

#include "Kyoto/Math/CMatrix3f.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/CSectionedElementData.hpp"
#include "Kyoto/Particles/CElementArray.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

class CEESelection : public CElementArray2T< CVector3f, CVector3f > {
public:
  CEESelection(CElementTypeInt& index, int count);
};
CHECK_SIZEOF(CEESelection, 0x30);

class CEESimpleEmitter : public IElement_Sub2 {
public:
  CEESimpleEmitter(CElementTypeVector& position, CElementTypeVector& velocity);

  static CEESimpleEmitter* LoadFromStream(CBuildContext& ctx, CInputStream& in);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool IsNodeUsingTime() const override { return false; }
  bool Compile(CBuildContext& ctx, IElement* parent) override;
};
CHECK_SIZEOF(CEESimpleEmitter, 0x28);

// On a sphere, and away from its center.
class CVESphere : public IElement_Sub3 {
public:
  CVESphere(CElementTypeVector& center, CElementTypeReal& radius, CElementTypeReal& speed);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVESphere, 0x30);

class CVESphereWithVariance : public IElement_Sub7 {
public:
  CVESphereWithVariance(CElementTypeVector& center, CElementTypeReal& radius,
                        CElementTypeReal& speed, CElementTypeInt& sections,
                        CElementTypeReal& variance, CElementTypeInt& aroundSections,
                        CElementTypeReal& aroundVariance);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool Compile(CBuildContext& ctx, IElement* parent) override;
  void FinalizeRef(CBuildContext& ctx) override;

  CSectionedElementData mSections;
};
CHECK_SIZEOF(CVESphereWithVariance, 0x60);

class CVEEllipsoid : public IElement_Sub4 {
public:
  CVEEllipsoid(CElementTypeVector& center, CElementTypeVector& radii, CElementTypeVector& rotation,
               CElementTypeReal& speed, bool onSurface);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  bool mOnSurface;
};
CHECK_SIZEOF(CVEEllipsoid, 0x40);

class CVEEllipsoidWithVariance : public IElement_Sub8 {
public:
  CVEEllipsoidWithVariance(CElementTypeVector& center, CElementTypeVector& radii,
                           CElementTypeVector& rotation, CElementTypeReal& speed, bool onSurface,
                           CElementTypeInt& sections, CElementTypeReal& variance,
                           CElementTypeInt& aroundSections, CElementTypeReal& aroundVariance);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool Compile(CBuildContext& ctx, IElement* parent) override;
  void FinalizeRef(CBuildContext& ctx) override;

  CSectionedElementData mSections;
  bool mOnSurface;
};
CHECK_SIZEOF(CVEEllipsoidWithVariance, 0x70);

// On a part of a sphere: angles in degrees, around the forward direction.
class CVEAngleSphere : public IElement_Sub6 {
public:
  CVEAngleSphere(CElementTypeVector& center, CElementTypeReal& radius, CElementTypeReal& speed,
                 CElementTypeRotation& rotation, CElementTypeReal& xAngle,
                 CElementTypeReal& yAngle);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVEAngleSphere, 0x48);

class CVEAngleSphereWithVariance : public IElement_Sub11 {
public:
  CVEAngleSphereWithVariance(CElementTypeVector& center, CElementTypeRotation& rotation,
                             CElementTypeReal& minAngle, CElementTypeReal& maxAngle,
                             CElementTypeInt& sections, CElementTypeReal& variance,
                             CElementTypeReal& aroundAngle, CElementTypeInt& aroundSections,
                             CElementTypeReal& aroundVariance, CElementTypeReal& radius,
                             CElementTypeReal& speed);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool Compile(CBuildContext& ctx, IElement* parent) override;
  void FinalizeRef(CBuildContext& ctx) override;

  CSectionedElementData mSections;
};
CHECK_SIZEOF(CVEAngleSphereWithVariance, 0x80);

// Forward is another direction here, and two angles stand for the rotation.
class CVEAngleSphere_Deprecated : public IElement_Sub7 {
public:
  CVEAngleSphere_Deprecated(CElementTypeVector& center, CElementTypeReal& radius,
                            CElementTypeReal& speed, CElementTypeReal& xBias,
                            CElementTypeReal& yBias, CElementTypeReal& xAngle,
                            CElementTypeReal& yAngle);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool IsNodeUsingTime() const override { return false; }
};
CHECK_SIZEOF(CVEAngleSphere_Deprecated, 0x50);

// Somewhere on a rectangle. With a spread angle, the velocity turns away from its middle.
class CVEPlane : public IElement_Sub4 {
public:
  CVEPlane(CElementTypeVector& center, const CVector3f& rotation, float spreadAngle,
           CElementTypeVector& velocity, CElementTypeReal& xRange, CElementTypeReal& zRange);

  static void ModifyWithSpreadAngle(const CVector3f& position, float xRange, float zRange,
                                    float spreadCos, float spreadSin, const CVector3f& velocity,
                                    CVector3f& out);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool IsNodeUsingTime() const override { return false; }

private:
  CMatrix3f mRotation;
  float mSpreadAngle; // radians, if it isn't 0
  float mSpreadCos;
  float mSpreadSin;
  bool mHasSpread;
};
CHECK_SIZEOF(CVEPlane, 0x70);

class CVEPlaneWithVariance : public IElement_Sub8 {
public:
  CVEPlaneWithVariance(CElementTypeVector& center, const CVector3f& rotation,
                       CElementTypeReal& speed, CElementTypeReal& xRange, CElementTypeReal& zRange,
                       float spreadAngle, CElementTypeInt& xSections, CElementTypeReal& xVariance,
                       CElementTypeInt& zSections, CElementTypeReal& zVariance);

  bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& position,
                CVector3f& velocity) const override;
  bool Compile(CBuildContext& ctx, IElement* parent) override;
  void FinalizeRef(CBuildContext& ctx) override;

  CSectionedElementData mSections;
  CMatrix3f mRotation;
  float mSpreadSin;
  float mSpreadCos;
  bool mHasSpread;
};
CHECK_SIZEOF(CVEPlaneWithVariance, 0x98);
