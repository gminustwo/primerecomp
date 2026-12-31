#pragma once

#include "Kyoto/Alloc/TPooledThreadAllocator.hpp"
#include "Kyoto/Particles/NEvaluator.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CBuildContext;
class CColor4f16;
class CQuaternion;
class CToken;
class CTransform4f;
class CVector4f;
class IElement;
struct SModelSelectionInfo;
struct SUVTransform;

// What an element's value depends on; only there from its compilation until it's cleared.
class CElementDep {
public:
  typedef rstl::vector< IElement*,
                        rstl_pool::TPooledThreadAllocator< IAllocator::ECategory(21) > >
      TInputs;

  CElementDep(IElement* parent, IElement* owner);
  ~CElementDep();

  static inline void* operator new(size_t size) {
    return CMemoryPooled::AllocPooled(size, true, IAllocator::ECategory(21), nullptr);
  }
  static inline void operator delete(void* ptr) { CMemoryPooled::FreePooled(ptr); }

  void Reserve(ulong count); // more than there are
  void Add(IElement* input);
  void Add(const rstl::memory_array< IElement* const >& inputs);
  void SetParent(IElement* parent);
  void InitSubInputs();
  void Finish();
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const;
  void FinalizeRef(CBuildContext& ctx);
  bool SwappedInput_Icky(IElement* from, IElement* to);
  bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context, ushort system);
  void Clear();
  void ClearCompile();

  inline IElement* GetParent() const { return mParent; }

private:
  friend class IElement;

  int mId;
  IElement* mOwner;
  IElement* mParent;
  TInputs mInputs;
  // The names of the first three are guesses.
  bool mIsConstant : 1;
  bool mIsInitialOnly : 1;         // only has a value at the start
  bool mIsInitialOnlyResolved : 1; // an input does, but this has one later
  bool mIsUsingTime : 1;
  bool mIsUsingPosition : 1;
  bool mIsCapableOfKillingParticle : 1;
  bool mHasAddlVarRef : 1;
  bool mHasParticlePropertyRef : 1;
  int x2c_;
};
CHECK_SIZEOF(CElementDep, 0x30);

struct SUVElementSet {
  static SUVElementSet Default();

  float mMinX;
  float mMinY;
  float mMaxX;
  float mMaxY;
  float mSlice; // of an array texture
};
CHECK_SIZEOF(SUVElementSet, 0x14);

struct SUVTransform {
  void GetTransform(CTransform4f& xf) const;

  static const float skUvTransformDefaults[5];
  static const SUVTransform skDefaultInstance;

  float mOffsetX;
  float mOffsetY;
  float mScaleX;
  float mScaleY;
  float mRotation; // in degrees, around the middle
  bool mValid;
};
CHECK_SIZEOF(SUVTransform, 0x18);

