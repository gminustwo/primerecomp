#pragma once

// What characters can do, and how. The names are the GameCube game's.
namespace pas {
enum ELocomotionType : int {
  kLT_Invalid = -1,
  kLT_Crouch = 0,
  kLT_Relaxed = 1,
  kLT_Lurk = 2,
  kLT_Combat = 3,
  kLT_Internal4 = 4,
  kLT_Internal5 = 5,
  kLT_Internal6 = 6,
  kLT_Internal7 = 7,
  kLT_Internal8 = 8,
  kLT_Internal9 = 9,
  kLT_Internal10 = 10,
  kLT_Internal11 = 11,
  kLT_Internal12 = 12,
  kLT_Internal13 = 13,
  kLT_Internal14 = 14
};

enum ELocomotionAnim : int {
  kLA_Invalid = -1,
  kLA_Idle,
  kLA_Walk,
  kLA_Run,
  kLA_BackUp,
  kLA_StrafeLeft,
  kLA_StrafeRight,
  kLA_StrafeUp,
  kLA_StrafeDown
};

// The numbers are what the animation databases call the states; the GameCube game counted them.
enum EAnimationState : int {
  kAS_Invalid = -1,
  kAS_Fall = int(0xe91ab8b1),
  kAS_Getup = 0x61af9c24,
  kAS_LieOnGround = int(0xe5a792e4),
  kAS_Step = int(0xf5f5e540),
  kAS_Death = 0x5aeee357,
  kAS_Locomotion = 0x5b462eff,
  kAS_KnockBack = int(0xa160b084),
  kAS_MeleeAttack = 0xa8b400a,
  kAS_Turn = int(0xc6b218ea),
  kAS_LoopAttack = int(0xfa53a3ee),
  kAS_LoopReaction = int(0xc60c5c2c),
  kAS_GroundHit = int(0x8515b223),
  kAS_Generate = int(0xe507b2d8),
  kAS_Jump = 0x5605088c,
  kAS_Hurled = 0x2143efa,
  kAS_Slide = int(0xea207740),
  kAS_Taunt = int(0x899303f4),
  kAS_Scripted = int(0xeb010221),
  kAS_ProjectileAttack = int(0xa161d5e8),
  kAS_Cover = int(0xbff20fb0),
  kAS_WallHang = int(0xc338b697),
  kAS_AdditiveIdle = int(0x951ca6bc),
  kAS_AdditiveAim = 0x3f34d6f3,
  kAS_AdditiveAimGrid = int(0xd181ae70), // new in Remastered; the name is a guess
  kAS_AdditiveFlinch = 0x9cd932a,
  kAS_AdditiveReaction = 0x30ddd82f,
};

enum EHurledState : int {
  kHS_Invalid = -1,
  kHS_KnockIntoAir,
  kHS_KnockLoop,
  kHS_KnockDown,
  kHS_StrikeWall,
  kHS_StrikeWallFallLoop,
  kHS_OutOfStrikeWall,
  kHS_Six,
  kHS_Seven
};

enum EFallState : int { kFS_Invalid = -1, kFS_Zero, kFS_One, kFS_Two };

enum EReactionType : int { kRT_Invalid = -1, kRT_Zero, kRT_One, kRT_Two, kRT_Three };

enum EAdditiveReactionType : int {
  kART_Invalid = -1,
  kART_Electrocution,
  kART_One,
  kART_Two,
  kART_IceBreakout,
  kART_Four,
  kART_Five,
  kART_Six,
  kART_Seven
};

enum EJumpType : int { kJT_Invalid = -1, kJT_Normal, kJT_One, kJT_Ambush };

enum EJumpState : int {
  kJS_Invalid = -1,
  kJS_IntoJump,
  kJS_AmbushJump,
  kJS_Loop,
  kJS_OutOfJump,
  kJS_WallBounceLeft,
  kJS_WallBounceRight
};

enum EStepDirection : int {
  kSD_Invalid = -1,
  kSD_Forward = 0,
  kSD_Backward = 1,
  kSD_Left = 2,
  kSD_Right = 3,
  kSD_Up = 4,
  kSD_Down = 5
};

enum EStepType : int { kStep_Normal = 0, kStep_Dodge = 1, kStep_BreakDodge = 2, kStep_RollDodge = 3 };

enum ESeverity : int {
  kS_Invalid = -1,
  kS_Zero = 0,
  kS_One = 1,
  kS_Two = 2,
  kS_Three = 3,
  kS_Four = 4,
  kS_Five = 5,
  kS_Six = 6,
  kS_Seven = 7,
  kS_Eight = 8
};

enum EGetupType : int { kGetup_Invalid = -1, kGetup_Zero = 0, kGetup_One = 1, kGetup_Two = 2 };

enum ELoopState : int { kLS_Invalid = -1, kLS_Begin, kLS_Loop, kLS_End };

enum ELoopAttackType : int { kLAT_Invalid = -1, kLAT_Zero, kLAT_One, kLAT_Two, kLAT_Three };

enum EGenerateType : int {
  kGType_Invalid = -1,
  kGType_Zero,
  kGType_One,
  kGType_Two,
  kGType_Three,
  kGType_Four,
  kGType_Five,
  kGType_Six,
  kGType_Seven,
  kGType_Eight
};

enum ESlideType : int { kSlide_Invalid = -1, kSlide_Zero = 0 };

enum ETauntType : int { kTT_Invalid = -1, kTT_Zero, kTT_One, kTT_Two };

enum ECoverState : int { kCS_Invalid = -1, kCS_IntoCover, kCS_Cover, kCS_Lean, kCS_OutOfCover };

enum ECoverDirection : int { kCD_Invalid = -1, kCD_Left, kCD_Right };

enum ETurnDirection : int { kTD_Invalid = -1, kTD_Right, kTD_Left };

enum EWallHangState : int {
  kWHS_Invalid = -1,
  kWHS_IntoJump,
  kWHS_JumpArc,
  kWHS_JumpAirLoop,
  kWHS_IntoWallHang,
  kWHS_WallHang,
  kWHS_Five,
  kWHS_OutOfWallHang,
  kWHS_OutOfWallHangTurn,
  kWHS_DetachJumpLoop,
  kWHS_DetachOutOfJump
};
} // namespace pas


enum EBodyStateCmd : int {
  kBSC_Getup,
  kBSC_Step,
  kBSC_Die,
  kBSC_KnockDown,
  kBSC_KnockBack,
  kBSC_MeleeAttack,
  kBSC_ProjectileAttack,
  kBSC_LoopAttack,
  kBSC_LoopReaction,
  kBSC_LoopHitReaction,
  kBSC_ExitState,
  kBSC_LeanFromCover,
  kBSC_NextState,
  kBSC_MaintainVelocity,
  kBSC_Generate,
  kBSC_Hurled,
  kBSC_Jump,
  kBSC_Slide,
  kBSC_Taunt,
  kBSC_Scripted,
  kBSC_Cover,
  kBSC_WallHang,
  kBSC_Locomotion,
  kBSC_AdditiveIdle,
  kBSC_AdditiveAim,
  kBSC_AdditiveFlinch,
  kBSC_AdditiveReaction,
  kBSC_StopReaction
};
