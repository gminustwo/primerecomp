#pragma once

#include "Kyoto/Graphics/CSHProbe.hpp"
#include "Kyoto/Materials/CMaterialData.hpp"
#include "Kyoto/Math/CVector2f.hpp"
#include "Kyoto/Math/CVector4f.hpp"
#include "rstl/vector.hpp"

class CColor4f;
class CLight;
class CLightSceneNode;
class CTransform4f;

// The lights nearest to a mesh; the rest go into one probe.
class CLightMaterialData : public CMaterialData {
public:
  // As the shaders want it.
  struct SCachedLight {
    SCachedLight() = default;
    SCachedLight(const CVector3f& color, const CVector3f& position, const CVector3f& direction,
                 const CVector4f& distanceCoefficients, const CVector2f& distanceScaleBias,
                 const CVector2f& angleScaleBias, float xc);

    static SCachedLight BlackPointLight();
    static void Initialize(const CTransform4f& xf, const CLight& light, SCachedLight& out);

    // A vector and one more number: a register of the shader's.
    struct SRegister {
      inline SRegister() = default;
      inline SRegister(const CVector3f& vector, float w) : mVector(vector), mW(w) {}

      CVector3f mVector;
      float mW;
    };

    SRegister mColor;
    SRegister mPosition;  // and the scale of the angle's cosine
    SRegister mDirection; // to the light, and the bias of the cosine
    CVector2f mDistanceScaleBias;
    CVector2f x38_;
    CVector4f mDistanceCoefficients;
  };

  CLightMaterialData(EMaterialDataId id, uint maxLights);
  ~CLightMaterialData() override;

  void Reset();
  void SetMaxLightCount(ushort count);
  void AddBlackLight();
  void AddLight(const CLightSceneNode* node, const CLight& light, const CTransform4f& xf);
  void AddOverflowLight(const CVector3f& direction, const CColor4f& color, const CTransform4f& xf);
  void EndOverflowLights();

  inline int GetLightCount() const { return mLightCount; }
  inline const SCachedLight* GetLights() const { return mLights.data(); }
  inline const CSHProbe< CVector3f, 9 >& GetOverflowLight() const { return mOverflowLight; }

private:
  void Resize(uint count);

  ushort mLightCount;
  ushort mMaxLightCount;
  rstl::vector< uchar > mTypes;
  rstl::vector< SCachedLight > mLights;
  CSHProbe< CVector3f, 9 > mOverflowLight;
};
CHECK_SIZEOF(CLightMaterialData::SCachedLight, 0x50);
CHECK_SIZEOF(CLightMaterialData, 0xa8);
