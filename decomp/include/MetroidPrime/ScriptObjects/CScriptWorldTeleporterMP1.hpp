#pragma once

#include "Kyoto/CObjectId.hpp"
#include "MetroidPrime/CEntityMP1.hpp"
#include "rstl/string.hpp"
#include "types.h"

class CVector3f;

// Takes the player to another world.
class CScriptWorldTeleporterMP1 : public CEntityMP1 {
public:
  enum ETeleporterType { kTT_NoTransition, kTT_Elevator, kTT_Text };

  CScriptWorldTeleporterMP1(const CEntityInfoMP1& info, CObjectId world, CObjectId area);
  // Most of what the GameCube game was told about the elevator and the text isn't used any more.
  CScriptWorldTeleporterMP1(const CEntityInfoMP1& info, CObjectId world, CObjectId area, CObjectId playerCharacter,
                            const rstl::string& character, const rstl::string& animation,
                            const CVector3f& playerScale, CObjectId platformModel, const CVector3f& platformScale,
                            CObjectId backgroundModel, const CVector3f& backgroundScale, bool upElevator,
                            CObjectId sound, uchar volume, uchar panning);
  CScriptWorldTeleporterMP1(const CEntityInfoMP1& info, CObjectId world, CObjectId area, CObjectId sound,
                            uchar volume, uchar panning, CObjectId font, CObjectId string, bool fadeWhite,
                            float charFadeIn, float charsPerSecond, float showDelay,
                            const rstl::string& text, bool b1, float f1, float f2, float f3);
  ~CScriptWorldTeleporterMP1() override;

  void AcceptScriptMsg(EScriptObjectMessage msg, TUniqueId sender, CStateManager& mgr) override;

  void TryEnableTransition(CStateManager& mgr);

private:
  CObjectId mWorldId;
  CObjectId mAreaId;
  ETeleporterType mType;
  bool mUpElevator : 1;
  bool mInTransition : 1;
  bool mFadeWhite : 1;
  CObjectId mStringId;
  rstl::string x58_; // new, only kept
};
CHECK_SIZEOF(CScriptWorldTeleporterMP1, 0x70);
