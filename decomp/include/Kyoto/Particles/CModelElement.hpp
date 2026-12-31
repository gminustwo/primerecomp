#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CElementArray.hpp"
#include "Kyoto/Particles/IElement.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/vector.hpp"
#include "types.h"

// Which of an element's models a particle has.
struct SModelSelectionInfo {
  ushort mIndex;
};
CHECK_SIZEOF(SModelSelectionInfo, 0x2);

class CModelElement : public IElement {
public:
  inline explicit CModelElement(NEvaluator::EType type)
  : IElement(NEvaluator::kVT_Model, type) {}

  virtual const CToken* GetModel(int index) const = 0;
};

class CModelElement_Sub1 : public CModelElement {
public:
  inline CModelElement_Sub1(NEvaluator::EType type, const CElementTypeBase& input1)
  : CModelElement(type), mInput1(input1.get()) {}
  ~CModelElement_Sub1() override;

  void GatherInputs() override;
  bool SwapInput(IElement* from, IElement* to) override;

protected:
  IElement* mInput1;
};

class CModelElementConstant : public CModelElement {
public:
  explicit CModelElementConstant(const CToken& model);
  ~CModelElementConstant() override;

  bool GetAllAssets(rstl::vector< CToken >& assets) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame,
                SModelSelectionInfo& out) const override;
  bool GetConstValue(SModelSelectionInfo& out) const override;
  int GetAssetCount() const override { return 1; }
  bool IsNodeConst() const override { return true; }
  bool IsNodeUsingTime() const override { return false; }
  const CToken* GetModel(int index) const override;

private:
  CToken mModel;
};
CHECK_SIZEOF(CModelElementConstant, 0x28);

// A model by its number.
class CModelElementSelection : public CModelElement_Sub1 {
public:
  CModelElementSelection(rstl::vector< CToken >&& models, CElementTypeInt& index);
  ~CModelElementSelection() override;

  bool GetAllAssets(rstl::vector< CToken >& assets) const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame,
                SModelSelectionInfo& out) const override;
  bool GetConstValue(SModelSelectionInfo& out) const override;
  int GetAssetCount() const override { return mModels.size(); }
  const CToken* GetModel(int index) const override;

private:
  rstl::vector< CToken > mModels;
};
CHECK_SIZEOF(CModelElementSelection, 0x30);

// One of several model elements. The numbers count through the models of all of them.
class CModelElementSelection2 : public CElementArrayBase {
public:
  CModelElementSelection2(CElementTypeInt& index, int count);
  ~CModelElementSelection2() override;

  void Init(); // when all are there

  bool GetAllAssets(rstl::vector< CToken >& assets) const override;
  int GetAssetCount() const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame,
                SModelSelectionInfo& out) const override;
  bool GetConstValue(SModelSelectionInfo& out) const override;
  const CToken* GetModel(int index) const;

private:
  short mModelCount; // -1 before Init
};
CHECK_SIZEOF(CModelElementSelection2, 0x38);

// Makes it a CModelElement.
class CModelElementSelection2Wrapper : public CModelElement {
public:
  inline explicit CModelElementSelection2Wrapper(CModelElementSelection2* selection)
  : CModelElement(NEvaluator::kET_ModelElementSelection2), mSelection(selection) {}
  ~CModelElementSelection2Wrapper() override;

  bool GetAllAssets(rstl::vector< CToken >& assets) const override;
  int GetAssetCount() const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame,
                SModelSelectionInfo& out) const override;
  bool GetConstValue(SModelSelectionInfo& out) const override;
  const CToken* GetModel(int index) const override;
  void GatherInputs() override;

private:
  rstl::single_ptr< CModelElementSelection2 > mSelection;
};
CHECK_SIZEOF(CModelElementSelection2Wrapper, 0x20);

// One of a model's meshes.
class CModelMeshElementSelection : public CModelElement_Sub1 {
public:
  CModelMeshElementSelection(CToken& model, CElementTypeInt& mesh);
  ~CModelMeshElementSelection() override;

  bool GetAllAssets(rstl::vector< CToken >& assets) const override;
  int GetAssetCount() const override;
  bool GetValue(const NEvaluator::CVarContext& ctx, int frame,
                SModelSelectionInfo& out) const override;
  bool GetConstValue(SModelSelectionInfo& out) const override;
  const CToken* GetModel(int index) const override;

private:
  CToken mModel;
  ushort mMeshCount;
};
CHECK_SIZEOF(CModelMeshElementSelection, 0x38);