// A node of a particle effect's formulas. GetValue answers false if there's no value, and leaves
// what it was given alone.
class IElement {
public:
  IElement(NEvaluator::EValueType valueType, NEvaluator::EType type,
           NEvaluator::EValueFlags flags = NEvaluator::kVF_None);
  virtual ~IElement();

  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, bool& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, void* out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, int& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, float& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector4f& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CColor4f16& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CQuaternion& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVElementSet& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, SUVTransform& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame,
                        SModelSelectionInfo& out) const;
  virtual bool GetValue(const NEvaluator::CVarContext& ctx, int frame, CVector3f& a,
                        CVector3f& b) const;
  virtual bool GetConstValue(bool& out) const;
  virtual bool GetConstValue(int& out) const;
  virtual bool GetConstValue(float& out) const;
  virtual bool GetConstValue(CVector3f& out) const;
  virtual bool GetConstValue(CColor4f16& out) const;
  virtual bool GetConstValue(CQuaternion& out) const;
  virtual bool GetConstValue(SUVElementSet& out) const;
  virtual bool GetConstValue(SUVTransform& out) const;
  virtual bool GetConstValue(SModelSelectionInfo& out) const;
  virtual bool GetConstValue(CVector3f& a, CVector3f& b) const;
  virtual bool UpdateWithContext(const NEvaluator::CVarContext& ctx) const;
  virtual const CToken* GetValueTexture() const;
  virtual bool GetAllAssets(rstl::vector< CToken >& assets) const;
  virtual int GetAssetCount() const;
  virtual int GetNativeType() const;
  virtual bool IsNodeConst() const;
  virtual bool IsNodeInitialOnly() const;
  virtual bool IsNodeUsingTime() const;
  virtual bool IsNodeAddVarRef() const;
  virtual bool IsNodeParticlePropertyRef() const;
  virtual bool IsNodeVelMod_UsingPosition() const;
  virtual bool IsNodeCapableOfKillingParticle() const;
  virtual bool DoesNodeFinalizePosition() const;
  virtual void GatherInputs();
  virtual bool Compile(CBuildContext& ctx, IElement* parent);
  virtual void Clear();
  virtual bool ClearCompile();
  // Whether something other than the inputs says if the value is constant.
  virtual bool GetConstOverride(bool& constant) const;
  // Whether it can still have its value later when an input only has one at the start.
  virtual bool ResolveInitialOnlyConflict();
  virtual void FinalizeRef(CBuildContext& ctx);
  virtual int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs,
                        NEvaluator::EVarContext context, CBuildContext& ctx) const;
  virtual bool RebaseComplexOp(CBuildContext& ctx, IElement* parent);
  virtual bool ModifyInputsForStorage(CBuildContext& ctx, NEvaluator::EVarContext context,
                                      ushort system);
  virtual bool SwapInput(IElement* from, IElement* to);

  void InitInputs(IElement* parent);

  // As far as compiled, which these do first if need be.
  bool IsConstant(IElement* parent);
  bool IsUsingTime(IElement* parent);
  bool IsUsingPosition(IElement* parent);
  bool IsCapableOfKillingParticle(IElement* parent);
  bool IsInitialOnly(IElement* parent);
  bool HasAddlVarRef(IElement* parent);
  bool IsConstantAfterStart(IElement* parent);
  bool NeedsStorage(IElement* parent);

  bool GetIsConstant() const;
  bool GetIsInitialOnly() const;
  bool GetIsConstantAfterStart() const;
  bool GetIsUsingTime() const;
  bool GetIsUsingPosition() const;
  bool GetIsCapableOfKillingParticle() const;
  bool GetHasAddlVarRef() const;
  bool GetHasParticlePropertyRef() const;
  bool GetIsParentAddlVarRef() const;
  bool IsSwappableValueType() const;

  static void Initialize();
  static void StatView();
  static bool IsArrayTextureEvaluator(const IElement* element);

  inline NEvaluator::EValueType GetValueType() const {
    return NEvaluator::EValueType(mValueType);
  }
  inline NEvaluator::EType GetType() const { return NEvaluator::EType(mType); }
  inline CElementDep* GetDep() const { return mDep; }

protected:
  void ReserveInputs(ulong count);
  void AddInput(IElement* input);
  void AddInputs(const rstl::memory_array< IElement* const >& inputs);
  static bool SwapInputHelper(IElement* from, IElement* to, IElement** inputs, int count);

private:
  friend class CElementDep;

  inline void Prepare(IElement* parent); // guess

  ushort mValueType : 5;
  ushort mValueFlags : 11;
  ushort mType;
  CElementDep* mDep;
};
CHECK_SIZEOF(IElement, 0x18);

// Elements by what they give, so that they can't be mixed up. They don't own them.
class CElementTypeBase {
public:
  inline explicit CElementTypeBase(IElement* element) : mElement(element) {}

  inline IElement* get() const { return mElement; }
  inline IElement* operator->() const { return mElement; }
  inline void reset(IElement* element) {
    delete mElement;
    mElement = element;
  }

  void AccumulateToInputList(CElementDep::TInputs& inputs);

protected:
  IElement* mElement;
};

