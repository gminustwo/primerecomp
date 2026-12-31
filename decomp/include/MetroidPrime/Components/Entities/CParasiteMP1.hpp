#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/BodyState/CBodyStateInfoMP1.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "MetroidPrime/Enemies/CWallCrawlerMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CDamageInfoMP1;
class CDamageVulnerabilityMP1;
class CEntityInfoMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CParasiteMP1 : public CEntityMP1 {
public:
  CParasiteMP1(CPatternedMP1::EFlavorType flavor, const CEntityInfoMP1& info, const CTransform4f& xf,
               const CModelDataMP1& model, const CPatternedInfoMP1& patterned, CBodyStateInfoMP1::EBodyType bodyType,
               float maxTelegraphReactDist, float advanceWpRadius, float f1, float alignAngVel, float f2,
               float stuckTimeThreshold, float collisionCloseMargin, float parasiteSearchRadius,
               float parasiteSeparationDist, float parasiteSeparationWeight, float parasiteAlignmentWeight,
               float parasiteCohesionWeight, float destinationSeekWeight, float forwardMoveWeight,
               float playerSeparationDist, float playerSeparationWeight, float playerObstructionMinDist,
               float haltDelay, bool disableMove, CWallCrawlerMP1::EType type,
               const CDamageVulnerabilityMP1& vulnerability, const CDamageInfoMP1& damage, CObjectId haltSfx,
               CObjectId getUpSfx, CObjectId crouchSfx, CObjectId sfx1, CObjectId sfx2, float f3, float f4,
               const CActorParametersMP1& actor, float f5, bool b1, bool b2);
  ~CParasiteMP1() override;

private:
  char x20_[0xaa0];
};
CHECK_SIZEOF(CParasiteMP1, 0xac0);
