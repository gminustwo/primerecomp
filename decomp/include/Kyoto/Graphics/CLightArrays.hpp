#pragma once

#include "Kyoto/Graphics/NRenderMemory.hpp"
#include "rstl/memory_array.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CLightSceneNode;

// The lights of one picture, all of them and by kind. The lists lie in memory that goes with them.
class CLightArrays {
public:
  typedef rstl::memory_array< const CLightSceneNode* const > CLightNodes;

  CLightArrays();
  CLightArrays(const CLightArrays&) = delete;
  ~CLightArrays();

  bool HasLights() const;
  rstl::memory_array< const int > GetPositionalQueryIndices() const;
  CLightNodes GetLights() const;
  CLightNodes GetPositionalLights() const;
  CLightNodes GetPointLights() const;
  CLightNodes GetSpotLights() const;
  CLightNodes GetDirectionalLights() const;

  void ReserveLights(int count);
  void InsertSpotLight(const CLightSceneNode& light);
  void InsertPointLight(const CLightSceneNode& light);
  void InsertDirectionalLight(const CLightSceneNode& light);
  // Where a positional light's answer is on whether anything of it can be seen.
  void InsertSpotQuery(const CLightSceneNode& light, int index);
  void InsertPointQuery(const CLightSceneNode& light, int index);
  void Append(const CLightArrays& other);

  void RemoveSpotLight(const CLightSceneNode& light);
  void RemovePointLight(const CLightSceneNode& light);
  void RemoveDirectionalLight(const CLightSceneNode& light);
  void Clear();
  // Takes out up to so many lights; those with a certain flag stay.
  rstl::vector< const CLightSceneNode* > ReleaseLights(int maxCount);
  rstl::vector< const CLightSceneNode* > ReleasePositionalLights(int maxCount);

private:
  typedef rstl::vector< const CLightSceneNode*, NRenderMemory::TReferenceAllocator > CNodeVector;

  static void RemoveNode(CNodeVector& nodes, const CLightSceneNode* light);

  NRenderMemory::TAllocator mAllocator;
  CNodeVector mLights;
  CNodeVector mPositionalLights;
  CNodeVector mPointLights;
  CNodeVector mSpotLights;
  CNodeVector mDirectionalLights;
  rstl::vector< int, NRenderMemory::TReferenceAllocator > mPositionalQueryIndices;
};
CHECK_SIZEOF(CLightArrays, 0xa8);
