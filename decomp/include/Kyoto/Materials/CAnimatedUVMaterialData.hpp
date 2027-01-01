#pragma once

#include "Kyoto/Materials/CMaterialData.hpp"

class CTransform4f;

// The first two rows of a transform.
struct SAnimUvTransform {
  inline SAnimUvTransform() { MakeIdentity(); }

  void CopyFromTransform4f(const CTransform4f& xf);
  void MakeIdentity();
  float GetUTranslation() const;

  float m[2][4];
};
CHECK_SIZEOF(SAnimUvTransform, 0x20);

class CAnimatedUVMaterialData : public CMaterialData {
public:
  // The names are those of the options they lead to.
  enum EMode { kM_General, kM_SimpleTransU };
  static const int kTransforms = 3;

  CAnimatedUVMaterialData(EMaterialDataId id, EMode mode);
  ~CAnimatedUVMaterialData() override;

  inline EMode GetMode() const { return mMode; }
  inline const SAnimUvTransform& GetTransform(int which) const { return mTransforms[which]; }
  inline SAnimUvTransform& Transform(int which) { return mTransforms[which]; }

private:
  EMode mMode;
  SAnimUvTransform mTransforms[kTransforms];
};
CHECK_SIZEOF(CAnimatedUVMaterialData, 0x78);
