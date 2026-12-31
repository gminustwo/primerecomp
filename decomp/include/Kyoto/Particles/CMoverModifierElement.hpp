#pragma once

#include "Kyoto/Math/CVector3f.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "types.h"

class CBuildContext;
class CInputStream;

// Changes the speed of a mover, or its position. One mover can have several of them.
class CMoverModifierElement : public IElement {
public:
  // Which way a modifier's direction is meant. The names are guesses.
  enum ESpace { kS_Parent, kS_Local, kS_World };

  inline explicit CMoverModifierElement(NEvaluator::EType type)
  : IElement(NEvaluator::kVT_MoverModifier, type), mNext(nullptr) {}
  ~CMoverModifierElement() override;

  void GatherInputs() override;

  virtual bool Apply(const CMoverElement* mover, const NEvaluator::CVarContext& ctx,
                     CVector3f& position, CVector3f& velocity) const = 0;

  bool ApplyModifierChain(const CMoverElement* mover, const NEvaluator::CVarContext& ctx,
                          CVector3f& position, CVector3f& velocity) const;

  inline CMoverModifierElement* GetNext() const { return mNext; }
  inline void SetNext(CMoverModifierElement* next) { mNext = next; }

protected:
  CMoverModifierElement* mNext;
};
CHECK_SIZEOF(CMoverModifierElement, 0x20);

class CMoverModifierElement_Sub1 : public CMoverModifierElement {
public:
  inline CMoverModifierElement_Sub1(NEvaluator::EType type, const CElementTypeBase& input1)
  : CMoverModifierElement(type), mInput1(input1.get()) {}
  ~CMoverModifierElement_Sub1() override;
  void GatherInputs() override;

protected:
  IElement* mInput1;
};
class CMoverModifierElement_Sub2 : public CMoverModifierElement_Sub1 {
public:
  inline CMoverModifierElement_Sub2(NEvaluator::EType type, const CElementTypeBase& input1,
                                    const CElementTypeBase& input2)
  : CMoverModifierElement_Sub1(type, input1), mInput2(input2.get()) {}
  ~CMoverModifierElement_Sub2() override;
  void GatherInputs() override;

protected:
  IElement* mInput2;
};
class CMoverModifierElement_Sub3 : public CMoverModifierElement_Sub2 {
public:
  inline CMoverModifierElement_Sub3(NEvaluator::EType type, const CElementTypeBase& input1,
                                    const CElementTypeBase& input2, const CElementTypeBase& input3)
  : CMoverModifierElement_Sub2(type, input1, input2), mInput3(input3.get()) {}
  ~CMoverModifierElement_Sub3() override;
  void GatherInputs() override;

protected:
  IElement* mInput3;
};
class CMoverModifierElement_Sub4 : public CMoverModifierElement_Sub3 {
public:
  inline CMoverModifierElement_Sub4(NEvaluator::EType type, const CElementTypeBase& input1,
                                    const CElementTypeBase& input2, const CElementTypeBase& input3,
                                    const CElementTypeBase& input4)
  : CMoverModifierElement_Sub3(type, input1, input2, input3), mInput4(input4.get()) {}
  ~CMoverModifierElement_Sub4() override;
  void GatherInputs() override;

protected:
  IElement* mInput4;
};

class CGravityMoverModifierElement : public CMoverModifierElement_Sub1 {
public:
  inline CGravityMoverModifierElement(CElementTypeVector& force, uchar space)
  : CMoverModifierElement_Sub1(NEvaluator::kET_GravityMoverModifierElement, force)
  , mSpace(space) {}

  static CGravityMoverModifierElement* LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                                      NEvaluator::EVarContext context,
                                                      ushort component);
  bool Apply(const CMoverElement* mover, const NEvaluator::CVarContext& ctx, CVector3f& position,
             CVector3f& velocity) const override;

private:
  uchar mSpace;
};
CHECK_SIZEOF(CGravityMoverModifierElement, 0x30);

class CWindMoverModifierElement : public CMoverModifierElement_Sub2 {
public:
  inline CWindMoverModifierElement(CElementTypeVector& wind, CElementTypeReal& strength,
                                   uchar space)
  : CMoverModifierElement_Sub2(NEvaluator::kET_WindMoverModifierElement, wind, strength)
  , mSpace(space) {}

  static CWindMoverModifierElement* LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                                   NEvaluator::EVarContext context,
                                                   ushort component);
  bool Apply(const CMoverElement* mover, const NEvaluator::CVarContext& ctx, CVector3f& position,
             CVector3f& velocity) const override;

private:
  uchar mSpace;
};
CHECK_SIZEOF(CWindMoverModifierElement, 0x38);

class CCircleMoverModifierElement : public CMoverModifierElement_Sub4 {
public:
  CCircleMoverModifierElement(CElementTypeVector& center, const CVector3f& axis,
                              CElementTypeReal& angle, CElementTypeReal& speed,
                              CElementTypeReal& radius);

  static CCircleMoverModifierElement* LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                                     NEvaluator::EVarContext context,
                                                     ushort component);
  bool Apply(const CMoverElement* mover, const NEvaluator::CVarContext& ctx, CVector3f& position,
             CVector3f& velocity) const override;

private:
  CVector3f mCosAxis;
  CVector3f mSinAxis;
};
CHECK_SIZEOF(CCircleMoverModifierElement, 0x58);

class CCollisionMoverModifierElement : public CMoverModifierElement_Sub2 {
public:
  CCollisionMoverModifierElement(CElementTypeReal& radius, CElementTypeReal& bounce);

  static CCollisionMoverModifierElement* LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                                        NEvaluator::EVarContext context,
                                                        ushort component);
  bool Apply(const CMoverElement* mover, const NEvaluator::CVarContext& ctx, CVector3f& position,
             CVector3f& velocity) const override;
};
CHECK_SIZEOF(CCollisionMoverModifierElement, 0x30);

class CSwirlMoverModifierElement : public CMoverModifierElement_Sub4 {
public:
  CSwirlMoverModifierElement(CElementTypeVector& center, CElementTypeVector& axis,
                             CElementTypeReal& strength, CElementTypeReal& speed);

  static CSwirlMoverModifierElement* LoadFromStream(CBuildContext& ctx, CInputStream& in,
                                                    NEvaluator::EVarContext context,
                                                    ushort component);
  bool Apply(const CMoverElement* mover, const NEvaluator::CVarContext& ctx, CVector3f& position,
             CVector3f& velocity) const override;
};
CHECK_SIZEOF(CSwirlMoverModifierElement, 0x40);
