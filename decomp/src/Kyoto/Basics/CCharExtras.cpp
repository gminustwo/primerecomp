#include "Kyoto/Basics/CCharExtras.hpp"

#define SPACE CCharExtras::kCF_Space
#define BREAK (CCharExtras::kCF_Space | CCharExtras::kCF_LineBreak)
#define DIGIT CCharExtras::kCF_Digit
#define UPPER (CCharExtras::kCF_Letter | CCharExtras::kCF_UpperCase)
#define LOWER (CCharExtras::kCF_Letter | CCharExtras::kCF_LowerCase)
#define UPHEX (UPPER | CCharExtras::kCF_HexLetter)
#define LOHEX (LOWER | CCharExtras::kCF_HexLetter)
#define SLASH CCharExtras::kCF_PathSeparator

const uchar CCharExtras::skAppCharFlags[256] = {
    0,     0,     0,     0,     0,     0,     0,     0,     // 00
    0,     SPACE, BREAK, 0,     0,     BREAK, 0,     0,     // 08
    0,     0,     0,     0,     0,     0,     0,     0,     // 10
    0,     0,     0,     0,     0,     0,     0,     0,     // 18
    SPACE, 0,     0,     0,     0,     0,     0,     0,     // 20
    0,     0,     0,     0,     0,     0,     0,     SLASH, // 28
    DIGIT, DIGIT, DIGIT, DIGIT, DIGIT, DIGIT, DIGIT, DIGIT, // 0
    DIGIT, DIGIT, 0,     0,     0,     0,     0,     0,     // 8
    UPHEX, UPHEX, UPHEX, UPHEX, UPHEX, UPHEX, UPHEX, UPPER, // @
    UPPER, UPPER, UPPER, UPPER, UPPER, UPPER, UPPER, UPPER, // H
    UPPER, UPPER, UPPER, UPPER, UPPER, UPPER, UPPER, UPPER, // P
    UPPER, UPPER, UPPER, 0,     SLASH, 0,     0,     0,     // X
    0,     LOHEX, LOHEX, LOHEX, LOHEX, LOHEX, LOHEX, LOWER, // `
    LOWER, LOWER, LOWER, LOWER, LOWER, LOWER, LOWER, LOWER, // h
    LOWER, LOWER, LOWER, LOWER, LOWER, LOWER, LOWER, LOWER, // p
    LOWER, LOWER, LOWER, 0,     0,     0,     0,     0,     // x
};