class CElementTypeBool : public CElementTypeBase {
public:
  explicit CElementTypeBool(IElement* element);
};
class CElementTypeInt : public CElementTypeBase {
public:
  explicit CElementTypeInt(IElement* element);
};
class CElementTypeReal : public CElementTypeBase {
public:
  explicit CElementTypeReal(IElement* element);
};
class CElementTypeVector : public CElementTypeBase {
public:
  explicit CElementTypeVector(IElement* element);
};
class CElementTypeRotation : public CElementTypeBase {
public:
  explicit CElementTypeRotation(IElement* element);
};
class CElementTypeColor : public CElementTypeBase {
public:
  explicit CElementTypeColor(IElement* element);
};
class CElementTypeEmitter : public CElementTypeBase {
public:
  explicit CElementTypeEmitter(IElement* element);
};
class CMoverElement;
class CElementTypeMover {
public:
  explicit CElementTypeMover(CMoverElement* element);

  inline CMoverElement* get() const { return mElement; }
  inline void Clear() { mElement = nullptr; } // guess

private:
  CMoverElement* mElement;
};
class CMoverModifierElement;
class CElementTypeMoverModifier {
public:
  explicit CElementTypeMoverModifier(CMoverModifierElement* element);

  inline CMoverModifierElement* get() const { return mElement; }

private:
  CMoverModifierElement* mElement;
};
class CElementTypeTexture : public CElementTypeBase {
public:
  explicit CElementTypeTexture(IElement* element);
};
class CElementTypeTextureTransform : public CElementTypeBase {
public:
  explicit CElementTypeTextureTransform(IElement* element);
};
class CElementTypeCustomMaterialTextureTransform : public CElementTypeBase {
public:
  explicit CElementTypeCustomMaterialTextureTransform(IElement* element);
};
class CElementTypeModel : public CElementTypeBase {
public:
  explicit CElementTypeModel(IElement* element);
};
class CElementTypeVelocityMod : public CElementTypeBase {
public:
  explicit CElementTypeVelocityMod(IElement* element);
};
class CElementTypeComplex : public CElementTypeBase {
public:
  explicit CElementTypeComplex(IElement* element);
};
class CElementTypeVectorField : public CElementTypeBase {
public:
  explicit CElementTypeVectorField(IElement* element);
};

// Elements with other elements as inputs, which they delete.
class IElement_Sub1 : public IElement {
public:
  inline IElement_Sub1(NEvaluator::EValueType valueType, NEvaluator::EType type,
                       const CElementTypeBase& input1)
  : IElement(valueType, type), mInput1(input1.get()) {}
  ~IElement_Sub1() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

