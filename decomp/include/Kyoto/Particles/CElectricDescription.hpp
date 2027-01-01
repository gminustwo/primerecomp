#pragma once

#include "Kyoto/CToken.hpp"
#include "Kyoto/Particles/CParticleDescription.hpp"
#include "rstl/optional_object.hpp"
#include "types.h"

class CGenDescription;
class CSwooshDescription;

// An electric arc, as the files describe it. The names of the members are guesses after the GameCube game's.
class CElectricDescription : public CParticleDescription {
public:
  CElectricDescription();
  ~CElectricDescription() override;

  bool Compile(CBuildContext& ctx) override;

  bool ReferencesLight() const;
  static uint ResType();

  CElementTypeInt mLifetime;       // LIFE: a line's, in ticks
  CElementTypeInt mSystemLifetime; // SLIF
  CElementTypeReal mRate;          // GRAT
  CElementTypeInt mLineCount;      // SCNT
  CElementTypeInt mSegmentCount;   // SSEG
  CElementTypeColor mColor;
  CElementTypeEmitter mStartEmitter; // IEMT
  CElementTypeEmitter mEndEmitter;   // FEMT
  CElementTypeReal mAmplitude;       // AMPL
  CElementTypeReal mAmplitudeDelta;  // AMPD
  CElementTypeReal x148_;            // LWDS: of the lines' width (a guess)
  CElementTypeReal mLineWidth1;
  CElementTypeReal mLineWidth2;
  CElementTypeReal mLineWidth3;
  CElementTypeColor mLineColor1;
  CElementTypeColor mLineColor2;
  CElementTypeColor mLineColor3;
  rstl::optional_object< TToken< CSwooshDescription > > mSwoosh;
  rstl::optional_object< TToken< CSwooshDescription > > mLineSwoosh; // draws the lines
  rstl::optional_object< TToken< CGenDescription > > mStartParticles; // GPSM
  rstl::optional_object< TToken< CGenDescription > > mEndParticles;   // EPSM
  float mSleepDistanceSq;                                             // 0: it never sleeps
  bool mZERY;
};
CHECK_SIZEOF(CElectricDescription, 0x1d8);
CHECK_OFFSETOF(CElectricDescription, mSwoosh, 0x180);
CHECK_OFFSETOF(CElectricDescription, mLineSwoosh, 0x194);
CHECK_OFFSETOF(CElectricDescription, mEndParticles, 0x1bc);
CHECK_OFFSETOF(CElectricDescription, mSleepDistanceSq, 0x1d0);
