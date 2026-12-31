#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "types.h"

class CActorParametersMP1;
class CDamageInfoMP1;
class CModelDataMP1;
class CPatternedInfoMP1;
class CTransform4f;
struct SLdrFar_MP1Typedef;

// Only its size and how it is made are known here, until the class is written: then its own header takes over.
class CChozoGhostMP1 : public CEntityMP1 {
public:
  enum EStartStyle : int;
  // How likely it is to do what.
  class CBehaveChance {
  public:
    CBehaveChance(const SLdrFar_MP1Typedef& chances);

  private:
    char x0_[0x20];
  };

  CChozoGhostMP1(const CEntityInfoMP1& info, const CTransform4f& xf, const CModelDataMP1& model,
                 const CActorParametersMP1& actor, const CPatternedInfoMP1& patterned, float hearingRadius,
                 float fadeOutDelay, float attackDelay, float freezeTime, CObjectId projectile1,
                 const CDamageInfoMP1& projectileDamage1, CObjectId projectile2,
                 const CDamageInfoMP1& projectileDamage2, const CBehaveChance& chance1, const CBehaveChance& chance2,
                 const CBehaveChance& chance3, CObjectId soundImpact, float x430, CObjectId sfxFadeIn,
                 CObjectId sfxFadeOut, uint behaviorEnabled, float x438, EStartStyle startStyle,
                 float hurlRecoverTime, CObjectId projectileVisor, CObjectId soundProjectileVisor, float x444,
                 float x448, int nearChance, int midChance, bool x454);
  ~CChozoGhostMP1() override;

private:
  char x20_[0x9e0];
};
CHECK_SIZEOF(CChozoGhostMP1, 0xa00);