  void SetInput1(IElement* input);

protected:
  IElement* mInput1;
};
class IElement_Sub2 : public IElement_Sub1 {
public:
  inline IElement_Sub2(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2)
  : IElement_Sub1(valueType, type, input1), mInput2(input2.get()) {}
  ~IElement_Sub2() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput2;
};
class IElement_Sub3 : public IElement_Sub2 {
public:
  inline IElement_Sub3(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2, const CElementTypeBase& input3)
  : IElement_Sub2(valueType, type, input1, input2), mInput3(input3.get()) {}
  ~IElement_Sub3() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput3;
};
class IElement_Sub4 : public IElement_Sub3 {
public:
  inline IElement_Sub4(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2, const CElementTypeBase& input3, const CElementTypeBase& input4)
  : IElement_Sub3(valueType, type, input1, input2, input3), mInput4(input4.get()) {}
  ~IElement_Sub4() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput4;
};
class IElement_Sub5 : public IElement_Sub4 {
public:
  inline IElement_Sub5(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2, const CElementTypeBase& input3, const CElementTypeBase& input4, const CElementTypeBase& input5)
  : IElement_Sub4(valueType, type, input1, input2, input3, input4), mInput5(input5.get()) {}
  ~IElement_Sub5() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput5;
};
class IElement_Sub6 : public IElement_Sub5 {
public:
  inline IElement_Sub6(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2, const CElementTypeBase& input3, const CElementTypeBase& input4, const CElementTypeBase& input5, const CElementTypeBase& input6)
  : IElement_Sub5(valueType, type, input1, input2, input3, input4, input5), mInput6(input6.get()) {}
  ~IElement_Sub6() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput6;
};
class IElement_Sub7 : public IElement_Sub6 {
public:
  inline IElement_Sub7(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2, const CElementTypeBase& input3, const CElementTypeBase& input4, const CElementTypeBase& input5, const CElementTypeBase& input6, const CElementTypeBase& input7)
  : IElement_Sub6(valueType, type, input1, input2, input3, input4, input5, input6), mInput7(input7.get()) {}
  ~IElement_Sub7() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput7;
};
class IElement_Sub8 : public IElement_Sub7 {
public:
  inline IElement_Sub8(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2, const CElementTypeBase& input3, const CElementTypeBase& input4, const CElementTypeBase& input5, const CElementTypeBase& input6, const CElementTypeBase& input7, const CElementTypeBase& input8)
  : IElement_Sub7(valueType, type, input1, input2, input3, input4, input5, input6, input7), mInput8(input8.get()) {}
  ~IElement_Sub8() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput8;
};
class IElement_Sub9 : public IElement_Sub8 {
public:
  inline IElement_Sub9(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2, const CElementTypeBase& input3, const CElementTypeBase& input4, const CElementTypeBase& input5, const CElementTypeBase& input6, const CElementTypeBase& input7, const CElementTypeBase& input8, const CElementTypeBase& input9)
  : IElement_Sub8(valueType, type, input1, input2, input3, input4, input5, input6, input7, input8), mInput9(input9.get()) {}
  ~IElement_Sub9() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput9;
};
class IElement_Sub10 : public IElement_Sub9 {
public:
  inline IElement_Sub10(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2, const CElementTypeBase& input3, const CElementTypeBase& input4, const CElementTypeBase& input5, const CElementTypeBase& input6, const CElementTypeBase& input7, const CElementTypeBase& input8, const CElementTypeBase& input9, const CElementTypeBase& input10)
  : IElement_Sub9(valueType, type, input1, input2, input3, input4, input5, input6, input7, input8, input9), mInput10(input10.get()) {}
  ~IElement_Sub10() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput10;
};
class IElement_Sub11 : public IElement_Sub10 {
public:
  inline IElement_Sub11(NEvaluator::EValueType valueType, NEvaluator::EType type, const CElementTypeBase& input1, const CElementTypeBase& input2, const CElementTypeBase& input3, const CElementTypeBase& input4, const CElementTypeBase& input5, const CElementTypeBase& input6, const CElementTypeBase& input7, const CElementTypeBase& input8, const CElementTypeBase& input9, const CElementTypeBase& input10, const CElementTypeBase& input11)
  : IElement_Sub10(valueType, type, input1, input2, input3, input4, input5, input6, input7, input8, input9, input10), mInput11(input11.get()) {}
  ~IElement_Sub11() override;
  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput11;
};

// Reads a variable of the system, the particle or one of its parts.
class CElementAddVar : public IElement {
public:
  CElementAddVar(NEvaluator::EValueType valueType, NEvaluator::EType type,
                 const NEvaluator::SAddVarAddress& address, ushort component);

  bool IsNodeUsingTime() const override { return false; }
  bool IsNodeAddVarRef() const override { return true; }
  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;

  inline const NEvaluator::SAddVarAddress& GetAddress() const { return mAddress; }

  // The variable got another number.
  bool FixUpRefForRemappedVar(uint id, const NEvaluator::SAddVarAddress& address);

protected:
  NEvaluator::SAddVarAddress mAddress;
  ushort mComponent;
};
CHECK_SIZEOF(CElementAddVar, 0x20);

// Reads a variable of the effect this one belongs to, whose place is known later.
class CElementParentAddlVar : public CElementAddVar {
public:
  CElementParentAddlVar(NEvaluator::EValueType valueType, NEvaluator::EType type,
                        const NEvaluator::SAddVarAddress& address);

  void FinalizeRef(CBuildContext& ctx) override;
  int GatherRef(rstl::vector< NEvaluator::SAddVarAddress >& refs, NEvaluator::EVarContext context,
                CBuildContext& ctx) const override;

  void FinalizeRefUsingParent(CBuildContext& parent);
  void UpdateAddVarAddress(const NEvaluator::SAddVarAddress& address);
};
CHECK_SIZEOF(CElementParentAddlVar, 0x20);
