#pragma once

#include "GuiSys/NGuiMapFormat.hpp"
#include "Kyoto/CObjectId.hpp"
#include "Kyoto/Math/CVector3f.hpp"
#include "MetroidPrime/CMapAreaMP1.hpp"
#include "rstl/key_value_vector.hpp"
#include "rstl/rc_ptr.hpp"
#include "rstl/single_ptr.hpp"
#include "rstl/string.hpp"
#include "rstl/vector.hpp"
#include "types.h"

class CGuiMap;
class CMapWorldInfoMP1;
class CStateManager;
class IWorldMP1;

// The map of a level.
class CMapWorldMP1 {
public:
  typedef rstl::key_value_vector< CObjectId, rstl::ncrc_ptr< CMapAreaMP1 > > TAreas;

  CMapWorldMP1(const CGuiMap* map);
  ~CMapWorldMP1();

  bool HasMapArea(const CObjectId& area) const;
  const rstl::ncrc_ptr< CMapAreaMP1 >& GetMapArea(const CObjectId& area) const;
  rstl::vector< CObjectId > GetVisibleAreas(const CStateManager& mgr, const IWorldMP1& world,
                                            const CMapWorldInfoMP1& info) const;
  bool IsMapAreaValid(const CStateManager& mgr, const IWorldMP1& world, const CObjectId& area,
                      bool needsMap) const;
  void RecalculateWorldSphere(const CStateManager& mgr, const CMapWorldInfoMP1& info,
                              const IWorldMP1& world) const;
  CVector3f ConstrainToWorldVolume(const CVector3f& point, const CVector3f& offset,
                                   const CVector3f& lookVec) const;
  void CopyMappableObjectData(rstl::single_ptr< NGuiMapFormat::CMappableObjectData >& out) const;

  inline const rstl::string& GetName() const { return mName; }
  inline const TAreas& GetAreas() const { return mAreas; }
  inline const CVector3f& GetWorldSpherePoint() const { return mWorldSpherePoint; }
  inline float GetWorldSphereRadius() const { return mWorldSphereRadius; }

private:
  void AssembleMappableObjectData();

  rstl::string mName;
  mutable TAreas mAreas; // whoever is asked for gets an entry
  mutable CVector3f mWorldSpherePoint;
  mutable float mWorldSphereRadius;
  mutable float mWorldSphereHalfDepth;
  rstl::single_ptr< NGuiMapFormat::CMappableObjectData > mMappableObjectData;
};
CHECK_SIZEOF(CMapWorldMP1, 0x60);
