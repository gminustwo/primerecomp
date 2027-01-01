// Maxwell (SM 5.x) shader binary -> Metal Shading Language, or Vulkan GLSL (key->glsl; contract in shader.h).
//
// The binary is an NVN header (0x30), the shader program header (SPH, 0x50; graphics stages), then
// instructions in groups of four 64-bit words (one scheduling word + three instructions).
// Registers are emitted as `uint` variables; float ops use as_type<> conversions. Shaders with
// branches become a `switch (pc)` state machine with explicit SSY/PBK/PCNT stacks.
//
// GLSL: the instruction body is generated in the MSL spelling and converted by glsl_rewrite() (a token-aware
// pass: as_type<T>() -> as_u/as_f overloads, float4 -> vec4, ulong -> uint64_t, char()/short() casts -> sx8/sx16,
// in.x / out.x stage I/O -> GLSL globals and built-ins), helpers with MSL names (saturate, fmin, clz, mulhi, ...)
// are defined in the GLSL prelude, and the structurally different constructs (texture lookups, global memory,
// half-float packing, subgroup shuffles, barriers, discard, declarations and entry point) are emitted per dialect.
// The MSL text is byte-identical to the MSL-only translator (tools/test_translate.c checks it).
#if defined(_WIN32)
#include <malloc.h>  // alloca
#endif
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shader.h"

uint64_t maxwell_gmem_base, maxwell_gmem_size;
bool maxwell_gmem_window;
int maxwell_gmem_windows;
bool maxwell_gmem_address, maxwell_no_int64, maxwell_flat_stacks;

// (GLSL) Global memory in several windows (shader.h maxwell_gmem_windows)?
static bool gmem_many(void) { return maxwell_gmem_window && (maxwell_gmem_windows > 1 || maxwell_gmem_address); }
bool maxwell_clip_distances;
const uint8_t *maxwell_dbg_code;
uint32_t maxwell_dbg_pc;
int maxwell_dbg_reg;
const uint8_t *maxwell_dbg_vs;

#define RZ 255
#define LMEM_WORDS 256  // local memory per invocation (1 KB)
#define PT 7

typedef struct {
    char *buf;
    size_t len, cap;
} Str;

static void sp(Str *s, const char *fmt, ...) {
    va_list ap, ap2;
    va_start(ap, fmt);
    va_copy(ap2, ap);
    int n = vsnprintf(NULL, 0, fmt, ap);
    va_end(ap);
    if (s->len + n + 1 > s->cap) {
        s->cap = (s->len + n + 1) * 2;
        s->buf = realloc(s->buf, s->cap);
    }
    vsnprintf(s->buf + s->len, n + 1, fmt, ap2);
    va_end(ap2);
    s->len += n;
}

typedef struct {
    const uint8_t *code;   // first instruction group
    size_t ninsts;         // number of 8-byte words to scan
    int stage;
    const ShaderKey *key;
    ShaderInfo *info;
    Str body;
    uint8_t reg_used[256];
    uint8_t pred_used[8];
    uint32_t in_attr_mask, out_attr_mask;
    uint32_t vs_in_comp[32];
    bool uses_branches, uses_cc, uses_local, uses_vid, uses_iid, uses_frag_coord, uses_front_facing, uses_lane;
    bool uses_rscale;  // resolution-scale table (fragment/compute only)
    uint32_t flat_mask;           // fragment inputs using constant (flat) interpolation
    uint32_t noperspective_mask;  // fragment inputs using pass (linear) interpolation
    uint32_t omap_target, omap_depth;
    int tex_slot[8192];           // texture index -> Metal slot + 1
    bool tex_weak[64];            // slot type only guessed (from a size query): the next sample decides
    bool fail;
    bool branchy;  // program uses the pc state machine
    bool flat_stacks;  // (GLSL, maxwell_flat_stacks) its stacks are pairs of uvec4 (ssy_a, ssy_b, ...): stk_set, stk_get
    int ipa_mode;  // interpolation mode of the IPA being translated (-1 for plain loads)
    int ipa_mul;   // its multiplier register (mode 1: the result is the "pass" value attr/w times this register)
    // GLSL (fields kept last: the MSL path's layout, including its out-of-range reg_used writes, is unchanged)
    bool glsl;               // emit Vulkan GLSL: dialect-specific constructs here, the rest via glsl_rewrite()
    bool uses_gmem_store;    // STG present: the gmem buffer is not readonly
    uint32_t cbuf_need[18];  // highest constant vec4 index + 1 per cbuf (array size of the GLSL block)
    uint32_t reg_cbuf[256];  // a register last set from a constant buffer word: 1 + (cbuf << 16 | byte offset), else 0
    int cc_write;            // the instruction being translated writes CC from its result (set_reg): 1 integer, 2 float
    // geometry stage (GLSL only)
    int gs_nverts;           // input vertices per primitive (key->gs_in)
    const char *gs_vtx;      // the ALD being translated: its vertex handle (register), NULL for vertex 0
    bool gs_writes_layer;
    uint32_t gs_out_topo, gs_max_verts, gs_invocations;  // from the SPH
    int gs_emits;            // (geometry) ShaderInfo.gs_emits
    // (GLSL) bindless handles read from an array in a constant buffer (TEX.B, the handle from LDC c[k][Ri + off] with
    // Ri = element * stride): the register's word as 1 + (cbuf << 16 | off) and the stride, the body offset just
    // before that LDC (where hix<r> = Ri / stride is put once a TEX.B uses r), and which hix<r> are declared
    uint32_t reg_cbuf_dyn[256];
    uint32_t reg_dyn_stride[256];
    uint8_t reg_dyn_src[256];  // (and Ri)
    size_t reg_dyn_pos[256];
    uint32_t reg_scale[256]; // a register known to be a whole number times this (SHL / XMAD by an immediate), else 0
    uint8_t hix_used[256];
    uint8_t tex_hix[64];     // a texture array slot's index register (hix<r>)
    uint32_t pc;             // the instruction being translated (error messages)
    uint32_t clip_mask;      // (GLSL vertex) the clip distances written: gl_ClipDistance (maxwell_clip_distances)
} Ctx;

static uint64_t bits(uint64_t w, int lo, int n) { return (w >> lo) & ((n == 64) ? ~0ull : ((1ull << n) - 1)); }
static int64_t sbits(uint64_t w, int lo, int n) {
    int64_t v = (int64_t)bits(w, lo, n);
    return (v & (1ll << (n - 1))) ? v - (1ll << n) : v;
}

static void fail(Ctx *c, const char *fmt, ...) {
    if (c->fail) return;
    c->fail = true;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(c->info->error, sizeof c->info->error, fmt, ap);
    va_end(ap);
}

// Branch targets may point at a scheduling word; execution continues at the next instruction.
static uint32_t norm_target(int64_t t) {
    if (t >= 0 && ((t / 8) % 4) == 0) t += 8;
    return (uint32_t)t;
}
// a flow stack entry's target (20 bits, below the depths kept with it): one out of range is a case no switch has (it
// exits, as a wild target did before)
static uint32_t flow_target(int64_t t) {
    uint32_t n = norm_target(t);
    return n < 0xfffffu ? n : 0xfffffu;
}

// ------------------------------------------------------------------ operands
static const char *reg(Ctx *c, int r, char *buf) {
    if (r == RZ) return "0u";
    c->reg_used[r] = 1;
    sprintf(buf, "r%d", r);
    return buf;
}

#define R(r) reg(c, (r), alloca(16))
#define F(expr) fmt_f(alloca(512), (expr))
static char *fmt_f(char *b, const char *e) { sprintf(b, "as_type<float>(%s)", e); return b; }

static const char *pred(Ctx *c, int p, bool neg, char *buf) {
    if (p == PT) return neg ? "false" : "true";
    c->pred_used[p] = 1;
    sprintf(buf, "%sp%d", neg ? "!" : "", p);
    return buf;
}
#define P(p, n) pred(c, (p), (n), alloca(16))

static const char *cbuf_ref(Ctx *c, int idx, int64_t off, const char *dyn, char *buf) {
    c->info->cbuf_mask |= 1u << idx;
    if (off + 16 > (int64_t)c->info->cbuf_size[idx]) c->info->cbuf_size[idx] = (uint32_t)((off + 16 + 255) & ~255);
    if (dyn) c->info->cbuf_dynamic |= 1u << idx;
    if (!dyn && idx < 18 && off >= 0 && (uint32_t)(off >> 4) + 1 > c->cbuf_need[idx]) c->cbuf_need[idx] = (uint32_t)(off >> 4) + 1;
    const char *cb = c->stage == STAGE_GEOMETRY && c->key && c->key->gs_lib ? "gcb" : "cb";  // (gs_lib: beside the host's)
    if (dyn && off < 0) sprintf(buf, "cbr(%s%d, (%s) - %lldu)", cb, idx, dyn, (long long)-off);
    else if (dyn) sprintf(buf, "cbr(%s%d, (%s) + %lldu)", cb, idx, dyn, (long long)off);
    else sprintf(buf, "%s%d[%lld][%lld]", cb, idx, (long long)(off >> 4), (long long)((off >> 2) & 3));
    return buf;
}

// Operand B in its register / constant buffer / immediate forms, selected by the opcode class.
typedef enum { B_REG, B_CBUF, B_IMM } BForm;

static BForm b_form(uint64_t w) {
    uint64_t top = w >> 60;
    if (top == 0x5) return B_REG;
    if (top == 0x4) return B_CBUF;
    return B_IMM;
}

static const char *operand_b(Ctx *c, uint64_t w, bool float_imm, char *buf) {
    switch (b_form(w)) {
    case B_REG: return reg(c, (int)bits(w, 20, 8), buf);
    case B_CBUF: return cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, buf);
    default: {
        uint32_t v = (uint32_t)bits(w, 20, 19) | ((uint32_t)bits(w, 56, 1) << 19);
        if (float_imm) v <<= 12;
        else if (v & 0x80000u) v |= 0xFFF00000u;  // sign-extend 20 bits
        sprintf(buf, "0x%08xu", v);
        return buf;
    }
    }
}
#define B(fi) operand_b(c, w, (fi), alloca(128))

// The "C" operand of three-source ops: REG_39, or the cbuf/reg swap form (0x51/0x53/... classes).
static const char *operand_c_for_ffma(Ctx *c, uint64_t w, char *buf, const char **b_out, char *bbuf) {
    uint64_t op8 = w >> 56;
    if ((op8 & 0xF8) == 0x50 && (op8 & 7) != 0) {  // e.g. 0x51: B = REG_39, C = cbuf
        *b_out = reg(c, (int)bits(w, 39, 8), bbuf);
        return cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, buf);
    }
    *b_out = operand_b(c, w, true, bbuf);
    return reg(c, (int)bits(w, 39, 8), buf);
}

static void set_reg(Ctx *c, int r, const char *expr) {
    if (c->cc_write) {  // (before the RZ check: "OP RZ.CC" is a compare)
        c->uses_cc = true;
        sp(&c->body, c->cc_write == 2 ? "    { uint ccv = %s; ccz = (ccv & 0x7FFFFFFFu) == 0u; ccs = int(ccv) < 0; }\n"
                                      : "    { uint ccv = %s; ccz = ccv == 0u; ccs = int(ccv) < 0; }\n", expr);
        c->cc_write = 0;
    }
    if (r == RZ) return;
    c->reg_used[r] = 1;
    c->reg_cbuf[r] = 0;
    c->reg_cbuf_dyn[r] = 0;
    c->reg_scale[r] = 0;
    sp(&c->body, "    r%d = %s;\n", r, expr);
}

static const char *fneg_abs(const char *e, bool neg, bool abs_, char *buf) {
    if (abs_ && neg) sprintf(buf, "(-abs(%s))", e);
    else if (abs_) sprintf(buf, "abs(%s)", e);
    else if (neg) sprintf(buf, "(-%s)", e);
    else return e;
    return buf;
}
#define NA(e, n, a) fneg_abs((e), (n), (a), alloca(600))

static const char *fresult(const char *e, bool sat, char *buf) {
    if (sat) sprintf(buf, "as_type<uint>(saturate(%s))", e);
    else sprintf(buf, "as_type<uint>(%s)", e);
    return buf;
}
#define FRES(e, sat) fresult((e), (sat), alloca(700))

static const char *cmp_op(int op) {
    static const char *const ops[] = {"false", "<", "==", "<=", ">", "!=", ">=", "num", "nan",
                                      "<", "==", "<=", ">", "!=", ">=", "true"};
    return ops[op & 15];
}

// float comparison including unordered variants
static void fcmp_expr(char *out, int op, const char *a, const char *b) {
    switch (op) {
    case 0: strcpy(out, "false"); break;
    case 15: strcpy(out, "true"); break;
    case 7: sprintf(out, "(!isnan(%s) && !isnan(%s))", a, b); break;
    case 8: sprintf(out, "(isnan(%s) || isnan(%s))", a, b); break;
    default:
        if (op < 7) sprintf(out, "(%s %s %s)", a, cmp_op(op), b);
        else sprintf(out, "((%s %s %s) || isnan(%s) || isnan(%s))", a, cmp_op(op), b, a, b);
    }
}

static const char *bool_op(int op) { return op == 0 ? "&&" : op == 1 ? "||" : "!="; }

// condition-code test (CSETP, and the CC field of EXIT / BRA): zero and sign flags only
static const char *cc_cond(Ctx *c, int test) {
    switch (test) {
    case 0: return "false";
    case 15: return "true";
    case 2: case 10: return "ccz";
    case 5: case 13: return "!ccz";
    case 1: case 9: return "ccs";
    case 6: case 14: return "!ccs";
    case 4: case 12: return "(!ccz && !ccs)";
    case 3: case 11: return "(ccz || ccs)";
    }
    fail(c, "cc test %d", test);
    return "false";
}

static void icmp_expr(char *out, int op, const char *a, const char *b, bool is_signed) {
    static const char *const ops[] = {"false", "<", "==", "<=", ">", "!=", ">=", "true"};
    if (op == 0) strcpy(out, "false");
    else if (op == 7) strcpy(out, "true");
    else if (is_signed) sprintf(out, "(int(%s) %s int(%s))", a, ops[op], b);
    else sprintf(out, "(%s %s %s)", a, ops[op], b);
}

// ------------------------------------------------------------------ attributes
// Maxwell attribute space: 0x70 position, 0x80 + 16*i generic attribute i, 0x2F8 instance id,
// 0x2FC vertex id, 0x3FC front facing, 0x6C point size.
// An attribute whose address is only known at run time (ALD / IPA with an index register, the address from AL2P):
// each possible address of the stage's generic attributes is a case - the vertex inputs (16), or the varyings the
// vertex shader provides - loaded as a fixed address would be.
static bool attr_candidate(Ctx *c, uint32_t a) {
    if (c->stage == STAGE_VERTEX) return a >= 0x80 && a < 0x180;
    if (c->stage == STAGE_GEOMETRY)
        return a >= 0x80 && a < 0x280 && c->key && (c->key->vs_out_mask & (1u << ((a - 0x80) >> 4)));
    if (c->stage != STAGE_FRAGMENT || a < 0x80 || a >= 0x280) return false;
    int at = (a - 0x80) >> 4;
    return !(c->key && (c->key->vs_out_mask || c->key->glsl)) || (c->key->vs_out_mask & (1u << at));
}

static void attr_load(Ctx *c, int dst, uint32_t addr, const char *idx) {
    char e[256];
    if (idx) {
        if (dst == RZ) return;
        sp(&c->body, "    { uint aidx_ = %s + %uu; switch (aidx_) {\n", idx, addr);
        for (uint32_t a = 0x80; a < 0x280; a += 4) {
            if (!attr_candidate(c, a)) continue;
            sp(&c->body, "    case %uu:\n", a);
            attr_load(c, dst, a, NULL);
            sp(&c->body, "    break;\n");
        }
        sp(&c->body, "    default: r%d = 0u; break; } }\n", dst);
        c->reg_used[dst] = 1;
        return;
    }
    if (c->stage == STAGE_VERTEX) {
        if (addr >= 0x80 && addr < 0x280) {
            int a = (addr - 0x80) >> 4, comp = (addr >> 2) & 3;
            c->in_attr_mask |= 1u << a;
            c->vs_in_comp[a] |= 1u << comp;
            int kind = c->key ? c->key->attr_kind[a] : 0;
            if (kind == 0) sprintf(e, "as_type<uint>(in.a%d[%d])", a, comp);
            else sprintf(e, "as_type<uint>(in.a%d[%d])", a, comp);
        } else if (addr == 0x2F8) { c->uses_iid = true; strcpy(e, "iid"); }
        else if (addr == 0x2FC) { c->uses_vid = true; strcpy(e, "vid"); }
        else { sprintf(e, "0u /* attr %#x */", addr); }
    } else if (c->stage == STAGE_FRAGMENT) {
        if (addr >= 0x70 && addr < 0x80) {
            c->uses_frag_coord = true;
            int comp = (addr >> 2) & 3;
            if (comp == 0 && c->key && (c->key->x_mode & 1)) {  // mirror mode's composite: x mirrored (rscale[65].x = width)
                c->uses_rscale = true;
                strcpy(e, "as_type<uint>(rscale[65][0] - (in.pos[0] - rscale[0][2]) / rscale[0][0])");
            } else if (comp < 2) {  // guest pixel units: the render target may be allocated larger
                c->uses_rscale = true;
                sprintf(e, "as_type<uint>((in.pos[%d] - rscale[0][%d]) / rscale[0][%d])", comp, comp + 2, comp);
            } else {
                sprintf(e, "as_type<uint>(in.pos[%d])", comp);
            }
        } else if (addr >= 0x80 && addr < 0x280) {
            int a = (addr - 0x80) >> 4, comp = (addr >> 2) & 3;
            // (MSL: a mask of 0 means unknown. GLSL: the renderer always passes the vertex shader's outputs, and
            // Vulkan requires every fragment input to be a vertex output, so 0 means none.)
            if (c->key && (c->key->vs_out_mask || c->key->glsl) && !(c->key->vs_out_mask & (1u << a))) {
                strcpy(e, comp == 3 ? "0x3f800000u" : "0u");  // not provided by the vertex shader
            } else {
                c->in_attr_mask |= 1u << a;
                // IPA "pass" yields attr/w (the shader multiplies by w itself); Metal gives attr. "multiply" is the
                // pass value times a register - usually w (from the pass of position w: Metal's attr again), but a
                // shader may pass its own (the Mysterious Woods mist: 1/(v4.w * pos.w), a projective screen lookup)
                if (c->noperspective_mask & (1u << a)) {  // screen linear (SPH): the attribute itself, times IPA's
                    char mb[16];                           // multiplier in "multiply" mode
                    if (c->ipa_mode == 1 && c->ipa_mul != RZ)
                        sprintf(e, "as_type<uint>(in.v%d[%d] * as_type<float>(%s))", a, comp, reg(c, c->ipa_mul, mb));
                    else sprintf(e, "as_type<uint>(in.v%d[%d])", a, comp);
                } else if (c->ipa_mode == 0) sprintf(e, "as_type<uint>(in.v%d[%d] * in.pos.w)", a, comp);
                else if (c->ipa_mode == 1 && c->ipa_mul != RZ) {
                    char mb[16];
                    sprintf(e, "as_type<uint>(in.v%d[%d] * in.pos.w * as_type<float>(%s))", a, comp, reg(c, c->ipa_mul, mb));
                } else sprintf(e, "as_type<uint>(in.v%d[%d])", a, comp);
            }
        } else if (addr == 0x3FC) { c->uses_front_facing = true; strcpy(e, "(front_facing ? 0xFFFFFFFFu : 0u)"); }
        else if (addr == 0x2E0 || addr == 0x2E4) { sprintf(e, "as_type<uint>(point_coord[%d])", (addr >> 2) & 1); }
        else { sprintf(e, "0u /* attr %#x */", addr); }
    } else if (c->stage == STAGE_GEOMETRY) {
        // an input vertex's attribute: the handle (from ISBERD) is the vertex's index in the primitive
        char vi[128];
        snprintf(vi, sizeof vi, "min(%s, %du)", c->gs_vtx ? c->gs_vtx : "0u", c->gs_nverts - 1);
        int comp = (addr >> 2) & 3;
        bool lib = c->key && c->key->gs_lib;  // (the input vertices through the host's functions)
        if (addr >= 0x70 && addr < 0x80) {
            if (lib) sprintf(e, "as_type<uint>(gs_in_pos(%s)[%d])", vi, comp);
            else sprintf(e, "as_type<uint>(gl_in[%s].gl_Position[%d])", vi, comp);
        } else if (addr >= 0x80 && addr < 0x280) {
            int at = (addr - 0x80) >> 4;
            if (c->key && !(c->key->vs_out_mask & (1u << at))) {
                strcpy(e, comp == 3 ? "0x3f800000u" : "0u");  // not provided by the vertex shader
            } else {
                c->in_attr_mask |= 1u << at;
                if (lib) sprintf(e, "as_type<uint>(gs_in_v%d(%s)[%d])", at, vi, comp);
                else sprintf(e, "as_type<uint>(vin%d[%s][%d])", at, vi, comp);
            }
        } else if (addr == 0x6C) {
            strcpy(e, "0x3f800000u");  // point size (gl_in[].gl_PointSize needs a feature): 1
        } else {
            sprintf(e, "0u /* attr %#x */", addr);
        }
    } else {
        sprintf(e, "0u /* attr %#x */", addr);
    }
    set_reg(c, dst, e);
}

static void attr_store(Ctx *c, int src, uint32_t addr) {
    char b[16];
    const char *v = reg(c, src, b);
    if (c->glsl && c->stage == STAGE_GEOMETRY) {  // the vertex being built (OUT emits it: gs_emit)
        int comp = (addr >> 2) & 3;
        if (addr >= 0x70 && addr < 0x80) {
            sp(&c->body, "    gs_pos[%d] = as_type<float>(%s);\n", comp, v);
        } else if (addr >= 0x80 && addr < 0x280) {
            int a = (addr - 0x80) >> 4;
            c->out_attr_mask |= 1u << a;
            sp(&c->body, "    gs_v%d[%d] = as_type<float>(%s);\n", a, comp, v);
        } else if (addr == 0x64) {
            c->gs_writes_layer = true;
            sp(&c->body, "    gs_layer = int(%s);\n", v);
        } else {
            sp(&c->body, "    /* store attr %#x */\n", addr);
        }
        return;
    }
    if (c->glsl && c->stage != STAGE_VERTEX) {  // no vertex outputs in this stage (MSL: undeclared `out`)
        if (addr >= 0x80 && addr < 0x280) c->out_attr_mask |= 1u << ((addr - 0x80) >> 4);
        if (addr == 0x6C) c->info->writes_point_size = true;
        sp(&c->body, "    /* store attr %#x */\n", addr);
        return;
    }
    if (addr >= 0x70 && addr < 0x80) {
        sp(&c->body, "    out.pos[%d] = as_type<float>(%s);\n", (addr >> 2) & 3, v);
    } else if (addr >= 0x80 && addr < 0x280) {
        int a = (addr - 0x80) >> 4;
        c->out_attr_mask |= 1u << a;
        sp(&c->body, "    out.v%d[%d] = as_type<float>(%s);\n", a, (addr >> 2) & 3, v);
    } else if (addr == 0x6C) {
        c->info->writes_point_size = true;
        sp(&c->body, "    out.psize = as_type<float>(%s);\n", v);
    } else if (addr >= 0x2C0 && addr < 0x2E0 && c->glsl && maxwell_clip_distances && !(c->key && c->key->gs_follows)) {
        // clip distance 0 - 7: the primitive is cut where it's negative (NVN clips with those its shaders write). The
        // shadow decals' planes, a box around the blob: without them the blob repeated over the whole floor they cover
        int i = (int)(addr - 0x2C0) >> 2;
        c->clip_mask |= 1u << i;
        sp(&c->body, "    gl_ClipDistance[%d] = as_type<float>(%s);\n", i, v);
    } else {
        sp(&c->body, "    /* store attr %#x */\n", addr);
    }
}


// ------------------------------------------------------------------ half precision (SM53)
// Swizzle: 0 H1_H0 (both halves), 1 F32 (one f32 used for both lanes), 2 H0_H0, 3 H1_H1.
// Merge: 0 H1_H0 (pack both), 1 F32 (lane 0 as f32), 2 MRG_H0 (replace low half), 3 MRG_H1 (replace high half).
static const char *hsrc(Ctx *c, const char *v, int swz, bool neg, bool abs_, char *buf) {
    (void)c;
    char t[300];
    sprintf(t, "hx(%s, %du)", v, swz);
    if (abs_ && neg) sprintf(buf, "(-abs(%s))", t);
    else if (abs_) sprintf(buf, "abs(%s)", t);
    else if (neg) sprintf(buf, "(-%s)", t);
    else strcpy(buf, t);
    return buf;
}
#define HS(v, sw, n, ab) hsrc(c, (v), (sw), (n), (ab), alloca(400))

static void hstore(Ctx *c, int d, const char *expr, int merge, bool sat) {
    char t[2048], e[1700];
    if (sat) sprintf(e, "saturate(%s)", expr); else strcpy(e, expr);
    if (d == RZ) return;
    c->reg_used[d] = 1;
    sprintf(t, "hpack(%s, %du, r%d)", e, merge, d);
    set_reg(c, d, t);
}

// immediate halves: 9 bits of each half's top (the low 6 mantissa bits are zero) plus separate signs
static uint32_t himm(uint64_t w) {
    uint32_t lo = ((uint32_t)bits(w, 20, 9) << 6) | ((uint32_t)bits(w, 29, 1) << 15);
    uint32_t hi = ((uint32_t)bits(w, 30, 9) << 6) | ((uint32_t)bits(w, 56, 1) << 15);
    return lo | (hi << 16);
}

static bool emit_half(Ctx *c, uint64_t w) {
    int d = (int)bits(w, 0, 8), a = (int)bits(w, 8, 8);
    char t[1800], ib[32], cb[256];
    uint16_t op = (uint16_t)(w >> 48);
    // ---- HADD2 / HMUL2 (reg 5d10/5d08, cbuf 7a8x/788x, imm 7a0x/780x, 32I 2c/2a)
    int kind = -1;  // 0 add, 1 mul
    int form = -1;  // 0 reg, 1 cbuf, 2 imm, 3 32i
    if ((op & 0xfff8) == 0x5d10) { kind = 0; form = 0; }
    else if ((op & 0xfff8) == 0x5d08) { kind = 1; form = 0; }
    else if ((op & 0xfe80) == 0x7a80) { kind = 0; form = 1; }
    else if ((op & 0xfe80) == 0x7a00) { kind = 0; form = 2; }
    else if ((op & 0xfe80) == 0x7880) { kind = 1; form = 1; }
    else if ((op & 0xfe80) == 0x7800) { kind = 1; form = 2; }
    else if ((op & 0xfe00) == 0x2c00) { kind = 0; form = 3; }
    else if ((op & 0xfe00) == 0x2a00) { kind = 1; form = 3; }
    if (kind >= 0) {
        int merge, swa, swb = 0;
        bool sat, nega, absa = false, negb = false, absb = false;
        const char *bv;
        if (form == 3) {
            merge = 0; sat = bits(w, 52, 1); swa = (int)bits(w, 53, 2); nega = kind == 0 ? bits(w, 56, 1) : false;
            sprintf(ib, "0x%08xu", (uint32_t)bits(w, 20, 32)); bv = ib;
        } else {
            // field layout per Ryujinx's InstDecoders (InstHadd2*/InstHmul2*)
            merge = (int)bits(w, 49, 2); swa = (int)bits(w, 47, 2); nega = bits(w, 43, 1); absa = bits(w, 44, 1);
            if (form == 0) {
                sat = bits(w, 32, 1); absb = bits(w, 30, 1); swb = (int)bits(w, 28, 2);
                if (kind == 0) negb = bits(w, 31, 1);
                else { nega = bits(w, 31, 1); negb = false; }  // HMUL2 reg: the negate bit is A's at 31
                bv = R((int)bits(w, 20, 8));
            } else if (form == 1) {
                sat = bits(w, 52, 1); negb = kind == 0 ? bits(w, 56, 1) : false; absb = bits(w, 54, 1); swb = 1;
                bv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, cb);
            } else {
                sat = bits(w, 52, 1); swb = 0;
                sprintf(ib, "0x%08xu", himm(w)); bv = ib;
            }
        }
        sprintf(t, kind == 0 ? "(%s + %s)" : "(%s * %s)", HS(R(a), swa, nega, absa), HS(bv, swb, negb, absb));
        hstore(c, d, t, merge, sat);
        return true;
    }
    // ---- HFMA2 (reg 5d00, cr 70xx|0x80, rc 60xx|0x80, imm 70xx, 32I 28)
    form = -1;
    if ((op & 0xfff8) == 0x5d00) form = 0;
    else if ((op & 0xf880) == 0x7080) form = 1;  // b = cbuf, c = reg
    else if ((op & 0xf880) == 0x6080) form = 2;  // b = reg, c = cbuf
    else if ((op & 0xf880) == 0x7000) form = 3;  // b = imm, c = reg
    else if ((op & 0xfe00) == 0x2800) form = 4;  // 32I: c = d
    if (form >= 0) {
        int merge, swa = (int)bits(w, 47, 2), swb = 0, swc = 0;
        bool sat, negb, negc;
        const char *bv, *cv;
        char cb2[256];
        switch (form) {  // field layout per Ryujinx's InstDecoders (InstHfma2*); NegA is applied to B (same product)
        case 0:
            merge = (int)bits(w, 49, 2); sat = bits(w, 32, 1); negb = bits(w, 31, 1); negc = bits(w, 30, 1);
            swb = (int)bits(w, 28, 2); swc = (int)bits(w, 35, 2);
            bv = R((int)bits(w, 20, 8)); cv = R((int)bits(w, 39, 8));
            break;
        case 1:  // b = cbuf, c = reg
            merge = (int)bits(w, 49, 2); sat = bits(w, 52, 1); negb = bits(w, 56, 1); negc = bits(w, 51, 1);
            swb = 1; swc = (int)bits(w, 53, 2);
            bv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, cb); cv = R((int)bits(w, 39, 8));
            break;
        case 2:  // b = reg (field at 39), c = cbuf
            merge = (int)bits(w, 49, 2); sat = bits(w, 52, 1); negb = bits(w, 56, 1); negc = bits(w, 51, 1);
            swb = (int)bits(w, 53, 2); swc = 1;
            bv = R((int)bits(w, 39, 8)); cv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, cb2);
            break;
        case 3:  // b = imm, c = reg
            merge = (int)bits(w, 49, 2); sat = bits(w, 52, 1); negb = false; negc = bits(w, 51, 1);
            swb = 0; swc = (int)bits(w, 53, 2);
            sprintf(ib, "0x%08xu", himm(w)); bv = ib; cv = R((int)bits(w, 39, 8));
            break;
        default:  // 32I: c = d
            merge = 0; sat = false; negb = false; negc = bits(w, 51, 1);
            swa = (int)bits(w, 47, 2); swb = 0; swc = 0;
            sprintf(ib, "0x%08xu", (uint32_t)bits(w, 20, 32)); bv = ib; cv = R(d);
            break;
        }
        sprintf(t, "fma(%s, %s, %s)", HS(R(a), swa, false, false), HS(bv, swb, negb, false), HS(cv, swc, negc, false));
        hstore(c, d, t, merge, sat);
        return true;
    }
    // ---- HSETP2 / HSET2 (reg forms)
    if ((op & 0xfff8) == 0x5d20 || (op & 0xfff8) == 0x5d18) {
        bool setp = (op & 0xfff8) == 0x5d20;
        const char *x = HS(R(a), (int)bits(w, 47, 2), bits(w, 43, 1), bits(w, 44, 1));
        const char *y = HS(R((int)bits(w, 20, 8)), (int)bits(w, 28, 2), bits(w, 31, 1), bits(w, 30, 1));
        int cop = (int)bits(w, 35, 4), bop = (int)bits(w, 45, 2);
        const char *pp = P((int)bits(w, 39, 3), bits(w, 42, 1));
        char lx[512], ly[512];
        sp(&c->body, "    { float2 hx_ = %s, hy_ = %s; bool pp = %s;\n", x, y, pp);
        fcmp_expr(lx, cop, "hx_.x", "hy_.x");
        fcmp_expr(ly, cop, "hx_.y", "hy_.y");
        sp(&c->body, "      bool l = %s, h = %s;\n", lx, ly);
        if (setp) {
            int pa = (int)bits(w, 3, 3), pb = (int)bits(w, 0, 3);
            bool hand = bits(w, 49, 1);
            if (hand) sp(&c->body, "      l = l && h; h = !l;\n");
            if (pa != PT) { c->pred_used[pa] = 1; sp(&c->body, "      p%d = l %s pp;\n", pa, bool_op(bop)); }
            if (pb != PT) { c->pred_used[pb] = 1; sp(&c->body, "      p%d = h %s pp;\n", pb, bool_op(bop)); }
        } else {
            bool bf = bits(w, 49, 1);
            if (d != RZ) {
                c->reg_used[d] = 1;
                sp(&c->body, "      l = l %s pp; h = h %s pp;\n", bool_op(bop), bool_op(bop));
                sp(&c->body, bf ? "      r%d = (l ? 0x3c00u : 0u) | (h ? 0x3c000000u : 0u);\n"
                                : "      r%d = (l ? 0xFFFFu : 0u) | (h ? 0xFFFF0000u : 0u);\n", d);
            }
        }
        sp(&c->body, "    }\n");
        return true;
    }
    return false;
}

// ------------------------------------------------------------------ textures
static int tex_slot(Ctx *c, uint32_t index, int type, bool shadow, bool array) {
    if (index >= 8192) return 0;
    if (c->tex_slot[index]) {
        int s = c->tex_slot[index] - 1;
        if (type >= 0 && c->tex_weak[s]) {
            ShaderTexture *t = &c->info->tex[s];
            t->type = (uint8_t)type;
            t->shadow = shadow;
            t->is_array = array;
            c->tex_weak[s] = false;
        } else if (c->glsl && type >= 0 && (c->info->tex[s].type != type || c->info->tex[s].shadow != shadow)) {
            fail(c, "texture %u used as two types", index);  // one GLSL sampler type per binding
        }
        return s;
    }
    bool weak = type < 0;
    if (weak) type = TEXTYPE_2D;
    int s = c->info->ntex++;
    if (s >= 31) { fail(c, "too many textures"); return 0; }
    c->tex_slot[index] = s + 1;
    c->tex_weak[s] = weak;
    ShaderTexture *t = &c->info->tex[s];
    t->handle_offset = index * 4;
    t->type = (uint8_t)type;
    t->shadow = shadow;
    t->is_array = array;
    return s;
}

// A bindless texture (TEX.B): its handle in a register the shader loaded from a constant buffer word, which the runtime
// reads at draw time (as SUST's bindless images). One slot per word.
// count > 1 (GLSL): an array of them, element k's handle at off + k * stride, the one sampled hix<r> (one slot per
// array and index register).
static int tex_slot_bindless(Ctx *c, uint32_t src, int type, bool shadow, bool array, uint32_t count, uint32_t stride, int r) {
    uint32_t cb = (src - 1) >> 16, off = (src - 1) & 0xFFFF;
    if (count < 1) count = 1;
    for (int s = 0; s < c->info->ntex; s++) {
        ShaderTexture *t = &c->info->tex[s];
        if (!t->bindless || t->bindless_cbuf != cb || t->bindless_offset != off || t->count != count ||
            (count > 1 && (t->bindless_stride != stride || c->tex_hix[s] != r)))
            continue;
        if (c->glsl && (t->type != type || t->shadow != shadow)) fail(c, "bindless texture c%u[%#x] used as two types", cb, off);
        return s;
    }
    int s = c->info->ntex++;
    if (s >= 31) { fail(c, "too many textures"); return 0; }
    c->tex_weak[s] = false;
    ShaderTexture *t = &c->info->tex[s];
    *t = (ShaderTexture){.type = (uint8_t)type, .shadow = shadow, .is_array = array, .bindless = true,
                         .bindless_cbuf = cb, .bindless_offset = off, .count = count, .bindless_stride = count > 1 ? stride : 0};
    c->tex_hix[s] = (uint8_t)r;
    c->info->cbuf_mask |= 1u << cb;  // (the runtime reads the handle from it)
    return s;
}

// A handle from an array in a constant buffer (LDC c[k][Ri + off], Ri = element * stride: one record per light, the
// handle a word of it): the texture is an array of the first TEXB_ARRAY elements' (tex_slot_bindless), indexed by
// hix<r> = Ri / stride, taken just before the load (Ri may be reused after it). Inserted into the body only once a TEX.B
// uses the handle, so shaders without one translate as before (the same source: their SPIR-V cache entries hold).
#define TEXB_ARRAY 8
static void hix_insert(Ctx *c, int r) {
    c->hix_used[r] = 1;
    size_t at = c->reg_dyn_pos[r];
    char line[64];
    int n = snprintf(line, sizeof line, "    hix%d = r%d / %uu;\n", r, c->reg_dyn_src[r], c->reg_dyn_stride[r]);
    if (at + n <= c->body.len && !strncmp(c->body.buf + at, line, (size_t)n)) return;  // (an earlier lookup's)
    sp(&c->body, "%s", line);  // (grows the buffer; then moved into place)
    memmove(c->body.buf + at + n, c->body.buf + at, c->body.len - n - at);
    memcpy(c->body.buf + at, line, (size_t)n);
    c->reg_used[c->reg_dyn_src[r]] = 1;
    for (int i = 0; i < 256; i++)
        if (i != r && c->reg_cbuf_dyn[i] && c->reg_dyn_pos[i] > at) c->reg_dyn_pos[i] += (size_t)n;
}

static const char *tex_type_name(int t) {
    switch (t) {
    case TEXTYPE_1D: return "1d";
    case TEXTYPE_3D: return "3d";
    case TEXTYPE_CUBE: return "cube";
    case TEXTYPE_2D_ARRAY: return "2d_array";
    case TEXTYPE_CUBE_ARRAY: return "cube_array";
    case TEXTYPE_1D_ARRAY: return "1d_array";
    default: return "2d";
    }
}

// Write texture results: component mask selects which of r,g,b,a go to consecutive registers.
static void write_tex_result(Ctx *c, int slot, const char *call, uint32_t mask, int d0, int d1, bool texs, bool f16) {
    sp(&c->body, "    { float4 t = %s;\n", call);
    (void)slot;
    if (f16) {
        // TEXS/TLDS .F16: components (in mask order) packed as half pairs into d0 (lo, hi) and d1 (lo, hi)
        int comps[4], n = 0;
        for (int comp = 0; comp < 4; comp++) if (mask & (1u << comp)) comps[n++] = comp;
        char v[4][16];
        for (int i = 0; i < 4; i++) { if (i < n) sprintf(v[i], "t[%d]", comps[i]); else strcpy(v[i], "0.0f"); }
        const char *pk = c->glsl ? "      r%d = packHalf2x16(vec2(%s, %s));\n" : "      r%d = as_type<uint>(half2(half(%s), half(%s)));\n";
        if (d0 != RZ) { c->reg_used[d0] = 1; sp(&c->body, pk, d0, v[0], v[1]); }
        if (d1 != RZ) { c->reg_used[d1] = 1; sp(&c->body, pk, d1, v[2], v[3]); }
        sp(&c->body, "    }\n");
        return;
    }
    int regs[4], n = 0;
    if (texs) {
        // TEXS: up to two components in d0/d0+1, two more in d1/d1+1
        int out[4] = {d0, d0 == RZ ? RZ : d0 + 1, d1, d1 == RZ ? RZ : d1 + 1};
        for (int i = 0; i < 4; i++) regs[i] = out[i];
    } else {
        for (int i = 0; i < 4; i++) regs[i] = d0 == RZ ? RZ : d0 + i;
    }
    for (int comp = 0; comp < 4; comp++) {
        if (!(mask & (1u << comp))) continue;
        int r = regs[n++];
        if (r != RZ) c->reg_cbuf[r] = c->reg_cbuf_dyn[r] = c->reg_scale[r] = 0;  // (no longer what was tracked)
        if (r != RZ) { c->reg_used[r] = 1; sp(&c->body, "      r%d = as_type<uint>(t[%d]);\n", r, comp); }
    }
    sp(&c->body, "    }\n");
}

// Integer texel coordinates in guest units -> the (possibly larger) allocation of texture slot `slot`.
static const char *RSC2(Ctx *c, int slot, const char *fmt, ...) {
    static char bufs[4][1024];
    static int bi;
    char *o = bufs[bi++ & 3];
    char inner[700];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(inner, sizeof inner, fmt, ap);
    va_end(ap);
    // (vertex: GLSL only - MPR's fog volume writer fetches texels of a scaled render target from its vertex
    // shader; the MSL renderer binds no vertex scale table)
    if (c->stage == STAGE_VERTEX && !c->glsl) { snprintf(o, 1024, "%s", inner); return o; }
    c->uses_rscale = true;
    snprintf(o, 1024, "rsc(%s, rscale[%d])", inner, slot + 1);
    return o;
}

// TEXS / TLDS: texture_info selects target and coordinate layout
static const char *alayer(Ctx *c, const char *r, int slot, char *buf) {
    if (c->glsl) sprintf(buf, "min(%s, uint(tsize%d(0).z) - 1u)", r, slot);
    else sprintf(buf, "min(%s, t%d.get_array_size() - 1u)", r, slot);
    return buf;
}
#define ALAYER(r, slot) alayer(c, (r), (slot), alloca(96))

// GLSL texture lookup on slot `slot` (its type is final here: a conflicting use fails in tex_slot).
// co: coordinate expressions (1 for 1D, 2 for 2D, 3 for 3D / cube), layer: uint expression or NULL, dref: depth
// reference or NULL, lod_kind 0 implicit / 1 level / 2 bias (lod), off: ivec2 texel offset or NULL.
// GLSL offsets must be constants, so register offsets move the coordinates by offset / size of the level
// (level 0 for implicit-LOD lookups). Non-fragment stages have no implicit LOD: level 0 (+ bias).
static void glsl_sample(Ctx *c, char *out, int slot, const char *const *co, const char *layer, const char *dref,
                        int lod_kind, const char *lod, const char *off) {
    if (c->fail) { strcpy(out, "vec4(0.0f)"); return; }  // e.g. a type conflict: tex[slot] is not this lookup's type
    const ShaderTexture *t = &c->info->tex[slot];
    int type = t->type;
    bool cube = type == TEXTYPE_CUBE || type == TEXTYPE_CUBE_ARRAY;
    int n = (type == TEXTYPE_1D || type == TEXTYPE_1D_ARRAY) ? 1 : (type == TEXTYPE_2D || type == TEXTYPE_2D_ARRAY) ? 2 : 3;
    if (c->stage != STAGE_FRAGMENT && lod_kind != 1) {
        if (lod_kind == 0) lod = "0.0f";
        lod_kind = 1;
    }
    if (t->shadow && type == TEXTYPE_3D) { fail(c, "3d shadow texture"); strcpy(out, "vec4(0.0f)"); return; }
    if (layer && type != TEXTYPE_1D_ARRAY && type != TEXTYPE_2D_ARRAY && type != TEXTYPE_CUBE_ARRAY) {
        fail(c, "array lookup on a 3d texture");  // TEX .3D with the array bit
        strcpy(out, "vec4(0.0f)");
        return;
    }
    char L[600], xs[1600], P[2000];
    if (lod_kind == 1) snprintf(L, sizeof L, "int(%s)", lod); else strcpy(L, "0");
    if (n == 1) {
        if (off) snprintf(xs, sizeof xs, "(%s + float((%s).x) / float(tsize%d(%s).x))", co[0], off, slot, L);
        else snprintf(xs, sizeof xs, "%s", co[0]);
    } else if (n == 2) {
        if (off) snprintf(xs, sizeof xs, "(vec2(%s, %s) + vec2(%s) / vec2(tsize%d(%s).xy))", co[0], co[1], off, slot, L);
        else snprintf(xs, sizeof xs, "vec2(%s, %s)", co[0], co[1]);
    } else {
        if (off && !cube) snprintf(xs, sizeof xs, "vec3(vec2(%s, %s) + vec2(%s) / vec2(tsize%d(%s).xy), %s)", co[0], co[1], off, slot, L, co[2]);
        else snprintf(xs, sizeof xs, "vec3(%s, %s, %s)", co[0], co[1], co[2]);  // cube lookups take no offset
    }
    const char *extra = NULL;  // separate compare argument (cube array shadow)
    if (!t->shadow) {
        if (layer) snprintf(P, sizeof P, "vec%d(%s, float(%s))", n + 1, xs, layer);
        else snprintf(P, sizeof P, "%s", xs);
    } else if (type == TEXTYPE_CUBE_ARRAY) {
        snprintf(P, sizeof P, "vec4(%s, float(%s))", xs, layer ? layer : "0u");
        extra = dref;
    } else if (type == TEXTYPE_1D) {
        snprintf(P, sizeof P, "vec3(%s, 0.0f, %s)", xs, dref);
    } else if (layer) {
        snprintf(P, sizeof P, "vec%d(%s, float(%s), %s)", n + 2, xs, layer, dref);
    } else {
        snprintf(P, sizeof P, "vec%d(%s, %s)", n + 1, xs, dref);
    }
    char e[2000], ex[300] = "";
    if (extra) snprintf(ex, sizeof ex, ", %s", extra);
    if (lod_kind == 0) snprintf(e, sizeof e, "texture(t%d, %s%s)", slot, P, ex);
    else if (lod_kind == 1) snprintf(e, sizeof e, "textureLod(t%d, %s%s, %s)", slot, P, ex, lod);
    else snprintf(e, sizeof e, "texture(t%d, %s%s, %s)", slot, P, ex, lod);
    if (t->shadow) sprintf(out, "vec4(%s)", e);
    else strcpy(out, e);
}

// TEXS / TLDS in GLSL (same slot allocation order and result layout as the MSL switch in emit_texs)
static bool glsl_texs(Ctx *c, uint64_t w, bool fetch, int *slot_out, char *call, const char *A, const char *A1,
                      const char *Bv, const char *B1) {
    uint32_t index = (uint32_t)bits(w, 36, 13);
    int info = (int)bits(w, 53, 4);
    int slot;
    const char *co[3];
    char fa[64], fa1[64], fb[64], fb1[64];
    sprintf(fa, "as_type<float>(%s)", A); sprintf(fa1, "as_type<float>(%s)", A1);
    sprintf(fb, "as_type<float>(%s)", Bv); sprintf(fb1, "as_type<float>(%s)", B1);
    if (!fetch) {
        switch (info) {
        case 0: slot = tex_slot(c, index, TEXTYPE_1D, false, false); co[0] = fa;
            glsl_sample(c, call, slot, co, NULL, NULL, 0, NULL, NULL); break;
        case 1: slot = tex_slot(c, index, TEXTYPE_2D, false, false); co[0] = fa; co[1] = fb;
            glsl_sample(c, call, slot, co, NULL, NULL, 0, NULL, NULL); break;
        case 2: slot = tex_slot(c, index, TEXTYPE_2D, false, false); co[0] = fa; co[1] = fb;
            glsl_sample(c, call, slot, co, NULL, NULL, 1, "0.0f", NULL); break;
        case 3: slot = tex_slot(c, index, TEXTYPE_2D, false, false); co[0] = fa; co[1] = fa1;
            glsl_sample(c, call, slot, co, NULL, NULL, 1, fb, NULL); break;
        case 4: slot = tex_slot(c, index, TEXTYPE_2D, true, false); co[0] = fa; co[1] = fa1;
            glsl_sample(c, call, slot, co, NULL, fb, 0, NULL, NULL); break;
        case 5: slot = tex_slot(c, index, TEXTYPE_2D, true, false); co[0] = fa; co[1] = fa1;
            glsl_sample(c, call, slot, co, NULL, fb1, 1, fb, NULL); break;
        case 6: slot = tex_slot(c, index, TEXTYPE_2D, true, false); co[0] = fa; co[1] = fa1;
            glsl_sample(c, call, slot, co, NULL, fb, 1, "0.0f", NULL); break;
        case 7: slot = tex_slot(c, index, TEXTYPE_2D_ARRAY, false, true); co[0] = fa1; co[1] = fb;
            glsl_sample(c, call, slot, co, ALAYER(A, slot), NULL, 0, NULL, NULL); break;
        case 8: slot = tex_slot(c, index, TEXTYPE_2D_ARRAY, false, true); co[0] = fa1; co[1] = fb;
            glsl_sample(c, call, slot, co, ALAYER(A, slot), NULL, 1, "0.0f", NULL); break;
        case 9: slot = tex_slot(c, index, TEXTYPE_2D_ARRAY, true, true); co[0] = fa1; co[1] = fb;
            glsl_sample(c, call, slot, co, A, fb1, 1, "0.0f", NULL); break;
        case 10: slot = tex_slot(c, index, TEXTYPE_3D, false, false); co[0] = fa; co[1] = fa1; co[2] = fb;
            glsl_sample(c, call, slot, co, NULL, NULL, 0, NULL, NULL); break;
        case 11: slot = tex_slot(c, index, TEXTYPE_3D, false, false); co[0] = fa; co[1] = fa1; co[2] = fb;
            glsl_sample(c, call, slot, co, NULL, NULL, 1, "0.0f", NULL); break;
        case 12: slot = tex_slot(c, index, TEXTYPE_CUBE, false, false); co[0] = fa; co[1] = fa1; co[2] = fb;
            glsl_sample(c, call, slot, co, NULL, NULL, 0, NULL, NULL); break;
        case 13: slot = tex_slot(c, index, TEXTYPE_CUBE, false, false); co[0] = fa; co[1] = fa1; co[2] = fb;
            glsl_sample(c, call, slot, co, NULL, NULL, 1, fb1, NULL); break;
        default: fail(c, "texs info %d", info); return false;
        }
    } else {
        switch (info) {
        case 0: slot = tex_slot(c, index, TEXTYPE_1D, false, false);
            sprintf(call, "texelFetch(t%d, int(%s), 0)", slot, A); break;
        case 1: slot = tex_slot(c, index, TEXTYPE_1D, false, false);
            sprintf(call, "texelFetch(t%d, int(%s), int(%s))", slot, A, Bv); break;
        case 2: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "texelFetch(t%d, ivec2(%s), 0)", slot, RSC2(c, slot, "uint2(%s, %s)", A, Bv)); break;
        case 4: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "texelFetch(t%d, ivec2(%s), 0)", slot, RSC2(c, slot, "uint2(int2(%s, %s) + int2(int(%s << 28) >> 28, int(%s << 24) >> 28))", A, A1, Bv, Bv)); break;
        case 5: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "texelFetch(t%d, ivec2(%s), int(%s))", slot, RSC2(c, slot, "uint2(%s, %s)", A, A1), Bv); break;
        case 7: slot = tex_slot(c, index, TEXTYPE_3D, false, false);
            sprintf(call, "texelFetch(t%d, ivec3(%s, %s, %s), 0)", slot, A, A1, Bv); break;
        case 8: slot = tex_slot(c, index, TEXTYPE_2D_ARRAY, false, true);
            sprintf(call, "texelFetch(t%d, ivec3(ivec2(%s), int(%s)), 0)", slot, RSC2(c, slot, "uint2(%s, %s)", A1, Bv), A); break;
        case 12: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "texelFetch(t%d, ivec2(%s), int(%s))", slot, RSC2(c, slot, "uint2(int2(%s, %s) + int2(int(%s << 28) >> 28, int(%s << 24) >> 28))", A, A1, B1, B1), Bv); break;
        default: fail(c, "tlds info %d", info); return false;
        }
    }
    *slot_out = slot;
    return true;
}

// TLD4S: gather (one channel of the four texels around a 2D coordinate). Registers as TEXS: x, y -> d0, d0 + 1 and
// z, w -> d1, d1 + 1 (or half pairs with .F16). Coordinates (a, b), or (a, a + 1) when b holds the depth reference
// (.DC) / a register offset (.AOFFI: 6-bit signed x and y, then the reference in b + 1).
static void emit_tld4s(Ctx *c, uint64_t w) {
    int d0 = (int)bits(w, 0, 8), d1 = (int)bits(w, 28, 8), a = (int)bits(w, 8, 8), b = (int)bits(w, 20, 8);
    uint32_t index = (uint32_t)bits(w, 36, 13);
    bool dc = bits(w, 50, 1), aoffi = bits(w, 51, 1), f16 = bits(w, 55, 1);
    int comp = (int)bits(w, 52, 2);
    char ra[16], ra1[16], rb[16], rb1[16];
    const char *A = reg(c, a, ra), *A1 = reg(c, a == RZ ? RZ : a + 1, ra1), *Bv = reg(c, b, rb),
               *B1 = reg(c, b == RZ ? RZ : b + 1, rb1);
    const char *y = dc || aoffi ? A1 : Bv, *off = aoffi ? Bv : NULL, *dref = dc ? (aoffi ? B1 : Bv) : NULL;
    int slot = tex_slot(c, index, TEXTYPE_2D, dc, false);
    char call[1024], o[200] = "";
    if (c->glsl) {
        if (off) snprintf(o, sizeof o, ", ivec2(int(%s << 26) >> 26, int(%s << 18) >> 26)", off, off);
        if (dref) snprintf(call, sizeof call, "textureGather%s(t%d, vec2(as_type<float>(%s), as_type<float>(%s)), as_type<float>(%s)%s)",
                           off ? "Offset" : "", slot, A, y, dref, o);
        else snprintf(call, sizeof call, "textureGather%s(t%d, vec2(as_type<float>(%s), as_type<float>(%s))%s, %d)",
                      off ? "Offset" : "", slot, A, y, o, comp);
    } else {
        if (off) snprintf(o, sizeof o, "int2(int(%s << 26) >> 26, int(%s << 18) >> 26)", off, off);
        else strcpy(o, "int2(0)");
        static const char *const comps[] = {"x", "y", "z", "w"};
        if (dref) snprintf(call, sizeof call, "t%d.gather_compare(s%d, float2(as_type<float>(%s), as_type<float>(%s)), as_type<float>(%s), %s)",
                           slot, slot, A, y, dref, o);
        else snprintf(call, sizeof call, "t%d.gather(s%d, float2(as_type<float>(%s), as_type<float>(%s)), %s, component::%s)",
                      slot, slot, A, y, o, comps[comp]);
    }
    write_tex_result(c, slot, call, 0xF, d0, d1, true, f16);
}

static void emit_texs(Ctx *c, uint64_t w, bool fetch) {
    int d0 = (int)bits(w, 0, 8), d1 = (int)bits(w, 28, 8), a = (int)bits(w, 8, 8), b = (int)bits(w, 20, 8);
    uint32_t index = (uint32_t)bits(w, 36, 13);
    int info = (int)bits(w, 53, 4);
    int msel = (int)bits(w, 50, 3);
    uint32_t mask;
    if (d1 == RZ) {
        static const uint32_t m2[] = {1, 2, 4, 8, 3, 9, 10, 12};
        mask = m2[msel];
    } else {
        static const uint32_t m4[] = {7, 11, 13, 14, 15, 15, 15, 15};
        mask = m4[msel];
    }
    char ra[16], ra1[16], rb[16], rb1[16];
    const char *A = reg(c, a, ra), *A1 = reg(c, a == RZ ? RZ : a + 1, ra1), *Bv = reg(c, b, rb),
               *B1 = reg(c, b == RZ ? RZ : b + 1, rb1);
    char call[1024];
    int slot;
    if (c->glsl) {
        char gcall[4096];
        if (!glsl_texs(c, w, fetch, &slot, gcall, A, A1, Bv, B1)) return;
        write_tex_result(c, slot, gcall, mask, d0, d1, true, !bits(w, 59, 1));
        return;
    }
    if (!fetch) {
        switch (info) {
        case 0: slot = tex_slot(c, index, TEXTYPE_1D, false, false);
            sprintf(call, "t%d.sample(s%d, %s)", slot, slot, F(A)); break;
        case 1: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "t%d.sample(s%d, float2(%s, %s))", slot, slot, F(A), F(Bv)); break;
        case 2: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "t%d.sample(s%d, float2(%s, %s), level(0))", slot, slot, F(A), F(Bv)); break;
        case 3: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "t%d.sample(s%d, float2(%s, %s), level(%s))", slot, slot, F(A), F(A1), F(Bv)); break;
        case 4: slot = tex_slot(c, index, TEXTYPE_2D, true, false);
            sprintf(call, "float4(t%d.sample_compare(s%d, float2(%s, %s), %s))", slot, slot, F(A), F(A1), F(Bv)); break;
        case 5: slot = tex_slot(c, index, TEXTYPE_2D, true, false);
            sprintf(call, "float4(t%d.sample_compare(s%d, float2(%s, %s), %s, level(%s)))", slot, slot, F(A), F(A1), F(B1), F(Bv)); break;
        case 6: slot = tex_slot(c, index, TEXTYPE_2D, true, false);
            sprintf(call, "float4(t%d.sample_compare(s%d, float2(%s, %s), %s, level(0)))", slot, slot, F(A), F(A1), F(Bv)); break;
        case 7: slot = tex_slot(c, index, TEXTYPE_2D_ARRAY, false, true);
            sprintf(call, "t%d.sample(s%d, float2(%s, %s), %s)", slot, slot, F(A1), F(Bv), ALAYER(A, slot)); break;
        case 8: slot = tex_slot(c, index, TEXTYPE_2D_ARRAY, false, true);
            sprintf(call, "t%d.sample(s%d, float2(%s, %s), %s, level(0))", slot, slot, F(A1), F(Bv), ALAYER(A, slot)); break;
        case 9: slot = tex_slot(c, index, TEXTYPE_2D_ARRAY, true, true);
            sprintf(call, "float4(t%d.sample_compare(s%d, float2(%s, %s), %s, %s, level(0)))", slot, slot, F(A1), F(Bv), A, F(B1)); break;
        case 10: slot = tex_slot(c, index, TEXTYPE_3D, false, false);
            sprintf(call, "t%d.sample(s%d, float3(%s, %s, %s))", slot, slot, F(A), F(A1), F(Bv)); break;
        case 11: slot = tex_slot(c, index, TEXTYPE_3D, false, false);
            sprintf(call, "t%d.sample(s%d, float3(%s, %s, %s), level(0))", slot, slot, F(A), F(A1), F(Bv)); break;
        case 12: slot = tex_slot(c, index, TEXTYPE_CUBE, false, false);
            sprintf(call, "t%d.sample(s%d, float3(%s, %s, %s))", slot, slot, F(A), F(A1), F(Bv)); break;
        case 13: slot = tex_slot(c, index, TEXTYPE_CUBE, false, false);
            sprintf(call, "t%d.sample(s%d, float3(%s, %s, %s), level(%s))", slot, slot, F(A), F(A1), F(Bv), F(B1)); break;
        default: fail(c, "texs info %d", info); return;
        }
    } else {
        switch (info) {
        case 0: slot = tex_slot(c, index, TEXTYPE_1D, false, false);
            sprintf(call, "t%d.read(uint(%s))", slot, A); break;
        case 1: slot = tex_slot(c, index, TEXTYPE_1D, false, false);
            sprintf(call, "t%d.read(uint(%s), uint(%s))", slot, A, Bv); break;
        case 2: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "t%d.read(%s)", slot, RSC2(c, slot, "uint2(%s, %s)", A, Bv)); break;
        case 4: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "t%d.read(%s)", slot, RSC2(c, slot, "uint2(int2(%s, %s) + int2(int(%s << 28) >> 28, int(%s << 24) >> 28))", A, A1, Bv, Bv)); break;
        case 5: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "t%d.read(%s, uint(%s))", slot, RSC2(c, slot, "uint2(%s, %s)", A, A1), Bv); break;
        case 7: slot = tex_slot(c, index, TEXTYPE_3D, false, false);
            sprintf(call, "t%d.read(uint3(%s, %s, %s))", slot, A, A1, Bv); break;
        case 8: slot = tex_slot(c, index, TEXTYPE_2D_ARRAY, false, true);
            sprintf(call, "t%d.read(%s, uint(%s))", slot, RSC2(c, slot, "uint2(%s, %s)", A1, Bv), A); break;
        case 12: slot = tex_slot(c, index, TEXTYPE_2D, false, false);
            sprintf(call, "t%d.read(%s, uint(%s))", slot, RSC2(c, slot, "uint2(int2(%s, %s) + int2(int(%s << 28) >> 28, int(%s << 24) >> 28))", A, A1, B1, B1), Bv); break;
        default: fail(c, "tlds info %d", info); return;
        }
    }
    write_tex_result(c, slot, call, mask, d0, d1, true, !bits(w, 59, 1));  // 0xd0/0xd2: .F16 results
}

// TEX (full form): coordinates from consecutive registers at gpr8, extra parameters at gpr20. TEX.B (bindless): the
// texture's handle is the first of them (gpr20), the rest follow it; the handle must come from a constant buffer word.
static void emit_tex(Ctx *c, uint64_t w, bool bindless) {
    int d = (int)bits(w, 0, 8), a = (int)bits(w, 8, 8), b = (int)bits(w, 20, 8);
    uint32_t index = bindless ? 0 : (uint32_t)bits(w, 36, 13);
    int target = (int)bits(w, 29, 2);
    bool array = bits(w, 28, 1), dc = bits(w, 50, 1), aoffi = bindless ? bits(w, 36, 1) : bits(w, 54, 1);
    uint32_t mask = (uint32_t)bits(w, 31, 4);
    int lod_mode = bindless ? (int)bits(w, 37, 3) : (int)bits(w, 55, 3);  // 0 none, 1 lz, 2 lb, 3 ll, 6 lba, 7 lla
    int type = target == 0 ? (array ? TEXTYPE_1D_ARRAY : TEXTYPE_1D)
             : target == 1 ? (array ? TEXTYPE_2D_ARRAY : TEXTYPE_2D)
             : target == 2 ? TEXTYPE_3D
                           : (array ? TEXTYPE_CUBE_ARRAY : TEXTYPE_CUBE);
    int ncoord = target == 0 ? 1 : target == 1 ? 2 : 3;
    int slot;
    if (bindless) {
        uint32_t src = b == RZ ? 0 : c->reg_cbuf[b], dsrc = b == RZ ? 0 : c->reg_cbuf_dyn[b];
        if (src) {
            slot = tex_slot_bindless(c, src, type, dc, array, 1, 0, 0);
        } else if (dsrc && c->glsl) {  // an element of a handle array (the character gallery's per-light shadow maps)
            uint32_t stride = c->reg_dyn_stride[b], off = (dsrc - 1) & 0xFFFF, n = 0;
            while (n < TEXB_ARRAY && off + n * stride + 4 <= 0x10000) n++;
            hix_insert(c, b);
            slot = tex_slot_bindless(c, dsrc, type, dc, array, n, stride, b);
        } else {
            fail(c, "bindless tex: handle r%d not from a cbuf (pc %#x)", b, c->pc);
            return;
        }
        c->reg_used[b] = 1;
        b++;
    } else {
        slot = tex_slot(c, index, type, dc, array);
    }
    if (c->glsl) {  // same register layout as below
        char cs[3][40], lay[96], lodv[48], offv[96], drv[48], gcall[4096];
        const char *co[3], *layp = NULL, *lodp = NULL, *offp = NULL, *drp = NULL;
        int ar2 = a, p2 = b, lk = 0;
        if (array) { sprintf(lay, "min(uint(r%d), uint(tsize%d(0).z) - 1u)", a, slot); c->reg_used[a] = 1; ar2 = a + 1; layp = lay; }
        for (int i = 0; i < ncoord; i++) { sprintf(cs[i], "as_type<float>(r%d)", ar2 + i); c->reg_used[ar2 + i] = 1; co[i] = cs[i]; }
        if (lod_mode == 2 || lod_mode == 3 || lod_mode == 6 || lod_mode == 7) {
            c->reg_used[p2] = 1;
            sprintf(lodv, "as_type<float>(r%d)", p2);
            lodp = lodv;
            lk = lod_mode == 2 || lod_mode == 6 ? 2 : 1;
            p2++;
        } else if (lod_mode == 1) {
            lk = 1;
            lodp = "0.0f";
        }
        if (aoffi) { c->reg_used[p2] = 1; sprintf(offv, "int2(int(r%d << 28) >> 28, int(r%d << 24) >> 28)", p2, p2); offp = offv; p2++; }
        if (dc) { c->reg_used[p2] = 1; sprintf(drv, "as_type<float>(r%d)", p2); drp = drv; p2++; }
        glsl_sample(c, gcall, slot, co, layp, drp, lk, lodp, offp);
        write_tex_result(c, slot, gcall, mask, d, RZ, false, false);
        return;
    }
    char coords[256] = "", layer[64] = "", tmp[64];
    int ar = a;
    // the hardware clamps the array index to the layer count
    if (array) { sprintf(layer, "min(uint(r%d), t%d.get_array_size() - 1u)", a, slot); c->reg_used[a] = 1; ar = a + 1; }
    for (int i = 0; i < ncoord; i++) {
        sprintf(tmp, "%sas_type<float>(r%d)", i ? ", " : "", ar + i);
        c->reg_used[ar + i] = 1;
        strcat(coords, tmp);
    }
    int pr = b;
    char lod[96] = "", dref[64] = "", off[128] = "";
    if (lod_mode == 2 || lod_mode == 3 || lod_mode == 6 || lod_mode == 7) {
        c->reg_used[pr] = 1;
        sprintf(lod, lod_mode == 2 || lod_mode == 6 ? ", bias(as_type<float>(r%d))" : ", level(as_type<float>(r%d))", pr);
        pr++;
    } else if (lod_mode == 1) {
        strcpy(lod, ", level(0)");
    }
    if (aoffi) {
        c->reg_used[pr] = 1;
        sprintf(off, ", int2(int(r%d << 28) >> 28, int(r%d << 24) >> 28)", pr, pr);
        pr++;
    }
    if (dc) { c->reg_used[pr] = 1; sprintf(dref, "as_type<float>(r%d)", pr); pr++; }
    const char *vec = ncoord == 1 ? "" : ncoord == 2 ? "float2" : "float3";
    char call[1024];
    if (dc)
        sprintf(call, "float4(t%d.sample_compare(s%d, %s(%s)%s%s, %s%s%s))", slot, slot, vec, coords, array ? ", " : "",
                layer, dref, lod, off);
    else
        sprintf(call, "t%d.sample(s%d, %s(%s)%s%s%s%s)", slot, slot, vec, coords, array ? ", " : "", layer, lod, off);
    write_tex_result(c, slot, call, mask, d, RZ, false, false);
}

// TLD4 (full form): gather one channel of the four texels around the coordinate. Registers as TEX: coordinates at
// gpr8 (the layer first for arrays), at gpr20 the offset (.AOFFI: 6-bit signed x, y) then the depth reference (.DC);
// the results in mask order from d. Component in bits 56-57; per-texel offsets (.PTP) are not supported.
static void emit_tld4(Ctx *c, uint64_t w) {
    int d = (int)bits(w, 0, 8), a = (int)bits(w, 8, 8), b = (int)bits(w, 20, 8);
    uint32_t index = (uint32_t)bits(w, 36, 13);
    int target = (int)bits(w, 29, 2), offmode = (int)bits(w, 54, 2), comp = (int)bits(w, 56, 2);
    bool array = bits(w, 28, 1), dc = bits(w, 50, 1);
    uint32_t mask = (uint32_t)bits(w, 31, 4);
    if (target != 1) { fail(c, "tld4 target %d", target); return; }
    if (offmode == 2) { fail(c, "tld4 ptp"); return; }
    int slot = tex_slot(c, index, array ? TEXTYPE_2D_ARRAY : TEXTYPE_2D, dc, array);
    int ar = a, p = b;
    char lay[96] = "", off[160] = "", dref[48] = "", x[48], y[48], call[1024];
    if (array) {
        c->reg_used[a] = 1;
        snprintf(lay, sizeof lay, c->glsl ? "min(uint(r%d), uint(tsize%d(0).z) - 1u)" : "min(uint(r%d), t%d.get_array_size() - 1u)",
                 a, slot);
        ar = a + 1;
    }
    c->reg_used[ar] = c->reg_used[ar + 1] = 1;
    snprintf(x, sizeof x, "as_type<float>(r%d)", ar);
    snprintf(y, sizeof y, "as_type<float>(r%d)", ar + 1);
    if (offmode == 1) {
        c->reg_used[p] = 1;
        snprintf(off, sizeof off, c->glsl ? "ivec2(int(r%d << 26) >> 26, int(r%d << 18) >> 26)" : "int2(int(r%d << 26) >> 26, int(r%d << 18) >> 26)", p, p);
        p++;
    }
    if (dc) { c->reg_used[p] = 1; snprintf(dref, sizeof dref, "as_type<float>(r%d)", p); }
    if (c->glsl) {
        char P[300];
        if (array) snprintf(P, sizeof P, "vec3(%s, %s, float(%s))", x, y, lay);
        else snprintf(P, sizeof P, "vec2(%s, %s)", x, y);
        char tail[64];
        if (dc) snprintf(tail, sizeof tail, ", %s", dref);
        else snprintf(tail, sizeof tail, ", %d", comp);
        if (offmode == 1) {
            if (dc) snprintf(call, sizeof call, "textureGatherOffset(t%d, %s, %s, %s)", slot, P, dref, off);
            else snprintf(call, sizeof call, "textureGatherOffset(t%d, %s, %s, %d)", slot, P, off, comp);
        } else {
            snprintf(call, sizeof call, "textureGather(t%d, %s%s)", slot, P, tail);
        }
    } else {
        static const char *const comps[] = {"x", "y", "z", "w"};
        char lp[110] = "";
        if (array) snprintf(lp, sizeof lp, ", %s", lay);
        const char *o = offmode == 1 ? off : "int2(0)";
        if (dc) snprintf(call, sizeof call, "t%d.gather_compare(s%d, float2(%s, %s)%s, %s, %s)", slot, slot, x, y, lp, dref, o);
        else snprintf(call, sizeof call, "t%d.gather(s%d, float2(%s, %s)%s, %s, component::%s)", slot, slot, x, y, lp, o, comps[comp]);
    }
    write_tex_result(c, slot, call, mask, d, RZ, false, false);
}

// SUST: typed store to an image (GLSL imageStore). Data in the masked components from gpr0, coordinates from gpr8
// (x[, y][, z or layer]). Bound images take their handle from the image bindings, bindless ones from a register that
// was loaded from a constant buffer (the runtime reads that word at draw time). Raw (.BA) stores are not supported.
static void emit_sust(Ctx *c, uint64_t w) {
    int data = (int)bits(w, 0, 8), coord = (int)bits(w, 8, 8), type = (int)bits(w, 33, 3);
    bool bound = bits(w, 51, 1), ba = bits(w, 52, 1);
    uint32_t mask = (uint32_t)bits(w, 20, 4);
    if (!c->glsl) { fail(c, "sust (msl)"); return; }
    if (ba) { fail(c, "sust.ba"); return; }
    static const uint8_t types[6] = {TEXTYPE_1D, TEXTYPE_1D, TEXTYPE_1D_ARRAY, TEXTYPE_2D, TEXTYPE_2D_ARRAY, TEXTYPE_3D};
    if (type > 5 || type == 1) { fail(c, "sust type %d", type); return; }
    ShaderTexture im = {.type = types[type], .is_image = true};
    if (bound) {
        im.handle_offset = (uint32_t)bits(w, 36, 13) * 4;
    } else {
        int hr = (int)bits(w, 39, 8);
        uint32_t src = hr == RZ ? 0 : c->reg_cbuf[hr];
        if (!src) { fail(c, "sust: bindless handle not from a cbuf"); return; }
        im.bindless = true;
        im.bindless_cbuf = (src - 1) >> 16;
        im.bindless_offset = (src - 1) & 0xFFFF;
        c->info->cbuf_mask |= 1u << im.bindless_cbuf;  // (the runtime reads the handle from it)
    }
    int slot = -1;
    for (int i = 0; i < c->info->nimg; i++) {
        ShaderTexture *o = &c->info->img[i];
        if (o->type == im.type && o->bindless == im.bindless && o->handle_offset == im.handle_offset &&
            o->bindless_cbuf == im.bindless_cbuf && o->bindless_offset == im.bindless_offset) slot = i;
    }
    if (slot < 0) {
        if (c->info->nimg == 8) { fail(c, "too many images"); return; }
        slot = c->info->nimg++;
        c->info->img[slot] = im;
    }
    int ncoord = im.type == TEXTYPE_1D ? 1 : im.type == TEXTYPE_1D_ARRAY || im.type == TEXTYPE_2D ? 2 : 3;
    char co[160], v[4][48];
    if (ncoord == 1) snprintf(co, sizeof co, "int(r%d)", coord);
    else if (ncoord == 2) snprintf(co, sizeof co, "ivec2(int(r%d), int(r%d))", coord, coord + 1);
    else snprintf(co, sizeof co, "ivec3(int(r%d), int(r%d), int(r%d))", coord, coord + 1, coord + 2);
    for (int i = 0; i < ncoord; i++) c->reg_used[coord + i] = 1;
    int k = 0;
    for (int i = 0; i < 4; i++) {
        if (mask & (1u << i)) { snprintf(v[i], sizeof v[i], "uintBitsToFloat(r%d)", data + k); c->reg_used[data + k] = 1; k++; }
        else strcpy(v[i], i == 3 ? "1.0f" : "0.0f");
    }
    sp(&c->body, "    imageStore(img%d, %s, vec4(%s, %s, %s, %s));\n", slot, co, v[0], v[1], v[2], v[3]);
}

// ------------------------------------------------------------------ instruction translation
// A video instruction's operand (VMAD / VSETP): width 0 and 1 a byte, 2 a halfword (at selector * width), 3 the word;
// zero- or sign-extended.
static void video_operand(char *out, const char *v, int sel, int width, bool sign) {
    int bits_ = width <= 1 ? 8 : width == 2 ? 16 : 32;
    if (bits_ == 32) { sprintf(out, "%s", v); return; }
    int at = sel * bits_;
    if (sign) sprintf(out, "uint(int(%s << %du) >> %d)", v, 32 - bits_ - at, 32 - bits_);
    else sprintf(out, "((%s >> %du) & 0x%xu)", v, at, (1u << bits_) - 1);
}

static void emit_insn(Ctx *c, uint64_t w, uint32_t pc) {
    c->pc = pc;
    char t[2048], u[2048];
    int d = (int)bits(w, 0, 8), a = (int)bits(w, 8, 8);
    int pr = (int)bits(w, 16, 3);
    bool prn = bits(w, 19, 1);
    uint16_t op13 = (uint16_t)(w >> 51);  // top 13 bits
    // predicate guard. SSY/PBK/PCNT/PRET take no predicate: those bits are zero in the encoding,
    // which would otherwise read as @P0.
    uint64_t top12 = w & 0xfff0000000000000ull;
    if (top12 == 0xe290000000000000ull || top12 == 0xe2a0000000000000ull || top12 == 0xe2b0000000000000ull ||
        top12 == 0xe270000000000000ull) {
        pr = PT;
        prn = false;
    }
    bool guarded = !(pr == PT && !prn);
    if (pr == PT && prn) return;  // @!pt: never executes
    if (guarded) sp(&c->body, "  if (%s) {\n", P(pr, prn));

#define OPM(val, mask) ((w & (uint64_t)(mask)) == (uint64_t)(val))
    // .CC (bit 47) on ALU ops without flag code of their own: set_reg derives the zero / sign flags from the result
    c->cc_write = 0;
    if (bits(w, 47, 1)) {
        static const struct { uint64_t val, mask; int kind; } ccops[] = {
            {0x5c40000000000000ull, 0xfff8000000000000ull, 1}, {0x4c40000000000000ull, 0xfff8000000000000ull, 1},  // LOP
            {0x3840000000000000ull, 0xfef8000000000000ull, 1},
            {0x5be0000000000000ull, 0xfff8000000000000ull, 1}, {0x3c00000000000000ull, 0xfc00000000000000ull, 1},  // LOP3
            {0x5c48000000000000ull, 0xfff8000000000000ull, 1}, {0x4c48000000000000ull, 0xfff8000000000000ull, 1},  // SHL
            {0x3848000000000000ull, 0xfef8000000000000ull, 1},
            {0x5c28000000000000ull, 0xfff8000000000000ull, 1}, {0x4c28000000000000ull, 0xfff8000000000000ull, 1},  // SHR
            {0x3828000000000000ull, 0xfef8000000000000ull, 1},
            {0x5c20000000000000ull, 0xfff8000000000000ull, 1}, {0x4c20000000000000ull, 0xfff8000000000000ull, 1},  // IMNMX
            {0x3820000000000000ull, 0xfef8000000000000ull, 1},
            {0x5c00000000000000ull, 0xfff8000000000000ull, 1}, {0x4c00000000000000ull, 0xfff8000000000000ull, 1},  // BFE
            {0x3800000000000000ull, 0xfef8000000000000ull, 1},
            {0x5cb0000000000000ull, 0xfff8000000000000ull, 1}, {0x4cb0000000000000ull, 0xfff8000000000000ull, 1},  // F2I
            {0x38b0000000000000ull, 0xfef8000000000000ull, 1},
            {0x5980000000000000ull, 0xff80000000000000ull, 2}, {0x4980000000000000ull, 0xff80000000000000ull, 2},  // FFMA (before FSET: 0x49)
            {0x5180000000000000ull, 0xff80000000000000ull, 2}, {0x3280000000000000ull, 0xfe80000000000000ull, 2},
            {0x5800000000000000ull, 0xff00000000000000ull, 1}, {0x4800000000000000ull, 0xfe00000000000000ull, 1},  // FSET
            {0x3000000000000000ull, 0xfe00000000000000ull, 1},
            {0x5cb8000000000000ull, 0xfff8000000000000ull, 2}, {0x4cb8000000000000ull, 0xfff8000000000000ull, 2},  // I2F
            {0x38b8000000000000ull, 0xfef8000000000000ull, 2},
            {0x5c58000000000000ull, 0xfff8000000000000ull, 2}, {0x4c58000000000000ull, 0xfff8000000000000ull, 2},  // FADD
            {0x3858000000000000ull, 0xfef8000000000000ull, 2},
            {0x5c68000000000000ull, 0xfff8000000000000ull, 2}, {0x4c68000000000000ull, 0xfff8000000000000ull, 2},  // FMUL
            {0x3868000000000000ull, 0xfef8000000000000ull, 2},
        };
        for (size_t i = 0; i < sizeof ccops / sizeof ccops[0]; i++)
            if (OPM(ccops[i].val, ccops[i].mask)) { c->cc_write = ccops[i].kind; break; }
    }
    if (OPM(0xe300000000000000ull, 0xfff0000000000000ull)) {  // EXIT
        int test = (int)bits(w, 0, 5);  // CC test: T (15) unless it follows a .CC write
        if (test != 15) { c->uses_cc = true; sp(&c->body, "    if (%s) {\n", cc_cond(c, test)); }
        sp(&c->body, c->branchy ? "    exit_now = true; break;\n" : "    break;\n");
        if (test != 15) sp(&c->body, "    }\n");
    } else if (OPM(0xe330000000000000ull, 0xfff0000000000000ull)) {  // KIL
        c->info->uses_discard = true;
        if (getenv("LARECOMP_NO_DISCARD")) {
        } else if (!c->glsl) sp(&c->body, "    discard_fragment();\n");
        else if (c->stage == STAGE_FRAGMENT) sp(&c->body, "    discard;\n");
        else sp(&c->body, "    /* kil */\n");  // GLSL has discard in fragment shaders only
    } else if (OPM(0xe240000000000000ull, 0xfff0000000000020ull)) {  // BRA
        uint32_t target = norm_target((int64_t)pc + 8 + sbits(w, 20, 24));
        int test = (int)bits(w, 0, 5);
        c->uses_branches = true;
        if (test != 15) {
            c->uses_cc = true;
            sp(&c->body, "    if (%s) { pc = %uu; continue; }\n", cc_cond(c, test), target);
        } else {
            sp(&c->body, "    pc = %uu; continue;\n", target);
        }
    // The GPU keeps SSY, PBK and PCNT entries on one stack, and BRK / CONT / SYNC go back to their own kind's entry,
    // dropping what was pushed after it: a loop's break from inside an SSY region leaves that region's join behind.
    // Kept as three stacks here, each entry also holds the other two stacks' depths when it was pushed (target: bits
    // 0-19, depths: 20-24 and 25-29), and popping it restores them. (Without that, a water shader - a ray march whose loop
    // breaks inside an SSY region - jumped back into the loop at its next SYNC, again and again until the 100000-step
    // guard: black water at 5-20 FPS, in another NVN game.)
    } else if (OPM(0xe290000000000000ull, 0xfff0000000000020ull)) {  // SSY
        c->uses_branches = true;
        sp(&c->body, c->flat_stacks ? "    stk_set(ssy_a, ssy_b, ssy_n++, %uu | (pbk_n << 20u) | (pcnt_n << 25u));\n"
                                    : "    ssy[ssy_n++] = %uu | (pbk_n << 20u) | (pcnt_n << 25u);\n",
           flow_target((int64_t)pc + 8 + sbits(w, 20, 24)));
    } else if (OPM(0xe2a0000000000000ull, 0xfff0000000000020ull)) {  // PBK
        c->uses_branches = true;
        sp(&c->body, c->flat_stacks ? "    stk_set(pbk_a, pbk_b, pbk_n++, %uu | (ssy_n << 20u) | (pcnt_n << 25u));\n"
                                    : "    pbk[pbk_n++] = %uu | (ssy_n << 20u) | (pcnt_n << 25u);\n",
           flow_target((int64_t)pc + 8 + sbits(w, 20, 24)));
    } else if (OPM(0xe2b0000000000000ull, 0xfff0000000000020ull)) {  // PCNT
        c->uses_branches = true;
        sp(&c->body, c->flat_stacks ? "    stk_set(pcnt_a, pcnt_b, pcnt_n++, %uu | (ssy_n << 20u) | (pbk_n << 25u));\n"
                                    : "    pcnt[pcnt_n++] = %uu | (ssy_n << 20u) | (pbk_n << 25u);\n",
           flow_target((int64_t)pc + 8 + sbits(w, 20, 24)));
    } else if (OPM(0xf0f8000000000000ull, 0xfff8000000000000ull)) {  // SYNC
        sp(&c->body, "    { uint e_ = %s; pbk_n = (e_ >> 20u) & 31u; pcnt_n = e_ >> 25u; pc = e_ & 0xfffffu; }"
                     " continue;\n", c->flat_stacks ? "stk_get(ssy_a, ssy_b, --ssy_n)" : "ssy[--ssy_n]");
    } else if (OPM(0xe340000000000000ull, 0xfff0000000000000ull)) {  // BRK
        sp(&c->body, "    { uint e_ = %s; ssy_n = (e_ >> 20u) & 31u; pcnt_n = e_ >> 25u; pc = e_ & 0xfffffu; }"
                     " continue;\n", c->flat_stacks ? "stk_get(pbk_a, pbk_b, --pbk_n)" : "pbk[--pbk_n]");
    } else if (OPM(0xe350000000000000ull, 0xfff0000000000000ull)) {  // CONT (the loop's entry stays)
        sp(&c->body, "    { uint e_ = %s; ssy_n = (e_ >> 20u) & 31u; pbk_n = e_ >> 25u; pc = e_ & 0xfffffu; }"
                     " continue;\n", c->flat_stacks ? "stk_get(pcnt_a, pcnt_b, pcnt_n - 1u)" : "pcnt[pcnt_n - 1u]");
    } else if (OPM(0xf0f0000000000000ull, 0xfff8000000000000ull) || OPM(0x50b0000000000000ull, 0xfff8000000000000ull) ||
               OPM(0xef98000000000000ull, 0xfff8000000000000ull)) {
        // DEPBAR / NOP / MEMBAR
    } else if (OPM(0xe00000000000ff00ull, 0xff0000400000ff00ull) || OPM(0xe000004000000000ull, 0xff00004000000000ull)) {
        // IPA: interpolate fragment input
        bool idx = bits(w, 38, 1);
        uint32_t addr = (uint32_t)bits(w, 28, 10);
        int mode = (int)bits(w, 54, 2);  // 0 pass, 1 multiply, 2 constant, 3 sc
        char ib[16];
        const char *iv = idx ? reg(c, (int)bits(w, 8, 8), ib) : NULL;  // IPA.IDX: the address + an index register
        for (uint32_t aa = idx ? 0x80 : addr; aa < (idx ? 0x280u : addr + 1); aa += 4)
            if (aa >= 0x80 && aa < 0x280 && mode == 2 && (!idx || attr_candidate(c, aa)))
                c->flat_mask |= 1u << ((aa - 0x80) >> 4);
        c->ipa_mode = mode;
        c->ipa_mul = (int)bits(w, 20, 8);
        // IPA.IDX: the register holds the whole address (AL2P's result, already base + index); the immediate repeats
        // the base. Adding it read past every varying (zero): the gunship's hull sampled its atlas at UV (0, 0) -
        // one flat orange-brown.
        attr_load(c, d, idx ? 0 : addr, iv);
        c->ipa_mode = -1;
        if (bits(w, 51, 1) && d != RZ) sp(&c->body, "    r%d = as_type<uint>(saturate(as_type<float>(r%d)));\n", d, d);
    } else if (OPM(0xefd8000000000000ull, 0xfff8000000000000ull)) {  // LD attribute
        int n = 1 + (int)bits(w, 47, 2);
        uint32_t addr = (uint32_t)bits(w, 20, 10);
        int ia = (int)bits(w, 8, 8);
        int vr = (int)bits(w, 39, 8);  // geometry: the input vertex's handle (read once, as the index below)
        bool gs_vtx = c->stage == STAGE_GEOMETRY && vr != RZ;
        if (gs_vtx) {
            char vb[16];
            sp(&c->body, "    { uint ald_vtx_ = %s;\n", reg(c, vr, vb));
            c->gs_vtx = "ald_vtx_";
        }
        if (ia != RZ) {  // a[reg + imm]: the index read once (a destination may be the index register)
            char ib[16];
            sp(&c->body, "    { uint ald_idx_ = %s;\n", reg(c, ia, ib));
            for (int i = 0; i < n; i++) attr_load(c, d + i, addr + 4 * i, "ald_idx_");
            sp(&c->body, "    }\n");
        } else {
            for (int i = 0; i < n; i++) attr_load(c, d + i, addr + 4 * i, NULL);
        }
        if (gs_vtx) {
            sp(&c->body, "    }\n");
            c->gs_vtx = NULL;
        }
    } else if (OPM(0xeff0000000000000ull, 0xfff8000000000000ull)) {  // ST attribute
        int n = 1 + (int)bits(w, 47, 2);
        uint32_t addr = (uint32_t)bits(w, 20, 10);
        for (int i = 0; i < n; i++) attr_store(c, d + i, addr + 4 * i);
    } else if (OPM(0xef90000000000000ull, 0xfff8000000000000ull)) {  // LD c[idx][reg + imm]
        int idx = (int)bits(w, 36, 5);
        // The offset is signed with a register base (c[3][R1-0x10]): MPR's skinning reads a bone matrix's rows
        // relative to the next one, and the unsigned reading (+0xfff0) clamped to the buffer's end - Samus a burst
        // of spikes in the landing cutscene. Without a register (RZ) it is an absolute offset into up to 64 KB.
        int64_t off = (int64_t)bits(w, 20, 16);
        int sz = (int)bits(w, 48, 3);
        int n = sz == 5 ? 2 : 1;
        char rb[16];
        const char *dyn = a == RZ ? NULL : reg(c, a, rb);
        if (dyn && off >= 0x8000) off -= 0x10000;
        // LDC.64 R24, c[4][R24-0x18]: the first register written is the address. Read it once, before - the second
        // half read through the loaded value (the pause screen's Samus: bones 3-4 of a vertex off, spikes from her hand).
        bool hold = dyn && n > 1 && a >= d && a < d + n;
        size_t pos = c->body.len;  // (before the load: where a TEX.B handle's element index is taken from Ri)
        uint32_t scale = dyn ? c->reg_scale[a] : 0;
        if (hold) sp(&c->body, "    { uint ldc_addr_ = %s;\n", dyn), dyn = "ldc_addr_";
        for (int i = 0; i < n; i++) {
            char cb[256];
            cbuf_ref(c, idx, off + 4 * i, dyn, cb);
            if (!dyn && (off + 4 * i) & 0) {}
            if (dyn) c->info->cbuf_size[idx] = 0x10000;
            set_reg(c, d + i, cb);
            if (!dyn && d + i != RZ) c->reg_cbuf[d + i] = 1 + ((uint32_t)idx << 16 | (uint32_t)(off + 4 * i));
            if (dyn && !hold && scale && d + i != RZ && off + 4 * i >= 0 && off + 4 * i < 0x10000) {
                c->reg_cbuf_dyn[d + i] = 1 + ((uint32_t)idx << 16 | (uint32_t)(off + 4 * i));
                c->reg_dyn_stride[d + i] = scale;
                c->reg_dyn_src[d + i] = (uint8_t)a;
                c->reg_dyn_pos[d + i] = pos;
            }
        }
        if (hold) sp(&c->body, "    }\n");
    } else if (OPM(0xdf00000000000000ull, 0xff40000000000000ull)) {  // TLD4S
        emit_tld4s(c, w);
    } else if (OPM(0xd000000000000000ull, 0xf600000000000000ull)) {  // TEXS
        emit_texs(c, w, false);
    } else if (OPM(0xd200000000000000ull, 0xf600000000000000ull)) {  // TLDS
        emit_texs(c, w, true);
    } else if (OPM(0xeb20000000000000ull, 0xffe0000000000000ull)) {  // SUST
        emit_sust(c, w);
    } else if (OPM(0xc838000000000000ull, 0xfc38000000000000ull)) {  // TLD4
        emit_tld4(c, w);
    } else if (OPM(0xc038000000000000ull, 0xfc38000000000000ull)) {  // TEX
        emit_tex(c, w, false);
    } else if (OPM(0xdeb8000000000000ull, 0xfff8000000000000ull)) {  // TEX.B (bindless)
        emit_tex(c, w, true);
    } else if (OPM(0xdf48000000000000ull, 0xfff8000000000000ull)) {  // TXQ
        uint32_t index = (uint32_t)bits(w, 36, 13);
        int qt = (int)bits(w, 22, 6);
        uint32_t mask = (uint32_t)bits(w, 31, 4);
        int slot = tex_slot(c, index, -1, false, false);  // the type comes from a sample, if any
        if (qt == 1 && c->glsl) {  // tsize<slot>() is emitted with the slot's final type
            // the guest size of scaled allocations (every stage: texel fetches use guest coordinates, RSC2)
            c->uses_rscale = true;
            sp(&c->body, "    { uint lv = %s; uvec4 q = uvec4(uint(floor(float(tsize%d(int(lv)).x) / rscale[%d].x + 0.5f)), "
               "uint(floor(float(tsize%d(int(lv)).y) / rscale[%d].y + 0.5f)), 1u, uint(textureQueryLevels(t%d)));\n",
               R(a), slot, slot + 1, slot, slot + 1, slot);
            int n = 0;
            for (int i = 0; i < 4; i++)
                if (mask & (1u << i)) { c->reg_used[d + n] = 1; sp(&c->body, "      r%d = q[%d];\n", d + n, i); n++; }
            sp(&c->body, "    }\n");
        } else if (qt == 1) {  // dimension
            if (c->stage != STAGE_VERTEX) {  // report the guest size of scaled allocations
                c->uses_rscale = true;
                sp(&c->body, "    { uint lv = %s; uint4 q = uint4(uint(round(float(t%d.get_width(lv)) / rscale[%d].x)), "
                   "uint(round(float(t%d.get_height(lv)) / rscale[%d].y)), 1, t%d.get_num_mip_levels());\n",
                   R(a), slot, slot + 1, slot, slot + 1, slot);
            } else {
                sp(&c->body, "    { uint lv = %s; uint4 q = uint4(t%d.get_width(lv), t%d.get_height(lv), 1, t%d.get_num_mip_levels());\n",
                   R(a), slot, slot, slot);
            }
            int n = 0;
            for (int i = 0; i < 4; i++)
                if (mask & (1u << i)) { c->reg_used[d + n] = 1; sp(&c->body, "      r%d = q[%d];\n", d + n, i); n++; }
            sp(&c->body, "    }\n");
        } else {
            fail(c, "txq type %d", qt);
        }
    } else if (OPM(0x5080000000000000ull, 0xfff8000000000000ull)) {  // MUFU
        int fn = (int)bits(w, 20, 4);
        const char *x = NA(F(R(a)), bits(w, 48, 1), bits(w, 46, 1));
        switch (fn) {
        case 0: sprintf(t, "cos(%s)", x); break;
        case 1: sprintf(t, "sin(%s)", x); break;
        case 2: sprintf(t, "exp2(%s)", x); break;
        case 3: sprintf(t, "log2(%s)", x); break;
        case 4: sprintf(t, "(1.0f / %s)", x); break;
        case 5: sprintf(t, "rsqrt(%s)", x); break;
        case 8: sprintf(t, "sqrt(%s)", x); break;
        default: fail(c, "mufu %d", fn); return;
        }
        set_reg(c, d, FRES(t, bits(w, 50, 1)));
    } else if (OPM(0x5c90000000000000ull, 0xfff8000000000000ull) || OPM(0x4c90000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3890000000000000ull, 0xfef8000000000000ull)) {  // RRO: range reduction (no-op for us)
        const char *x = NA(F(B(true)), bits(w, 45, 1), bits(w, 49, 1));
        set_reg(c, d, FRES(x, false));
    } else if (OPM(0x5c58000000000000ull, 0xfff8000000000000ull) || OPM(0x4c58000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3858000000000000ull, 0xfef8000000000000ull)) {  // FADD
        sprintf(t, "(%s + %s)", NA(F(R(a)), bits(w, 48, 1), bits(w, 46, 1)), NA(F(B(true)), bits(w, 45, 1), bits(w, 49, 1)));
        set_reg(c, d, FRES(t, bits(w, 50, 1)));
    } else if (OPM(0x0800000000000000ull, 0xfc00000000000000ull)) {  // FADD32I
        sprintf(u, "as_type<float>(0x%08xu)", (uint32_t)bits(w, 20, 32));
        sprintf(t, "(%s + %s)", NA(F(R(a)), bits(w, 56, 1), bits(w, 54, 1)), NA(u, bits(w, 53, 1), bits(w, 57, 1)));
        set_reg(c, d, FRES(t, false));
    } else if (OPM(0x5c68000000000000ull, 0xfff8000000000000ull) || OPM(0x4c68000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3868000000000000ull, 0xfef8000000000000ull)) {  // FMUL
        static const char *const scale[] = {"", " * 0.5f", " * 0.25f", " * 0.125f", " * 8.0f", " * 4.0f", " * 2.0f", ""};
        // .FMZ (bits 44-45 = 2): 0 * inf = 0. Without it the game's additive sky / glow draws wrote NaN into the
        // scene, and the bloom spread it over the whole frame (black space, no stars, no Tallon IV)
        sprintf(t, bits(w, 44, 2) == 2 ? "(fmz_mul(%s, %s)%s)" : "(%s * %s%s)", F(R(a)),
                NA(F(B(true)), bits(w, 48, 1), false), scale[bits(w, 41, 3)]);
        set_reg(c, d, FRES(t, bits(w, 50, 1)));
    } else if (OPM(0x1e00000000000000ull, 0xff00000000000000ull)) {  // FMUL32I
        sprintf(t, bits(w, 53, 2) == 2 ? "fmz_mul(%s, as_type<float>(0x%08xu))" : "(%s * as_type<float>(0x%08xu))", F(R(a)),
                (uint32_t)bits(w, 20, 32));
        set_reg(c, d, FRES(t, bits(w, 55, 1)));
    } else if (OPM(0x5980000000000000ull, 0xff80000000000000ull) || OPM(0x4980000000000000ull, 0xff80000000000000ull) ||
               OPM(0x5180000000000000ull, 0xff80000000000000ull) || OPM(0x3280000000000000ull, 0xfe80000000000000ull)) {  // FFMA
        const char *bv;
        char cbuf_c[256], bbuf[256];
        const char *cv = operand_c_for_ffma(c, w, cbuf_c, &bv, bbuf);
        sprintf(t, bits(w, 53, 2) == 2 ? "fmz_fma(%s, %s, %s)" : "fma(%s, %s, %s)", F(R(a)), NA(F(bv), bits(w, 48, 1), false),
                NA(F(cv), bits(w, 49, 1), false));
        set_reg(c, d, FRES(t, bits(w, 50, 1)));
    } else if (OPM(0x0c00000000000000ull, 0xfc00000000000000ull)) {  // FFMA32I
        sprintf(u, "as_type<float>(0x%08xu)", (uint32_t)bits(w, 20, 32));
        sprintf(t, bits(w, 53, 2) == 2 ? "fmz_fma(%s, %s, %s)" : "fma(%s, %s, %s)", NA(F(R(a)), bits(w, 56, 1), false), u,
                NA(F(R(d)), bits(w, 57, 1), false));
        set_reg(c, d, FRES(t, bits(w, 55, 1)));
    } else if (OPM(0x5c60000000000000ull, 0xfff8000000000000ull) || OPM(0x4c60000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3860000000000000ull, 0xfef8000000000000ull)) {  // FMNMX
        const char *x = NA(F(R(a)), bits(w, 48, 1), bits(w, 46, 1)), *y = NA(F(B(true)), bits(w, 45, 1), bits(w, 49, 1));
        sprintf(t, "(%s ? fmin(%s, %s) : fmax(%s, %s))", P((int)bits(w, 39, 3), bits(w, 42, 1)), x, y, x, y);
        set_reg(c, d, FRES(t, false));
    } else if (OPM(0x5bb0000000000000ull, 0xfff0000000000000ull) || OPM(0x4bb0000000000000ull, 0xfff0000000000000ull) ||
               OPM(0x36b0000000000000ull, 0xfef0000000000000ull)) {  // FSETP
        const char *x = NA(F(R(a)), bits(w, 43, 1), bits(w, 7, 1)), *y = NA(F(B(true)), bits(w, 6, 1), bits(w, 44, 1));
        char cmp[512];
        fcmp_expr(cmp, (int)bits(w, 48, 4), x, y);
        int p = (int)bits(w, 3, 3), q = (int)bits(w, 0, 3), bo = (int)bits(w, 45, 2);
        const char *pc_ = P((int)bits(w, 39, 3), bits(w, 42, 1));
        if (p != PT) { c->pred_used[p] = 1; sp(&c->body, "    { bool cmp = %s; bool pp = %s;\n      p%d = cmp %s pp;\n", cmp, pc_, p, bool_op(bo)); }
        else sp(&c->body, "    { bool cmp = %s; bool pp = %s;\n", cmp, pc_);
        if (q != PT) { c->pred_used[q] = 1; sp(&c->body, "      p%d = !cmp %s pp;\n", q, bool_op(bo)); }
        sp(&c->body, "    }\n");
    } else if (OPM(0x5800000000000000ull, 0xff00000000000000ull) || OPM(0x4800000000000000ull, 0xfe00000000000000ull) ||
               OPM(0x3000000000000000ull, 0xfe00000000000000ull)) {  // FSET
        const char *x = NA(F(R(a)), bits(w, 43, 1), bits(w, 54, 1)), *y = NA(F(B(true)), bits(w, 53, 1), bits(w, 44, 1));
        char cmp[512];
        fcmp_expr(cmp, (int)bits(w, 48, 4), x, y);
        sprintf(t, "((%s) %s %s)", cmp, bool_op((int)bits(w, 45, 2)), P((int)bits(w, 39, 3), bits(w, 42, 1)));
        sprintf(u, bits(w, 52, 1) ? "(%s ? 0x3f800000u : 0u)" : "(%s ? 0xFFFFFFFFu : 0u)", t);
        set_reg(c, d, u);
    } else if (OPM(0x5ba0000000000000ull, 0xfff0000000000000ull) || OPM(0x4ba0000000000000ull, 0xfff0000000000000ull) ||
               OPM(0x36a0000000000000ull, 0xfef0000000000000ull) || OPM(0x53a0000000000000ull, 0xfff0000000000000ull)) {  // FCMP
        char cmp[512], cb[256], bb[256];
        const char *bv, *cv;
        if (OPM(0x53a0000000000000ull, 0xfff0000000000000ull)) {
            bv = R((int)bits(w, 39, 8));
            cv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, cb);
        } else {
            bv = operand_b(c, w, true, bb);
            cv = R((int)bits(w, 39, 8));
        }
        fcmp_expr(cmp, (int)bits(w, 48, 4), F(cv), "0.0f");
        sprintf(t, "(%s ? %s : %s)", cmp, R(a), bv);
        set_reg(c, d, t);
    } else if (OPM(0x5c98000000000000ull, 0xfff8000000000000ull) || OPM(0x4c98000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3898000000000000ull, 0xfef8000000000000ull)) {  // MOV
        set_reg(c, d, B(false));
        if (OPM(0x4c98000000000000ull, 0xfff8000000000000ull) && d != RZ)  // (from a cbuf word: a handle, maybe)
            c->reg_cbuf[d] = 1 + ((uint32_t)bits(w, 34, 5) << 16 | (uint32_t)bits(w, 20, 14) * 4);
    } else if (OPM(0x0100000000000000ull, 0xfff0000000000000ull)) {  // MOV32I
        sprintf(t, "0x%08xu", (uint32_t)bits(w, 20, 32));
        set_reg(c, d, t);
    } else if (OPM(0x5ca0000000000000ull, 0xfff8000000000000ull) || OPM(0x4ca0000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x38a0000000000000ull, 0xfef8000000000000ull)) {  // SEL
        sprintf(t, "(%s ? %s : %s)", P((int)bits(w, 39, 3), bits(w, 42, 1)), R(a), B(false));
        set_reg(c, d, t);
    } else if (OPM(0x5cb0000000000000ull, 0xfff8000000000000ull) || OPM(0x4cb0000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x38b0000000000000ull, 0xfef8000000000000ull)) {  // F2I (src fmt bits 10-11: 1 F16; dst size bits 8-9)
        char srcv[512];
        if (bits(w, 10, 2) == 1 && c->glsl) sprintf(srcv, "h2f((%s >> %du) & 0xFFFFu)", B(false), 16 * (int)bits(w, 41, 1));
        else if (bits(w, 10, 2) == 1) sprintf(srcv, "float(as_type<half2>(%s)[%d])", B(false), (int)bits(w, 41, 1));
        else strcpy(srcv, F(B(true)));
        const char *x = NA(srcv, bits(w, 45, 1), bits(w, 49, 1));
        int rnd = (int)bits(w, 39, 2);
        bool sgn = bits(w, 12, 1), i16 = bits(w, 8, 2) == 1;
        static const char *const rf[] = {"rint", "floor", "ceil", "trunc"};
        if (i16)
            sprintf(t, sgn ? "uint(int(clamp(%s(%s), -32768.0f, 32767.0f)))" : "uint(clamp(%s(%s), 0.0f, 65535.0f))", rf[rnd], x);
        else
            sprintf(t, sgn ? "uint(int(clamp(%s(%s), -2147483648.0f, 2147483520.0f)))" : "uint(clamp(%s(%s), 0.0f, 4294967040.0f))", rf[rnd], x);
        set_reg(c, d, t);
    } else if (OPM(0x5cb8000000000000ull, 0xfff8000000000000ull) || OPM(0x4cb8000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x38b8000000000000ull, 0xfef8000000000000ull)) {  // I2F
        bool sgn = bits(w, 13, 1);
        int sz = (int)bits(w, 10, 2), sel = (int)bits(w, 41, 2);
        char src[256];
        const char *bv = B(false);
        if (sz == 0) sprintf(src, sgn ? "int(char((%s >> %d) & 0xFF))" : "((%s >> %d) & 0xFFu)", bv, sel * 8);
        else if (sz == 1) sprintf(src, sgn ? "int(short((%s >> %d) & 0xFFFF))" : "((%s >> %d) & 0xFFFFu)", bv, sel * 8);
        else sprintf(src, sgn ? "int(%s)" : "%s", bv);
        sprintf(u, "float(%s)", src);
        if (bits(w, 8, 2) == 1) {  // F16 result in the low half
            char h[700];
            snprintf(h, sizeof h, c->glsl ? "(packHalf2x16(vec2(%s, 0.0f)))" : "(uint(as_type<ushort>(half(%s))))",
                     NA(u, bits(w, 45, 1), bits(w, 49, 1)));
            set_reg(c, d, h);
        } else {
            set_reg(c, d, FRES(NA(u, bits(w, 45, 1), bits(w, 49, 1)), false));
        }
    } else if (OPM(0x5ca8000000000000ull, 0xfff8000000000000ull) || OPM(0x4ca8000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x38a8000000000000ull, 0xfef8000000000000ull)) {  // F2F (formats: 1 F16, 2 F32; bit 41 = high half)
        int dfmt = (int)bits(w, 8, 2), sfmt = (int)bits(w, 10, 2);
        char srcv[512];
        if (sfmt == 1 && c->glsl) sprintf(srcv, "h2f((%s >> %du) & 0xFFFFu)", B(false), 16 * (int)bits(w, 41, 1));
        else if (sfmt == 1) sprintf(srcv, "float(as_type<half2>(%s)[%d])", B(false), (int)bits(w, 41, 1));
        else strcpy(srcv, F(B(true)));
        const char *x = NA(srcv, bits(w, 45, 1), bits(w, 49, 1));
        int mode = (int)((bits(w, 39, 2)) | (bits(w, 42, 1) << 2));
        switch (mode) {
        case 4: sprintf(t, "rint(%s)", x); break;
        case 5: sprintf(t, "floor(%s)", x); break;
        case 6: sprintf(t, "ceil(%s)", x); break;
        case 7: sprintf(t, "trunc(%s)", x); break;
        default: sprintf(t, "%s", x);
        }
        if (dfmt == 1) {  // F16 result in the low half, high half zero
            char h[1100];
            snprintf(h, sizeof h, c->glsl ? "(packHalf2x16(vec2(%s, 0.0f)))" : "(uint(as_type<ushort>(half(%s))))",
                     bits(w, 50, 1) ? (sprintf(u, "saturate(%s)", t), u) : t);
            set_reg(c, d, h);
        } else {
            set_reg(c, d, FRES(t, bits(w, 50, 1)));
        }
    } else if (OPM(0x5c10000000000000ull, 0xfff8000000000000ull) || OPM(0x4c10000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3810000000000000ull, 0xfef8000000000000ull)) {  // IADD
        if (bits(w, 43, 1) || bits(w, 47, 1)) c->uses_cc = true;
        sprintf(t, "(%s%s + %s%s%s)", bits(w, 49, 1) ? "-" : "", R(a), bits(w, 48, 1) ? "-" : "", B(false),
                bits(w, 43, 1) ? " + cc" : "");
        if (bits(w, 47, 1)) {
            sp(&c->body, "    { uint s = %s%s; uint t2 = %s%s; uint res = s + t2%s; cc = (res < s) ? 1u : 0u;\n", bits(w, 49, 1) ? "-" : "",
               R(a), bits(w, 48, 1) ? "-" : "", B(false), bits(w, 43, 1) ? " + cc" : "");
            if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      r%d = res;\n", d); }
            sp(&c->body, "    }\n");
        } else {
            set_reg(c, d, t);
        }
    } else if (OPM(0x1c00000000000000ull, 0xfe00000000000000ull)) {  // IADD32I (CC bit 52, X bit 53)
        bool wcc = bits(w, 52, 1), x = bits(w, 53, 1);
        if (wcc || x) c->uses_cc = true;
        if (c->glsl && maxwell_no_int64)
            sp(&c->body, "    { uint cya, cyb; uint sum = uaddCarry(%s%s, 0x%08xu, cya); sum = uaddCarry(sum, %s, cyb);%s\n",
               bits(w, 56, 1) ? "-" : "", R(a), (uint32_t)bits(w, 20, 32), x ? "cc" : "0u", wcc ? " cc = cya + cyb;" : "");
        else
        sp(&c->body, "    { ulong sum = ulong(%s%s) + ulong(0x%08xu)%s;%s\n", bits(w, 56, 1) ? "-" : "", R(a), (uint32_t)bits(w, 20, 32),
           x ? " + ulong(cc)" : "", wcc ? " cc = uint(sum >> 32) & 1u;" : "");
        if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      r%d = uint(sum);\n", d); }
        sp(&c->body, "    }\n");
    } else if (OPM(0x5cc0000000000000ull, 0xfff0000000000000ull) || OPM(0x4cc0000000000000ull, 0xfff0000000000000ull) ||
               OPM(0x38c0000000000000ull, 0xfef0000000000000ull)) {  // IADD3
        bool wcc3 = bits(w, 47, 1), x3 = bits(w, 48, 1);
        if (wcc3 || x3) {  // carry in/out (64-bit address math)
            c->uses_cc = true;
            if (c->glsl && maxwell_no_int64) {
                sp(&c->body, "    { uint cya, cyb, cyc; uint sum = uaddCarry(%s%s, %s%s, cya); sum = uaddCarry(sum, %s%s, cyb); sum = uaddCarry(sum, %s, cyc);\n",
                   bits(w, 51, 1) ? "-" : "", R(a), bits(w, 50, 1) ? "-" : "", B(false), bits(w, 49, 1) ? "-" : "",
                   R((int)bits(w, 39, 8)), x3 ? "cc" : "0u");
                if (wcc3) sp(&c->body, "      cc = (cya + cyb + cyc) & 1u;\n");
            } else {
            sp(&c->body, "    { ulong sum = ulong(%s%s) + ulong(%s%s) + ulong(%s%s)%s;\n", bits(w, 51, 1) ? "-" : "", R(a),
               bits(w, 50, 1) ? "-" : "", B(false), bits(w, 49, 1) ? "-" : "", R((int)bits(w, 39, 8)), x3 ? " + ulong(cc)" : "");
            if (wcc3) sp(&c->body, "      cc = uint(sum >> 32) & 1u;\n");
            }
            if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      r%d = uint(sum);\n", d); }
            sp(&c->body, "    }\n");
        } else {
            sprintf(t, "(%s%s + %s%s + %s%s)", bits(w, 51, 1) ? "-" : "", R(a), bits(w, 50, 1) ? "-" : "", B(false),
                    bits(w, 49, 1) ? "-" : "", R((int)bits(w, 39, 8)));
            set_reg(c, d, t);
        }
    } else if (OPM(0x5c18000000000000ull, 0xfff8000000000000ull) || OPM(0x4c18000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3818000000000000ull, 0xfef8000000000000ull)) {  // ISCADD
        sprintf(t, "((%s%s << %du) + %s%s)", bits(w, 49, 1) ? "-" : "", R(a), (int)bits(w, 39, 5), bits(w, 48, 1) ? "-" : "",
                B(false));
        if (bits(w, 47, 1)) {  // .CC: carry out for a following IADD.X (64-bit address math)
            c->uses_cc = true;
            sp(&c->body, "    { uint s = %s%s << %du; uint t2 = %s%s; uint res = s + t2; cc = (res < s) ? 1u : 0u;\n",
               bits(w, 49, 1) ? "-" : "", R(a), (int)bits(w, 39, 5), bits(w, 48, 1) ? "-" : "", B(false));
            if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      r%d = res;\n", d); }
            sp(&c->body, "    }\n");
        } else {
            set_reg(c, d, t);
        }
    } else if (OPM(0x1400000000000000ull, 0xfc00000000000000ull)) {  // ISCADD32I
        sprintf(t, "((%s << %du) + 0x%08xu)", R(a), (int)bits(w, 53, 5), (uint32_t)bits(w, 20, 32));
        set_reg(c, d, t);
    } else if (OPM(0x5b60000000000000ull, 0xfff0000000000000ull) || OPM(0x4b60000000000000ull, 0xfff0000000000000ull) ||
               OPM(0x3660000000000000ull, 0xfef0000000000000ull)) {  // ISETP
        char cmp[512];
        icmp_expr(cmp, (int)bits(w, 49, 3), R(a), B(false), bits(w, 48, 1));
        int p = (int)bits(w, 3, 3), q = (int)bits(w, 0, 3), bo = (int)bits(w, 45, 2);
        const char *pp = P((int)bits(w, 39, 3), bits(w, 42, 1));
        sp(&c->body, "    { bool cmp = %s; bool pp = %s;\n", cmp, pp);
        if (p != PT) { c->pred_used[p] = 1; sp(&c->body, "      p%d = cmp %s pp;\n", p, bool_op(bo)); }
        if (q != PT) { c->pred_used[q] = 1; sp(&c->body, "      p%d = !cmp %s pp;\n", q, bool_op(bo)); }
        sp(&c->body, "    }\n");
    } else if (OPM(0x5b50000000000000ull, 0xfff0000000000000ull) || OPM(0x4b50000000000000ull, 0xfff0000000000000ull) ||
               OPM(0x3650000000000000ull, 0xfef0000000000000ull)) {  // ISET
        char cmp[512];
        icmp_expr(cmp, (int)bits(w, 49, 3), R(a), B(false), bits(w, 48, 1));
        sprintf(t, "((%s) %s %s)", cmp, bool_op((int)bits(w, 45, 2)), P((int)bits(w, 39, 3), bits(w, 42, 1)));
        sprintf(u, bits(w, 44, 1) ? "(%s ? 0x3f800000u : 0u)" : "(%s ? 0xFFFFFFFFu : 0u)", t);
        if (bits(w, 47, 1)) {  // .CC: zero/sign flags of the result (often with RZ as the destination)
            c->uses_cc = true;
            sp(&c->body, "    { uint ccv = %s; ccz = ccv == 0u; ccs = int(ccv) < 0; }\n", u);
        }
        set_reg(c, d, u);
    } else if (OPM(0x5c20000000000000ull, 0xfff8000000000000ull) || OPM(0x4c20000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3820000000000000ull, 0xfef8000000000000ull)) {  // IMNMX
        bool sgn = bits(w, 48, 1);
        const char *x = R(a), *y = B(false), *p = P((int)bits(w, 39, 3), bits(w, 42, 1));
        if (sgn) sprintf(t, "uint(%s ? min(int(%s), int(%s)) : max(int(%s), int(%s)))", p, x, y, x, y);
        else sprintf(t, "(%s ? min(%s, %s) : max(%s, %s))", p, x, y, x, y);
        set_reg(c, d, t);
    } else if (OPM(0x5c48000000000000ull, 0xfff8000000000000ull) || OPM(0x4c48000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3848000000000000ull, 0xfef8000000000000ull)) {  // SHL
        const char *bv = B(false);
        if (bits(w, 39, 1)) sprintf(t, "(%s << (%s & 31u))", R(a), bv);
        else sprintf(t, "((%s) >= 32u ? 0u : (%s << (%s)))", bv, R(a), bv);
        set_reg(c, d, t);
        uint32_t sh = (uint32_t)bits(w, 20, 19);  // (an array element's offset: TEX.B handle arrays)
        if (OPM(0x3848000000000000ull, 0xfef8000000000000ull) && !bits(w, 56, 1) && sh < 16 && d != RZ)
            c->reg_scale[d] = 1u << sh;
    } else if (OPM(0x5c28000000000000ull, 0xfff8000000000000ull) || OPM(0x4c28000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3828000000000000ull, 0xfef8000000000000ull)) {  // SHR
        const char *bv = B(false);
        bool sgn = bits(w, 48, 1);
        if (sgn) sprintf(t, "uint(int(%s) >> min(%s, 31u))", R(a), bv);
        else sprintf(t, "((%s) >= 32u ? 0u : (%s >> (%s)))", bv, R(a), bv);
        set_reg(c, d, t);
    } else if (OPM(0x5c40000000000000ull, 0xfff8000000000000ull) || OPM(0x4c40000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3840000000000000ull, 0xfef8000000000000ull)) {  // LOP
        char x[64], y[256];
        sprintf(x, bits(w, 39, 1) ? "(~%s)" : "%s", R(a));
        sprintf(y, bits(w, 40, 1) ? "(~%s)" : "%s", B(false));
        static const char *const ops[] = {"&", "|", "^", ""};
        int op = (int)bits(w, 41, 2);
        if (op == 3) sprintf(t, "%s", y);
        else sprintf(t, "(%s %s %s)", x, ops[op], y);
        int pd = (int)bits(w, 48, 3);
        if (pd != PT) {
            c->pred_used[pd] = 1;
            int pop = (int)bits(w, 44, 2);
            sp(&c->body, "    { uint res = %s;\n", t);
            if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      r%d = res;\n", d); }
            sp(&c->body, "      p%d = %s; }\n", pd, pop == 2 ? "(res == 0u)" : pop == 3 ? "(res != 0u)" : pop == 1 ? "true" : "false");
        } else {
            set_reg(c, d, t);
        }
    } else if (OPM(0x0400000000000000ull, 0xfc00000000000000ull)) {  // LOP32I
        char x[64], y[64];
        sprintf(x, bits(w, 55, 1) ? "(~%s)" : "%s", R(a));
        sprintf(y, bits(w, 56, 1) ? "(~0x%08xu)" : "0x%08xu", (uint32_t)bits(w, 20, 32));
        static const char *const ops[] = {"&", "|", "^", ""};
        int op = (int)bits(w, 53, 2);
        if (op == 3) sprintf(t, "%s", y);
        else sprintf(t, "(%s %s %s)", x, ops[op], y);
        set_reg(c, d, t);
    } else if (OPM(0x5be0000000000000ull, 0xfff8000000000000ull) || OPM(0x3c00000000000000ull, 0xfc00000000000000ull) ||
               OPM(0x0200000000000000ull, 0xfe00000000000000ull)) {  // LOP3
        uint32_t lut;
        const char *bv, *cv;
        char bb[256];
        if ((w >> 56) == 0x5b) { lut = (uint32_t)bits(w, 28, 8); bv = R((int)bits(w, 20, 8)); cv = R((int)bits(w, 39, 8)); }
        else if ((w >> 58) == 0xf) { lut = (uint32_t)bits(w, 48, 8); sprintf(bb, "0x%08xu", (uint32_t)((uint32_t)bits(w, 20, 19) | ((uint32_t)bits(w, 56, 1) << 19) | (bits(w, 56, 1) ? 0xFFF00000u : 0))); bv = bb; cv = R((int)bits(w, 39, 8)); }
        else { lut = (uint32_t)bits(w, 48, 8); bv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, bb); cv = R((int)bits(w, 39, 8)); }
        char e[1024] = "0u";
        // sum of minterms
        int first = 1;
        for (int i = 0; i < 8; i++) {
            if (!(lut & (1u << i))) continue;
            char term[256];
            sprintf(term, "(%s%s & %s%s & %s%s)", (i & 4) ? "" : "~", R(a), (i & 2) ? "" : "~", bv, (i & 1) ? "" : "~", cv);
            if (first) { strcpy(e, term); first = 0; }
            else { strcat(e, " | "); strcat(e, term); }
        }
        sprintf(t, "(%s)", e);
        set_reg(c, d, t);
    } else if (OPM(0x5c00000000000000ull, 0xfff8000000000000ull) || OPM(0x4c00000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3800000000000000ull, 0xfef8000000000000ull)) {  // BFE
        const char *bv = B(false);
        bool sgn = bits(w, 48, 1);
        char src[96];
        if (bits(w, 40, 1)) snprintf(src, sizeof src, "brev(%s)", R(a));  // .BREV: the source bit-reversed first
        else snprintf(src, sizeof src, "%s", R(a));
        sprintf(t, sgn ? "bfe_s(%s, %s)" : "bfe_u(%s, %s)", src, bv);
        set_reg(c, d, t);
    } else if (OPM(0x5bf0000000000000ull, 0xfff8000000000000ull) || OPM(0x4bf0000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x36f0000000000000ull, 0xfef8000000000000ull) || OPM(0x53f0000000000000ull, 0xfff8000000000000ull)) {  // BFI
        const char *bv, *cv;
        char cb[256];
        if (OPM(0x53f0000000000000ull, 0xfff8000000000000ull)) {
            bv = R((int)bits(w, 39, 8)); cv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, cb);
            sprintf(t, "bfi(%s, %s, %s)", R(a), cv, bv);  // insert a into base (cbuf) with b = position/length
            // bfi with cbuf form: B = REG_39 as position/length, C = cbuf as base
            sprintf(t, "bfi(%s, %s, %s)", R(a), bv, cv);
        } else {
            bv = B(false); cv = R((int)bits(w, 39, 8));
            sprintf(t, "bfi(%s, %s, %s)", R(a), bv, cv);
        }
        set_reg(c, d, t);
    } else if (OPM(0x5b00000000000000ull, 0xffc0000000000000ull) || OPM(0x4e00000000000000ull, 0xfe00000000000000ull) ||
               OPM(0x3600000000000000ull, 0xfec0000000000000ull) || OPM(0x5100000000000000ull, 0xff80000000000000ull)) {  // XMAD
        // per Ryujinx's InstXmad* decoders and EmitXmad
        const char *bv, *cv;
        char cb[256], bb[256];
        bool hb, psl, mrg, ext, ha = bits(w, 53, 1);
        int cmode;
        uint64_t top = w >> 56;
        if (top == 0x5b) {  // reg, reg
            bv = R((int)bits(w, 20, 8)); cv = R((int)bits(w, 39, 8));
            hb = bits(w, 35, 1); psl = bits(w, 36, 1); mrg = bits(w, 37, 1); ext = bits(w, 38, 1); cmode = (int)bits(w, 50, 3);
        } else if ((top & 0xfe) == 0x4e) {  // cbuf B
            bv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, cb); cv = R((int)bits(w, 39, 8));
            hb = bits(w, 52, 1); psl = bits(w, 55, 1); mrg = bits(w, 56, 1); ext = bits(w, 54, 1); cmode = (int)bits(w, 50, 2);
        } else if ((top & 0xfe) == 0x36) {  // imm16 B
            sprintf(bb, "0x%xu", (uint32_t)bits(w, 20, 16)); bv = bb; cv = R((int)bits(w, 39, 8));
            hb = false; psl = bits(w, 36, 1); mrg = bits(w, 37, 1); ext = bits(w, 38, 1); cmode = (int)bits(w, 50, 3);
        } else {  // 0x51: B = reg39, C = cbuf
            bv = R((int)bits(w, 39, 8)); cv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, cb);
            hb = bits(w, 52, 1); psl = false; mrg = false; ext = bits(w, 54, 1); cmode = (int)bits(w, 50, 2);
        }
        bool sa = bits(w, 48, 1), sb = bits(w, 49, 1), wcc = bits(w, 47, 1);
        if (ext || wcc) c->uses_cc = true;
        sp(&c->body, "    { uint xa = (%s >> %d) & 0xFFFFu; uint xb = (%s >> %d) & 0xFFFFu; uint xbu = %s;\n", R(a), ha ? 16 : 0, bv, hb ? 16 : 0, bv);
        if (sa) sp(&c->body, "      xa = uint(int(short(xa)));\n");
        if (sb) sp(&c->body, "      xb = uint(int(short(xb)));\n");
        sp(&c->body, "      uint prod = xa * xb;%s\n", psl ? " prod <<= 16;" : "");
        switch (cmode) {
        case 1: sp(&c->body, "      uint cc_ = %s & 0xFFFFu;\n", cv); break;                                  // clo
        case 2: sp(&c->body, "      uint cc_ = %s >> 16;\n", cv); break;                                      // chi
        case 3: sp(&c->body, "      uint cc_ = %s - (((xa >> 31) << 16) + ((xb >> 31) << 16));\n", cv); break;  // csfu
        case 4: sp(&c->body, "      uint cc_ = %s + (xbu << 16);\n", cv); break;                              // cbcc
        default: sp(&c->body, "      uint cc_ = %s;\n", cv);                                                  // cfull
        }
        if (ext) sp(&c->body, "      uint res = prod + (cc & 1u);\n");
        else sp(&c->body, "      uint res = prod + cc_;\n");
        if (wcc) sp(&c->body, "      cc = (res < prod) ? 1u : 0u;\n");
        if (mrg) sp(&c->body, "      res = (res & 0xFFFFu) | (xbu << 16);\n");
        uint32_t scale = 0;  // (a TEX.B handle array's element offset, a * K by the usual pair of XMADs)
        if ((top & 0xfe) == 0x36 && !sa && !sb && !mrg && !ext && cmode == 0) {
            uint32_t k = (uint32_t)bits(w, 20, 16);
            int rc = (int)bits(w, 39, 8);
            if (!ha && !psl && rc == RZ) scale = k;                              // a.lo * K (an element under 65536)
            else if (ha && psl && rc != RZ && c->reg_scale[rc] == k) scale = k;  // (a.hi * K << 16) + a.lo * K
        }
        if (d != RZ) {
            c->reg_cbuf[d] = c->reg_cbuf_dyn[d] = 0;
            c->reg_scale[d] = scale;
        }
        if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      r%d = res;\n", d); }
        sp(&c->body, "    }\n");
    } else if (OPM(0x5090000000000000ull, 0xfff8000000000000ull)) {  // PSETP
        const char *pa = P((int)bits(w, 12, 3), bits(w, 15, 1)), *pb = P((int)bits(w, 29, 3), bits(w, 32, 1));
        const char *pcc = P((int)bits(w, 39, 3), bits(w, 42, 1));
        int bo1 = (int)bits(w, 24, 2), bo2 = (int)bits(w, 45, 2);
        int p = (int)bits(w, 3, 3), q = (int)bits(w, 0, 3);
        sp(&c->body, "    { bool v = (%s %s %s); bool pp = %s;\n", pa, bool_op(bo1), pb, pcc);
        if (p != PT) { c->pred_used[p] = 1; sp(&c->body, "      p%d = v %s pp;\n", p, bool_op(bo2)); }
        if (q != PT) { c->pred_used[q] = 1; sp(&c->body, "      p%d = !v %s pp;\n", q, bool_op(bo2)); }
        sp(&c->body, "    }\n");
    } else if (OPM(0x5088000000000000ull, 0xfff8000000000000ull)) {  // PSET
        const char *pa = P((int)bits(w, 12, 3), bits(w, 15, 1)), *pb = P((int)bits(w, 29, 3), bits(w, 32, 1));
        sprintf(t, "(((%s %s %s)) %s %s)", pa, bool_op((int)bits(w, 24, 2)), pb, bool_op((int)bits(w, 45, 2)),
                P((int)bits(w, 39, 3), bits(w, 42, 1)));
        sprintf(u, bits(w, 44, 1) ? "(%s ? 0x3f800000u : 0u)" : "(%s ? 0xFFFFFFFFu : 0u)", t);
        set_reg(c, d, u);
    } else if (OPM(0xf0c8000000000000ull, 0xfff8000000000000ull)) {  // S2R
        int sr = (int)bits(w, 20, 8);
        switch (sr) {
        case 0x12: set_reg(c, d, "0xbf800000u"); break;  // y_direction: -1 (lower-left)
        case 0x21: set_reg(c, d, "tid.x"); break;
        case 0x22: set_reg(c, d, "tid.y"); break;
        case 0x23: set_reg(c, d, "tid.z"); break;
        case 0x25: set_reg(c, d, "ctaid.x"); break;
        case 0x26: set_reg(c, d, "ctaid.y"); break;
        case 0x27: set_reg(c, d, "ctaid.z"); break;
        case 0x00: set_reg(c, d, "0u"); break;
        case 0x1d:  // invocation info: geometry - the vertices per primitive << 16 | the invocation
            if (c->stage == STAGE_GEOMETRY && c->key && c->key->gs_lib) sprintf(t, "(%uu << 16)", (unsigned)c->gs_nverts);
            else if (c->stage == STAGE_GEOMETRY) sprintf(t, "((%uu << 16) | uint(gl_InvocationID))", (unsigned)c->gs_nverts);
            else strcpy(t, "0u");
            set_reg(c, d, t);
            break;
        default: sprintf(t, "0u /* sr %#x */", sr); set_reg(c, d, t);
        }
    } else if (OPM(0xefa0000000000000ull, 0xfff8000000000000ull)) {  // AL2P: attribute address = register + offset
        int64_t off = (int64_t)bits(w, 20, 11);
        if (off & 0x400) off -= 0x800;
        sprintf(t, "(%s + %uu)", R(a), (uint32_t)off);
        set_reg(c, d, t);
    } else if (OPM(0xefe8000000000000ull, 0xfff8000000000000ull)) {  // PIXLD: per-pixel sample information
        // the render targets here are single-sampled: one sample (index 0, no offset), fully covered
        int mode = (int)bits(w, 31, 3);  // 0 COUNT, 1 COVMASK, 2 COVERAGE, 3 OFFSET, 4 CENTROID_OFFSET, 5 MY_INDEX, 6 INNER_COVERAGE
        set_reg(c, d, mode == 0 || mode == 1 || mode == 2 || mode == 6 ? "1u" : "0u");
    } else if (OPM(0x5c30000000000000ull, 0xfff8000000000000ull) || OPM(0x4c30000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3830000000000000ull, 0xfef8000000000000ull)) {  // FLO
        // index of the most significant one (signed: of the first bit differing from the sign), ~0 if none.
        // .INV (bit 40): of the inverted source. .SH (bit 41): as a shift amount, 31 - index (~0 stays) - with
        // BFE.BREV first that is the index of the lowest one (the "for each set bit" loops)
        char src[160], msb[600];
        snprintf(src, sizeof src, bits(w, 40, 1) ? "(~%s)" : "%s", B(false));
        snprintf(msb, sizeof msb, bits(w, 48, 1) ? "(int(%s) < 0 ? (31u - clz(~%s)) : (31u - clz(%s)))" : "(31u - clz(%s))",
                 src, src, src);
        if (bits(w, 41, 1)) snprintf(t, 1600, "(%s == 0xFFFFFFFFu ? 0xFFFFFFFFu : (%s ^ 31u))", msb, msb);
        else snprintf(t, 1600, "%s", msb);
        set_reg(c, d, t);
    } else if (OPM(0x5c08000000000000ull, 0xfff8000000000000ull) || OPM(0x4c08000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3808000000000000ull, 0xfef8000000000000ull)) {  // POPC
        sprintf(t, bits(w, 40, 1) ? "popcount(~%s)" : "popcount(%s)", B(false));
        set_reg(c, d, t);
    } else if (OPM(0x5c38000000000000ull, 0xfff8000000000000ull) || OPM(0x4c38000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x3838000000000000ull, 0xfef8000000000000ull)) {  // IMUL
        if (bits(w, 39, 1)) sprintf(t, bits(w, 40, 1) ? "uint(mulhi(int(%s), int(%s)))" : "mulhi(%s, %s)", R(a), B(false));
        else sprintf(t, "(%s * %s)", R(a), B(false));
        set_reg(c, d, t);
    } else if (OPM(0x1f00000000000000ull, 0xff00000000000000ull)) {  // IMUL32I
        sprintf(t, "(%s * 0x%08xu)", R(a), (uint32_t)bits(w, 20, 32));
        set_reg(c, d, t);
    } else if (OPM(0x5ce0000000000000ull, 0xfff8000000000000ull) || OPM(0x4ce0000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x38e0000000000000ull, 0xfef8000000000000ull)) {  // I2I
        int dt = (int)((bits(w, 8, 2)) | (bits(w, 12, 1) << 2)), st = (int)((bits(w, 10, 2)) | (bits(w, 13, 1) << 2));
        int sel = (int)bits(w, 41, 2);
        char src[256];
        const char *bv = B(false);
        int ssz = st & 3;
        bool ssg = st & 4;
        if (ssz == 0) sprintf(src, ssg ? "int(char((%s >> %d) & 0xFFu))" : "int((%s >> %d) & 0xFFu)", bv, sel * 8);
        else if (ssz == 1) sprintf(src, ssg ? "int(short((%s >> %d) & 0xFFFFu))" : "int((%s >> %d) & 0xFFFFu)", bv, sel * 8);
        else sprintf(src, "int(%s)", bv);
        if (bits(w, 49, 1)) { sprintf(u, "abs(%s)", src); strcpy(src, u); }
        if (bits(w, 45, 1)) { sprintf(u, "(-%s)", src); strcpy(src, u); }
        int dsz = dt & 3;
        bool dsg = dt & 4, sat = bits(w, 50, 1);
        if (dsz == 0) sprintf(t, sat ? (dsg ? "uint(clamp(%s, -128, 127))" : "uint(clamp(%s, 0, 255))") : "(uint(%s) & 0xFFu)", src);
        else if (dsz == 1) sprintf(t, sat ? (dsg ? "uint(clamp(%s, -32768, 32767))" : "uint(clamp(%s, 0, 65535))") : "(uint(%s) & 0xFFFFu)", src);
        else sprintf(t, "uint(%s)", src);
        set_reg(c, d, t);
        if (bits(w, 47, 1)) {  // .CC: zero/sign flags of the result
            c->uses_cc = true;
            sp(&c->body, "    { uint ccv = %s; ccz = ccv == 0u; ccs = int(ccv) < 0; }\n", t);
        }
    } else if (OPM(0x5bc0000000000000ull, 0xfff0000000000000ull) || OPM(0x4bc0000000000000ull, 0xfff0000000000000ull) ||
               OPM(0x36c0000000000000ull, 0xfef0000000000000ull) || OPM(0x53c0000000000000ull, 0xfff0000000000000ull)) {  // PRMT
        const char *bv, *cv;
        char cb[256];
        if (OPM(0x53c0000000000000ull, 0xfff0000000000000ull)) { bv = R((int)bits(w, 39, 8)); cv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, cb); }
        else { bv = B(false); cv = R((int)bits(w, 39, 8)); }
        if (bits(w, 48, 4)) fail(c, "prmt mode");
        sprintf(t, "prmt(%s, %s, %s)", R(a), cv, bv);
        set_reg(c, d, t);
    } else if (OPM(0x5cf8000000000000ull, 0xfff8000000000000ull) || OPM(0x38f8000000000000ull, 0xfef8000000000000ull) ||
               OPM(0x5bf8000000000000ull, 0xfff8000000000000ull) || OPM(0x36f8000000000000ull, 0xfef8000000000000ull)) {  // SHF
        bool right = (w >> 56) == 0x5c || (w >> 57) == (0x38 >> 1);
        const char *sh = ((w >> 60) == 3) ? B(false) : R((int)bits(w, 20, 8));
        const char *hi = R((int)bits(w, 39, 8));
        if (c->glsl && maxwell_no_int64) sprintf(t, "%s(%s, %s, %s)", right ? "shf_r" : "shf_l", hi, R(a), sh);
        else if (right) sprintf(t, "uint((((ulong(%s) << 32) | ulong(%s)) >> (%s & 31u)))", hi, R(a), sh);
        else sprintf(t, "uint((((ulong(%s) << 32) | ulong(%s)) << (%s & 31u)) >> 32)", hi, R(a), sh);
        set_reg(c, d, t);
    } else if (OPM(0xeed0000000000000ull, 0xfff8000000000000ull) || OPM(0xeed8000000000000ull, 0xfff8000000000000ull)) {  // LDG / STG
        bool store = bits(w, 51, 1);
        bool wide = bits(w, 45, 1);
        int size = (int)bits(w, 48, 3);
        int64_t off = sbits(w, 20, 24);
        c->info->uses_gmem = true;
        char addr[256];
        if (a == RZ) sprintf(addr, "ulong(%lld)", (long long)off);
        else if (wide) sprintf(addr, "((ulong(%s) << 32 | ulong(%s)) + ulong(%lld))", R(a + 1), R(a), (long long)off);
        else sprintf(addr, "(ulong(%s) + ulong(%lld))", R(a), (long long)off);
        // (GLSL) ga: the heap offset (the compute fast-copy table's addresses); gi: the offset in gmem_ - the
        // renderer's window onto the heap with maxwell_gmem_window (exec.c gmem_info: on macOS only the part holding
        // the game's memory pools, where the heap is too large for one allocation its top - gbase), else the heap from
        // maxwell_gmem_base. Several windows (gmem_many): gw, the heap offset in words, which gm_ld and the others look up
        bool many = c->glsl && gmem_many();
        if (c->glsl && maxwell_no_int64) {  // (ga, gi: the low words, all there is of an offset inside the heap's first 4 GB)
            uint64_t k = (uint64_t)off - maxwell_gmem_base;
            sp(&c->body, "    { uint cya; uint ga = uaddCarry(%s, 0x%xu, cya); uint gah = %s + 0x%xu + cya;", a == RZ ? "0u" : R(a),
               (uint32_t)k, a != RZ && wide ? R(a + 1) : "0u", (uint32_t)(k >> 32));
            if (maxwell_gmem_window && !many)
                sp(&c->body, " uint gi = ga - gbase.x; bool ok = gah == 0u && ga >= gbase.x && gi < gbase.y;\n");
            else
                sp(&c->body, " uint %s; bool ok = gah < 0x%xu || (gah == 0x%xu && ga < 0x%xu);\n",
                   many ? "gw = (ga >> 2) | (gah << 30)" : "gi = ga", (uint32_t)(maxwell_gmem_size >> 32),
                   (uint32_t)(maxwell_gmem_size >> 32), (uint32_t)maxwell_gmem_size);
        } else if (many)
            sp(&c->body, "    { ulong ga = %s - 0x%llxul; uint gw = uint(ga >> 2); bool ok = ga < 0x%llxul;\n", addr,
               (unsigned long long)maxwell_gmem_base, (unsigned long long)maxwell_gmem_size);
        else if (c->glsl && maxwell_gmem_window)
            sp(&c->body, "    { ulong ga = %s - 0x%llxul; ulong gi = ga - ulong(gbase.x); bool ok = gi < ulong(gbase.y);\n", addr,
               (unsigned long long)maxwell_gmem_base);
        else if (c->glsl)
            sp(&c->body, "    { ulong ga = %s - 0x%llxul; ulong gi = ga; bool ok = ga < 0x%llxul;\n", addr,
               (unsigned long long)maxwell_gmem_base, (unsigned long long)maxwell_gmem_size);
        else
            sp(&c->body, "    { ulong ga = %s - 0x%llxul; bool ok = ga < 0x%llxul;\n", addr,
               (unsigned long long)maxwell_gmem_base, (unsigned long long)maxwell_gmem_size);
        static const char *const ld_small[] = {"uint(gmem[ga])", "uint(int(char(gmem[ga])))",
                                               "uint(*(device ushort *)(gmem + ga))", "uint(int(*(device short *)(gmem + ga)))"};
        int nw = size == 5 ? 2 : size >= 6 ? 4 : 1;
        if (c->glsl && c->stage == STAGE_COMPUTE) {
            // Compute (Vulkan): the guest heap is host memory across PCIe on a discrete GPU, and a shader storing to
            // it in a loop crawls (the little chain chomps in Madam MeowMeow's house: ~4 ms a dispatch, ~0.07 ms without
            // the heap stores). The dispatch's storage buffers are copied to a device-local buffer (gfast_, address
            // table gmap: exec.c gfast_prepare) and back after it: loads and stores inside them use that copy.
            // Anything outside the table goes to the heap as before.
            c->info->uses_gmem_map = true;
            static const char *const gl_small[] = {
                "(%s >> (uint(ga & 3ul) * 8u)) & 0xFFu", "uint(sx8(%s >> (uint(ga & 3ul) * 8u)))",
                "(%s >> (uint(ga & 2ul) * 8u)) & 0xFFFFu", "uint(sx16(%s >> (uint(ga & 2ul) * 8u)))"};
            sp(&c->body, "      uint fw = ok ? gfind(uint(ga)) : 0xFFFFFFFFu;\n");
            if (!store) {
                if (size < 4) {
                    if (d != RZ) {
                        char fast[160], slow[160];
                        snprintf(fast, sizeof fast, gl_small[size], "gfast_.w[fw]");
                        snprintf(slow, sizeof slow, gl_small[size], many ? "gm_ld(gw)" : "gmem_.w[uint(gi >> 2)]");
                        c->reg_used[d] = 1;
                        sp(&c->body, "      r%d = fw != 0xFFFFFFFFu ? %s : ok ? %s : 0u;\n", d, fast, slow);
                    }
                } else {
                    for (int k = 0; k < nw; k++)
                        if (d != RZ && d + k < RZ) {
                            c->reg_used[d + k] = 1;
                            sp(&c->body, many ? "      r%d = fw != 0xFFFFFFFFu ? gfast_.w[fw + %du] : ok ? gm_ld(gw + %du) : 0u;\n"
                                              : "      r%d = fw != 0xFFFFFFFFu ? gfast_.w[fw + %du] : ok ? gmem_.w[uint(gi >> 2) + %du] : 0u;\n",
                               d + k, k, k);
                        }
                }
            } else {
                c->uses_gmem_store = true;
                c->info->uses_gmem_store = true;
                if (size < 4) {
                    uint32_t m = size < 2 ? 0xFFu : 0xFFFFu;
                    const char *bm = size < 2 ? "3ul" : "2ul";
                    sp(&c->body, "      if (ok) { uint sh = uint(ga & %s) * 8u; uint v = (%s & 0x%xu) << sh;\n", bm, R(d), m);
                    sp(&c->body, "        if (fw != 0xFFFFFFFFu) { atomicAnd(gfast_.w[fw], ~(0x%xu << sh)); atomicOr(gfast_.w[fw], v); }\n", m);
                    sp(&c->body, many ? "        else { gm_and(gw, ~(0x%xu << sh)); gm_or(gw, v); } }\n"
                                      : "        else { atomicAnd(gmem_.w[uint(gi >> 2)], ~(0x%xu << sh)); atomicOr(gmem_.w[uint(gi >> 2)], v); } }\n", m);
                } else {
                    for (int k = 0; k < nw; k++)
                        sp(&c->body, many ? "      if (fw != 0xFFFFFFFFu) gfast_.w[fw + %du] = %s; else if (ok) gm_st(gw + %du, %s);\n"
                                          : "      if (fw != 0xFFFFFFFFu) gfast_.w[fw + %du] = %s; else if (ok) gmem_.w[uint(gi >> 2) + %du] = %s;\n", k,
                           R(d == RZ ? RZ : d + k), k, R(d == RZ ? RZ : d + k));
                }
            }
        } else if (c->glsl) {  // gmem_.w[]: 32-bit words; sub-word accesses within the containing word
            static const char *const gl_small1[] = {
                "(gmem_.w[uint(gi >> 2)] >> (uint(ga & 3ul) * 8u)) & 0xFFu",
                "uint(sx8(gmem_.w[uint(gi >> 2)] >> (uint(ga & 3ul) * 8u)))",
                "(gmem_.w[uint(gi >> 2)] >> (uint(ga & 2ul) * 8u)) & 0xFFFFu",
                "uint(sx16(gmem_.w[uint(gi >> 2)] >> (uint(ga & 2ul) * 8u)))"};
            static const char *const gl_smalln[] = {
                "(gm_ld(gw) >> (uint(ga & 3ul) * 8u)) & 0xFFu", "uint(sx8(gm_ld(gw) >> (uint(ga & 3ul) * 8u)))",
                "(gm_ld(gw) >> (uint(ga & 2ul) * 8u)) & 0xFFFFu", "uint(sx16(gm_ld(gw) >> (uint(ga & 2ul) * 8u)))"};
            const char *const *gl_small = many ? gl_smalln : gl_small1;
            if (!store) {
                if (size < 4) {
                    if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      if (ok) r%d = %s; else r%d = 0u;\n", d, gl_small[size], d); }
                } else {
                    for (int k = 0; k < nw; k++)
                        if (d != RZ && d + k < RZ) {
                            c->reg_used[d + k] = 1;
                            sp(&c->body, many ? "      if (ok) r%d = gm_ld(gw + %du); else r%d = 0u;\n"
                                              : "      if (ok) r%d = gmem_.w[uint(gi >> 2) + %du]; else r%d = 0u;\n", d + k, k, d + k);
                        }
                }
            } else {
                c->uses_gmem_store = true;
                if (size < 4)
                    sp(&c->body, many ? "      if (ok) { uint sh = uint(ga & %s) * 8u; gm_and(gw, ~(0x%xu << sh)); gm_or(gw, (%s & 0x%xu) << sh); }\n"
                                      : "      if (ok) { uint wi = uint(gi >> 2); uint sh = uint(ga & %s) * 8u; atomicAnd(gmem_.w[wi], ~(0x%xu << sh)); "
                       "atomicOr(gmem_.w[wi], (%s & 0x%xu) << sh); }\n", size < 2 ? "3ul" : "2ul", size < 2 ? 0xFFu : 0xFFFFu, R(d),
                       size < 2 ? 0xFFu : 0xFFFFu);
                else
                    for (int k = 0; k < nw; k++)
                        sp(&c->body, many ? "      if (ok) gm_st(gw + %du, %s);\n" : "      if (ok) gmem_.w[uint(gi >> 2) + %du] = %s;\n", k,
                           R(d == RZ ? RZ : d + k));
            }
        } else if (!store) {
            if (size < 4) {
                if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      r%d = ok ? %s : 0u;\n", d, ld_small[size]); }
            } else {
                for (int k = 0; k < nw; k++)
                    if (d != RZ && d + k < RZ) { c->reg_used[d + k] = 1; sp(&c->body, "      r%d = ok ? *(device uint *)(gmem + ga + %du) : 0u;\n", d + k, k * 4); }
            }
        } else {
            if (size == 0 || size == 1) sp(&c->body, "      if (ok) gmem[ga] = uchar(%s);\n", R(d));
            else if (size == 2 || size == 3) sp(&c->body, "      if (ok) *(device ushort *)(gmem + ga) = ushort(%s);\n", R(d));
            else
                for (int k = 0; k < nw; k++)
                    sp(&c->body, "      if (ok) *(device uint *)(gmem + ga + %du) = %s;\n", k * 4, R(d == RZ ? RZ : d + k));
        }
        sp(&c->body, "    }\n");
    } else if (emit_half(c, w)) {
    } else if (OPM(0x50f8000000000000ull, 0xfff8000000000000ull)) {  // FSWZADD
        // per quad lane (laneid & 3), 2 bits of the swizzle pick: a+b, b-a, a-b, b
        uint32_t swz = (uint32_t)bits(w, 28, 8);
        if (c->stage != STAGE_FRAGMENT) {
            sprintf(t, "as_type<uint>(%s + %s)", F(R(a)), F(R((int)bits(w, 20, 8))));
        } else {
            c->uses_lane = true;
            sprintf(t, "as_type<uint>(fswzadd(%s, %s, 0x%02xu, lane))", F(R(a)), F(R((int)bits(w, 20, 8))), swz);
        }
        set_reg(c, d, t);
    } else if (OPM(0x5b40000000000000ull, 0xfff0000000000000ull) || OPM(0x4b40000000000000ull, 0xfff0000000000000ull) ||
               OPM(0x3640000000000000ull, 0xfef0000000000000ull) || OPM(0x5340000000000000ull, 0xfff0000000000000ull)) {  // ICMP
        char cmp[512], cb[256], bb[256];
        const char *bv, *cv;
        if (OPM(0x5340000000000000ull, 0xfff0000000000000ull)) {
            bv = R((int)bits(w, 39, 8));
            cv = cbuf_ref(c, (int)bits(w, 34, 5), bits(w, 20, 14) * 4, NULL, cb);
        } else {
            bv = operand_b(c, w, false, bb);
            cv = R((int)bits(w, 39, 8));
        }
        icmp_expr(cmp, (int)bits(w, 49, 3), cv, "0u", bits(w, 48, 1));
        sprintf(t, "(%s ? %s : %s)", cmp, R(a), bv);
        set_reg(c, d, t);
    } else if (OPM(0xef40000000000000ull, 0xfff8000000000000ull) || OPM(0xef50000000000000ull, 0xfff8000000000000ull)) {  // LDL / STL
        // thread-private local memory, modelled as a word array (byte/short accesses within a word)
        bool store = bits(w, 52, 1);
        int size = (int)bits(w, 48, 3);
        int32_t off = (int32_t)sbits(w, 20, 24);
        c->uses_local = true;
        char addr[128];
        if (a == RZ) sprintf(addr, "%du", off);
        else sprintf(addr, "(%s + %du)", R(a), (uint32_t)off);
        int nw = size == 5 ? 2 : size >= 6 ? 4 : 1;
        sp(&c->body, "    { uint la = %s;\n", addr);
        if (!store) {
            if (size < 4) {
                static const char *const ext[] = {"(v >> sh) & 0xFFu", "uint(int(char((v >> sh) & 0xFFu)))", "(v >> sh) & 0xFFFFu",
                                                  "uint(int(short((v >> sh) & 0xFFFFu)))"};
                if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      uint v = lmem[(la >> 2) & %du]; uint sh = (la & 3u) * 8u; r%d = %s;\n", LMEM_WORDS - 1, d, ext[size]); }
            } else {
                for (int k = 0; k < nw; k++)
                    if (d != RZ && d + k < RZ) { c->reg_used[d + k] = 1; sp(&c->body, "      r%d = lmem[((la >> 2) + %du) & %du];\n", d + k, k, LMEM_WORDS - 1); }
            }
        } else {
            if (size < 4) {
                uint32_t m = size < 2 ? 0xFFu : 0xFFFFu;
                sp(&c->body, "      uint sh = (la & 3u) * 8u; uint i = (la >> 2) & %du; lmem[i] = (lmem[i] & ~(0x%xu << sh)) | ((%s & 0x%xu) << sh);\n",
                   LMEM_WORDS - 1, m, R(d), m);
            } else {
                for (int k = 0; k < nw; k++)
                    sp(&c->body, "      lmem[((la >> 2) + %du) & %du] = %s;\n", k, LMEM_WORDS - 1, R(d == RZ ? RZ : d + k));
            }
        }
        sp(&c->body, "    }\n");
    } else if (OPM(0xef10000000000000ull, 0xfff8000000000000ull)) {  // SHFL
        int mode = (int)bits(w, 30, 2);
        char bb[32];
        const char *bv = bits(w, 28, 1) ? (sprintf(bb, "%uu", (unsigned)bits(w, 20, 5)), bb) : R((int)bits(w, 20, 8));
        int pd = (int)bits(w, 48, 3);
        if (c->stage == STAGE_VERTEX) {
            set_reg(c, d, R(a));  // no SIMD-group functions in vertex functions: lane-local value
        } else if (c->glsl) {  // a quad xor (lane mask < 4) is the subgroup xor within the quad
            static const char *const fn[] = {"subgroupShuffle", "subgroupShuffleUp", "subgroupShuffleDown", "subgroupShuffleXor"};
            sprintf(t, "%s(%s, uint(%s))", fn[mode], R(a), bv);
            set_reg(c, d, t);
        } else if (mode == 3) {
            bool quad = bits(w, 28, 1) && bits(w, 20, 5) < 4;
            sprintf(t, quad ? "quad_shuffle_xor(%s, ushort(%s))" : "simd_shuffle_xor(%s, ushort(%s))", R(a), bv);
            set_reg(c, d, t);
        } else {
            static const char *const fn[] = {"simd_shuffle", "simd_shuffle_up", "simd_shuffle_down"};
            sprintf(t, "%s(%s, ushort(%s))", fn[mode], R(a), bv);
            set_reg(c, d, t);
        }
        if (pd != PT) { c->pred_used[pd] = 1; sp(&c->body, "    p%d = true;\n", pd); }
    } else if (OPM(0x38f0000000000000ull, 0xfef8000000000000ull) || OPM(0x5cf0000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x4cf0000000000000ull, 0xfff8000000000000ull)) {  // R2P
        if (bits(w, 40, 1)) { fail(c, "r2p cc"); }
        int shift = (int)bits(w, 41, 2) * 8;
        const char *mask = B(false);
        for (int i = 0; i < 7; i++) {
            c->pred_used[i] = 1;
            sp(&c->body, c->glsl ? "    if (((%s >> %du) & 1u) != 0u) p%d = ((%s >> %du) & 1u) != 0u;\n"
                                 : "    if ((%s >> %du) & 1u) p%d = ((%s >> %du) & 1u) != 0u;\n", mask, i, i, R(a), shift + i);
        }
    } else if (OPM(0x38e8000000000000ull, 0xfef8000000000000ull) || OPM(0x5ce8000000000000ull, 0xfff8000000000000ull) ||
               OPM(0x4ce8000000000000ull, 0xfff8000000000000ull)) {  // P2R
        int shift = (int)bits(w, 41, 2) * 8;
        const char *mask = B(false);
        if (bits(w, 40, 1)) {  // .CC: the flags Z, S, C, O as bits 0-3 (overflow isn't tracked: 0)
            c->uses_cc = true;
            sp(&c->body, "    { uint pr = (ccz ? 1u : 0u) | (ccs ? 2u : 0u) | ((cc & 1u) << 2);\n");
            sp(&c->body, "      uint m = (%s & 0xFu) << %du;\n", mask, shift);
            if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      r%d = (%s & ~m) | ((pr << %du) & m);\n", d, R(a), shift); }
            sp(&c->body, "    }\n");
            goto p2r_done;
        }
        sp(&c->body, "    { uint pr = 0u;\n");
        for (int i = 0; i < 7; i++) { c->pred_used[i] = 1; sp(&c->body, "      pr |= (p%d ? 1u : 0u) << %du;\n", i, i); }
        sp(&c->body, "      uint m = (%s & 0x7Fu) << %du;\n", mask, shift);
        if (d != RZ) { c->reg_used[d] = 1; sp(&c->body, "      r%d = (%s & ~m) | ((pr << %du) & m);\n", d, R(a), shift); }
        sp(&c->body, "    }\n");
    p2r_done:;
    } else if (OPM(0xe250000000000000ull, 0xfff0000000000020ull)) {  // BRX reg + imm (relative)
        // computed targets can name a scheduling word; execution continues at the next slot (as for BRA)
        sp(&c->body, "    { uint t = %uu + %s + 0x%08xu; if (((t >> 3) & 3u) == 0u) t += 8u; pc = t; continue; }\n", pc + 8, R(a),
           (uint32_t)sbits(w, 20, 24));
    } else if (OPM(0x50a0000000000000ull, 0xfff8000000000000ull)) {  // CSETP (zero/sign flags only)
        const char *cond = cc_cond(c, (int)bits(w, 8, 5));
        c->uses_cc = true;
        int p = (int)bits(w, 3, 3), q = (int)bits(w, 0, 3), bo = (int)bits(w, 45, 2);
        const char *pc_ = P((int)bits(w, 39, 3), bits(w, 42, 1));
        sp(&c->body, "    { bool cmp = %s; bool pp = %s;\n", cond, pc_);
        if (p != PT) { c->pred_used[p] = 1; sp(&c->body, "      p%d = cmp %s pp;\n", p, bool_op(bo)); }
        if (q != PT) { c->pred_used[q] = 1; sp(&c->body, "      p%d = !cmp %s pp;\n", q, bool_op(bo)); }
        sp(&c->body, "    }\n");
    } else if (OPM(0x5098000000000000ull, 0xfff8000000000000ull)) {  // CSET
        fail(c, "cset");
    } else if (OPM(0x5f00000000000000ull, 0xff80000000000000ull)) {  // VMAD: d = a.sel * b.sel + c
        // (geometry shaders' prologue: the invocation times the vertices per primitive plus the vertex number)
        if (bits(w, 51, 2) || bits(w, 53, 3) || bits(w, 47, 1)) { fail(c, "vmad scale / neg / sat / cc"); goto vmad_done; }
        char va[160], vb[160], tb[16];
        video_operand(va, R(a), (int)bits(w, 36, 2), (int)bits(w, 37, 2), bits(w, 48, 1));
        if (bits(w, 50, 1)) video_operand(vb, reg(c, (int)bits(w, 20, 8), tb), (int)bits(w, 28, 2), (int)bits(w, 29, 2), bits(w, 49, 1));
        else if (bits(w, 49, 1)) sprintf(vb, "%uu", (uint32_t)(int32_t)(int16_t)bits(w, 20, 16));
        else sprintf(vb, "%uu", (uint32_t)bits(w, 20, 16));
        sprintf(t, "(%s * %s + %s)", va, vb, R((int)bits(w, 39, 8)));
        set_reg(c, d, t);
    vmad_done:;
    } else if (OPM(0x50f0000000000000ull, 0xfff8000000000000ull)) {  // VSETP: p = (a.sel cmp b.sel) bop q
        static const char *const cmps[] = {"false", "<", "==", "<=", ">", "!=", ">=", "true"};
        char va[160], vb[160], tb[16], ce[400];
        bool sgn = bits(w, 48, 1) || bits(w, 49, 1);
        video_operand(va, R(a), (int)bits(w, 36, 2), (int)bits(w, 37, 2), bits(w, 48, 1));
        if (bits(w, 50, 1)) video_operand(vb, reg(c, (int)bits(w, 20, 8), tb), (int)bits(w, 28, 2), (int)bits(w, 29, 2), bits(w, 49, 1));
        else sprintf(vb, "%uu", (uint32_t)bits(w, 20, 16));
        int op = (int)bits(w, 43, 3);
        if (op == 0 || op == 7) strcpy(ce, cmps[op]);
        else if (sgn) sprintf(ce, "(int(%s) %s int(%s))", va, cmps[op], vb);
        else sprintf(ce, "(%s %s %s)", va, cmps[op], vb);
        int p = (int)bits(w, 3, 3), q = (int)bits(w, 0, 3), bo = (int)bits(w, 45, 2);
        sp(&c->body, "    { bool cmp = %s; bool pp = %s;\n", ce, P((int)bits(w, 39, 3), bits(w, 42, 1)));
        if (p != PT) { c->pred_used[p] = 1; sp(&c->body, "      p%d = cmp %s pp;\n", p, bool_op(bo)); }
        if (q != PT) { c->pred_used[q] = 1; sp(&c->body, "      p%d = !cmp %s pp;\n", q, bool_op(bo)); }
        sp(&c->body, "    }\n");
    } else if (OPM(0xefd0000000000000ull, 0xfff8000000000000ull)) {  // ISBERD: a vertex's attribute buffer entry
        // (geometry: the vertex number in, the handle ALD takes out - here they are the same)
        if (bits(w, 31, 4) || bits(w, 47, 2)) fail(c, "isberd mode");
        else set_reg(c, d, R(a));
    } else if (OPM(0xfbe0000000000000ull, 0xfff8000000000000ull) || OPM(0xf6e0000000000000ull, 0xfef8000000000000ull) ||
               OPM(0xebe0000000000000ull, 0xfff8000000000000ull)) {  // OUT: emit the vertex / end the primitive
        if (c->stage != STAGE_GEOMETRY || !c->glsl) { fail(c, "out outside a geometry shader"); goto out_done; }
        int type = (int)bits(w, 39, 2);  // 1 emit, 2 cut, 3 both
        if (type & 1) sp(&c->body, "    gs_emit();\n");
        if (type & 2)
            sp(&c->body, c->key && c->key->gs_lib ? "    gs_end();\n"
                         : c->key && c->key->xfb && c->glsl ? "    xfb_n = 0u; EndPrimitive();\n" : "    EndPrimitive();\n");
        set_reg(c, d, R(a));  // (the next vertex's handle)
    out_done:;
    } else if (OPM(0xf0a8000000000000ull, 0xfff8000000000000ull)) {  // BAR
        if (!c->glsl) sp(&c->body, "    threadgroup_barrier(mem_flags::mem_threadgroup);\n");
        else if (c->stage == STAGE_COMPUTE) sp(&c->body, "    barrier();\n");
        else sp(&c->body, "    /* bar */\n");  // GLSL barrier() is compute / tessellation only
    } else {
        fail(c, "unknown instruction %016llx at %#x", (unsigned long long)w, pc);
    }
    (void)op13;
    if (guarded) sp(&c->body, "  }\n");
}

// ------------------------------------------------------------------ program assembly
static bool is_branch_target_op(uint64_t w) {
    return ((w & 0xfff0000000000020ull) == 0xe240000000000000ull);
}

// ------------------------------------------------------------------ GLSL output
static bool id_start(char ch) { return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_'; }
static bool id_char(char ch) { return id_start(ch) || (ch >= '0' && ch <= '9'); }

// MSL-spelled instruction body -> GLSL (token-aware; comments and numbers are copied as they are).
static void glsl_rewrite(Ctx *c, Str *o, const char *src) {
    static const char *const map[][2] = {
        {"float2", "vec2"}, {"float3", "vec3"}, {"float4", "vec4"}, {"int2", "ivec2"}, {"int3", "ivec3"},
        {"int4", "ivec4"}, {"uint2", "uvec2"}, {"uint3", "uvec3"}, {"uint4", "uvec4"}, {"bool2", "bvec2"},
        {"ulong", "uint64_t"}, {"rsqrt", "inversesqrt"}, {"rint", "roundEven"}, {"front_facing", "gl_FrontFacing"},
        {"point_coord", "gl_PointCoord"}, {"lane", "gl_SubgroupInvocationID"}, {"vid", "uint(gl_VertexIndex)"},
        {"iid", "uint(gl_InstanceIndex)"},
        // (the prelude's: MoltenVK's SPIR-V -> MSL keeps function names, and calls to its own fmin / fmax / clz
        // were ambiguous next to Metal's - the pipeline failed to build)
        {"fmin", "fminnm"}, {"fmax", "fmaxnm"}, {"clz", "clz32"},
    };
    const char *p = src;
    while (*p) {
        if (p[0] == '/' && p[1] == '*') {
            const char *e = strstr(p + 2, "*/");
            e = e ? e + 2 : p + strlen(p);
            sp(o, "%.*s", (int)(e - p), p);
            p = e;
            continue;
        }
        if (p[0] == '/' && p[1] == '/') {
            const char *e = strchr(p, '\n');
            if (!e) e = p + strlen(p);
            sp(o, "%.*s", (int)(e - p), p);
            p = e;
            continue;
        }
        if (*p >= '0' && *p <= '9') {  // number (0x..u, 1.0f, ...)
            const char *e = p;
            while (id_char(*e) || *e == '.') e++;
            sp(o, "%.*s", (int)(e - p) - (maxwell_no_int64 && e - p > 2 && e[-1] == 'l' && e[-2] == 'u'), p);  // (3ul: 3u)
            p = e;
            continue;
        }
        if (!id_start(*p)) { sp(o, "%c", *p); p++; continue; }
        const char *e = p;
        while (id_char(*e)) e++;
        int n = (int)(e - p);
        char id[64];
        if (n >= (int)sizeof id || (p > src && p[-1] == '.')) {  // member / swizzle
            sp(o, "%.*s", n, p);
            p = e;
            continue;
        }
        memcpy(id, p, n);
        id[n] = 0;
        p = e;
        if (!strcmp(id, "as_type") && *p == '<') {
            const char *gt = strchr(p, '>');
            if (!gt) { fail(c, "glsl: bad as_type"); return; }
            int tn = (int)(gt - p - 1);
            if (tn == 5 && !strncmp(p + 1, "float", 5)) sp(o, "as_f");
            else if (tn == 4 && !strncmp(p + 1, "uint", 4)) sp(o, "as_u");
            else if (tn == 3 && !strncmp(p + 1, "int", 3)) sp(o, "as_i");
            else if (tn == 5 && !strncmp(p + 1, "half2", 5)) sp(o, "unpack_h2");
            else { fail(c, "glsl: as_type<%.*s>", tn, p + 1); return; }
            p = gt + 1;
            continue;
        }
        if ((!strcmp(id, "in") || !strcmp(id, "out")) && *p == '.') {  // stage I/O struct members
            const char *m = p + 1, *me = m;
            while (id_char(*me)) me++;
            char mem[32];
            snprintf(mem, sizeof mem, "%.*s", (int)(me - m), m);
            if (!strcmp(mem, "pos")) sp(o, c->stage == STAGE_FRAGMENT ? "gl_FragCoord" : "gl_Position");
            else if (!strcmp(mem, "psize")) sp(o, "gl_PointSize");
            else sp(o, "%s", mem);  // a<i> (vertex input), v<i> (varying)
            p = me;
            continue;
        }
        if ((!strcmp(id, "char") || !strcmp(id, "short")) && *p == '(') { sp(o, id[0] == 'c' ? "sx8" : "sx16"); continue; }
        if (!strcmp(id, "tid") || !strcmp(id, "ctaid")) {
            sp(o, c->stage != STAGE_COMPUTE ? "uvec3(0u)" : id[0] == 't' ? "gl_LocalInvocationID" : "gl_WorkGroupID");
            continue;
        }
        if (id[0] == 'r' && n > 1 && n < 6) {  // registers beyond r255 (RZ) come from out-of-range encodings
            bool num = true;
            for (int i = 1; i < n; i++) num = num && id[i] >= '0' && id[i] <= '9';
            if (num && atoi(id + 1) > 255) { fail(c, "register %s out of range", id); return; }
        }
        const char *rep = id;
        for (size_t i = 0; i < sizeof map / sizeof map[0]; i++)
            if (!strcmp(id, map[i][0])) { rep = map[i][1]; break; }
        sp(o, "%s", rep);
    }
}

static const char glsl_prelude[] =
    "#version 460\n"
    "#extension GL_EXT_shader_explicit_arithmetic_types_int64 : require\n"
    "#extension GL_KHR_shader_subgroup_basic : require\n"
    "#extension GL_KHR_shader_subgroup_shuffle : require\n"
    "#extension GL_KHR_shader_subgroup_shuffle_relative : require\n"
    "#extension GL_EXT_texture_shadow_lod : require\n"
    "#define cbr(cb, off) cb[min((off) >> 4, uint(cb.length() - 1))][((off) >> 2) & 3u]\n"
    "uint as_u(float x) { return floatBitsToUint(x); }\n"
    "uint as_u(uint x) { return x; }\n"
    "uint as_u(int x) { return uint(x); }\n"
    "float as_f(uint x) { return uintBitsToFloat(x); }\n"
    "float as_f(int x) { return intBitsToFloat(x); }\n"
    "float as_f(float x) { return x; }\n"
    "int as_i(uint x) { return int(x); }\n"
    "int as_i(float x) { return floatBitsToInt(x); }\n"
    "int sx8(uint v) { return bitfieldExtract(int(v), 0, 8); }\n"
    "int sx8(int v) { return bitfieldExtract(v, 0, 8); }\n"
    "int sx16(uint v) { return bitfieldExtract(int(v), 0, 16); }\n"
    "int sx16(int v) { return bitfieldExtract(v, 0, 16); }\n"
    // MSL semantics: saturate(NaN) = 0, fmin/fmax (here fminnm / fmaxnm) return the non-NaN operand
    "float saturate(float x) { return isnan(x) ? 0.0f : clamp(x, 0.0f, 1.0f); }\n"
    "vec2 saturate(vec2 x) { return vec2(saturate(x.x), saturate(x.y)); }\n"
    "float fminnm(float a, float b) { return isnan(a) ? b : (isnan(b) ? a : min(a, b)); }\n"
    "float fmaxnm(float a, float b) { return isnan(a) ? b : (isnan(b) ? a : max(a, b)); }\n"
    "uint clz32(uint v) { return v == 0u ? 32u : uint(31 - findMSB(v)); }\n"
    "uint popcount(uint v) { return uint(bitCount(v)); }\n"
    "uint mulhi(uint a, uint b) { uint hi, lo; umulExtended(a, b, hi, lo); return hi; }\n"
    "int mulhi(int a, int b) { int hi, lo; imulExtended(a, b, hi, lo); return hi; }\n"
    "uint brev(uint v) { return bitfieldReverse(v); }\n"
    // .FMZ multiplies (DX9 rules): 0 times anything, inf and NaN included, is 0
    "float fmz_mul(float a, float b) { return (a == 0.0f || b == 0.0f) ? 0.0f : a * b; }\n"
    "float fmz_fma(float a, float b, float c) { return (a == 0.0f || b == 0.0f) ? c : fma(a, b, c); }\n"
    "uint bfe_u(uint v, uint ctl) { uint pos = ctl & 0xFFu, len = (ctl >> 8) & 0xFFu; if (len == 0u) return 0u; if (pos >= 32u) return 0u; return bitfieldExtract(v, int(pos), int(min(len, 32u - pos))); }\n"
    "uint bfe_s(uint v, uint ctl) { uint pos = ctl & 0xFFu, len = (ctl >> 8) & 0xFFu; if (len == 0u) return 0u; if (pos >= 32u) return (int(v) < 0) ? 0xFFFFFFFFu : 0u; return uint(bitfieldExtract(int(v), int(pos), int(min(len, 32u - pos)))); }\n"
    "uint bfi(uint ins, uint ctl, uint base) { uint pos = ctl & 0xFFu, len = (ctl >> 8) & 0xFFu; if (len == 0u || pos >= 32u) return base; return bitfieldInsert(base, ins, int(pos), int(min(len, 32u - pos))); }\n"
    "float fswzadd(float a, float b, uint swz, uint lane) { uint m = (swz >> ((lane & 3u) * 2u)) & 3u; float ma = m == 1u ? -1.0f : (m == 3u ? 0.0f : 1.0f); float mb = m == 2u ? -1.0f : 1.0f; return a * ma + b * mb; }\n"
    "uvec2 rsc(uvec2 c, vec4 s) { return (s.x == 1.0f && s.y == 1.0f) ? c : uvec2(floor((vec2(c) + 0.5f) * s.xy)); }\n"
    // half -> float by bits, not unpackHalf2x16: NVIDIA's driver recognises unpacked halves and runs some of the
    // fp32 math after them in native fp16, differently per shader, so a depth pre-pass and its colour pass (EQUAL
    // test) placed wind-animated foliage apart: black slashes / flicker (tools: notes/PLAN.md 2026-10-08)
    "float h2f(uint h) { uint s = (h & 0x8000u) << 16, e = (h >> 10) & 0x1Fu, m = h & 0x3FFu;"
    " if (e == 0u) { float d = float(m) * 5.9604644775390625e-8; return s != 0u ? -d : d; }"
    " if (e == 31u) return uintBitsToFloat(s | 0x7F800000u | (m << 13));"
    " return uintBitsToFloat(s | ((e + 112u) << 23) | (m << 13)); }\n"
    "vec2 unpack_h2(uint v) { return vec2(h2f(v & 0xFFFFu), h2f(v >> 16)); }\n"
    "vec2 hx(uint v, uint swz) { if (swz == 1u) return vec2(uintBitsToFloat(v)); vec2 h = unpack_h2(v); return swz == 2u ? h.xx : (swz == 3u ? h.yy : h); }\n"
    "uint hpack(vec2 r, uint merge, uint old) { if (merge == 1u) return floatBitsToUint(r.x); uint lo = packHalf2x16(vec2(r.x, 0.0f)), hi = packHalf2x16(vec2(r.y, 0.0f)); if (merge == 2u) return (old & 0xFFFF0000u) | lo; if (merge == 3u) return (old & 0xFFFFu) | (hi << 16); return lo | (hi << 16); }\n"
    "uint prmt(uint a, uint b, uint sel) { uint r = 0u; for (uint i = 0u; i < 4u; i++) { uint s = (sel >> (i * 4u)) & 7u; uint bt = s < 4u ? (a >> (s * 8u)) & 0xFFu : (b >> ((s - 4u) * 8u)) & 0xFFu; r |= bt << (i * 8u); } return r; }\n";

// (maxwell_no_int64: after the prelude) SHF, the shifts of a 64-bit pair
static const char glsl_pairs[] =
    "uint shf_r(uint hi, uint lo, uint s) { s &= 31u; return s == 0u ? lo : (lo >> s) | (hi << (32u - s)); }\n"
    "uint shf_l(uint hi, uint lo, uint s) { s &= 31u; return s == 0u ? hi : (hi << s) | (lo >> (32u - s)); }\n";

// (Ctx.flat_stacks) entry i of a stack of 8 in two vectors, chosen by comparison: nothing indexed at run time
static const char glsl_stacks[] =
    "void stk_set(inout uvec4 a, inout uvec4 b, uint i, uint v) { a = mix(a, uvec4(v), equal(uvec4(0u, 1u, 2u, 3u), uvec4(i))); "
    "b = mix(b, uvec4(v), equal(uvec4(4u, 5u, 6u, 7u), uvec4(i))); }\n"
    "uint stk_get(uvec4 a, uvec4 b, uint i) { uvec4 s = (i & 4u) == 0u ? a : b; uvec2 t = (i & 2u) == 0u ? s.xy : s.zw; "
    "return (i & 1u) == 0u ? t.x : t.y; }\n";

static const char *glsl_sampler_type(const ShaderTexture *t) {
    static const char *const names[][2] = {
        {"sampler1D", "sampler1DShadow"}, {"sampler2D", "sampler2DShadow"}, {"sampler3D", "sampler3D"},
        {"samplerCube", "samplerCubeShadow"}, {"sampler2DArray", "sampler2DArrayShadow"},
        {"samplerCubeArray", "samplerCubeArrayShadow"}, {"sampler1DArray", "sampler1DArrayShadow"}};
    int ty = t->type <= TEXTYPE_1D_ARRAY ? t->type : TEXTYPE_2D;
    return names[ty][t->shadow ? 1 : 0];
}

// Declarations + entry point around the (rewritten) body; mirrors the MSL assembly in maxwell_translate.
static ShaderInfo *glsl_finish(Ctx *c, bool any_branch, bool dbg) {
    ShaderInfo *info = c->info;
    const ShaderKey *key = c->key;
    int stage = c->stage;
    Str body = {0};
    glsl_rewrite(c, &body, c->body.buf ? c->body.buf : "");
    if (info->uses_gmem && (info->cbuf_mask & (1u << GMEM_BUFFER_INDEX))) fail(c, "cbuf %d clashes with gmem", GMEM_BUFFER_INDEX);
    if (info->cbuf_mask >> 18) fail(c, "cbuf index out of range");
    for (int i = 0; i < info->ntex; i++)
        if (info->tex[i].shadow && info->tex[i].type == TEXTYPE_3D) fail(c, "3d shadow texture");
    bool lib = key && key->gs_lib;
    if (lib && stage == STAGE_GEOMETRY && (info->ntex || info->nimg || info->uses_gmem || c->uses_rscale || c->gs_writes_layer ||
                                           c->gs_invocations > 1 || c->gs_out_topo == 1 || c->gs_out_topo == 6))
        fail(c, "geometry shader not run by the other stages: textures, global memory, layers, invocations or points / lines");
    if (c->fail) { free(body.buf); free(c->body.buf); free(c); return info; }
    // transform feedback (ShaderKey.xfb): xfb_n (the strip's vertices, OUT's cut resets it) always; the capture for
    // triangle strips, stores into the heap through gmem_
    bool xfb_decl = stage == STAGE_GEOMETRY && key && key->xfb && !lib;
    bool xfb = xfb_decl && c->gs_out_topo != 1 && c->gs_out_topo != 6;
    if (xfb) info->uses_gmem = true, c->uses_gmem_store = true;
    int set = stage == STAGE_FRAGMENT ? 1 : stage == STAGE_GEOMETRY ? 2 : 0;
    int nclip = 0;  // (vertex) gl_ClipDistance's size: up to the last clip distance written
    for (int i = 0; i < 8; i++) if (c->clip_mask & (1u << i)) nclip = i + 1;
    Str s = {0};
    // the layer from a vertex output (ShaderKey.layer_attr): a generic attribute the shader writes
    int layer_out = -1;
    if (stage == STAGE_VERTEX && key && key->layer_attr >= 0x80 && key->layer_attr < 0x280 &&
        (c->out_attr_mask & (1u << ((key->layer_attr - 0x80) >> 4))))
        layer_out = key->layer_attr - 0x80;
    bool tex_arrays = false;  // (bindless texture arrays, indexed per pixel)
    for (int i = 0; i < info->ntex; i++) tex_arrays |= info->tex[i].count > 1;
    bool addressed = info->uses_gmem && maxwell_gmem_address;
    if (layer_out >= 0 || tex_arrays || addressed)  // (#extension before the prelude's functions)
        sp(&s, "#version 460\n%s%s%s%s", layer_out >= 0 ? "#extension GL_ARB_shader_viewport_layer_array : require\n" : "",
           tex_arrays ? "#extension GL_EXT_nonuniform_qualifier : require\n" : "",
           addressed ? "#extension GL_EXT_buffer_reference : require\n#extension GL_EXT_buffer_reference_uvec2 : require\n" : "",
           glsl_prelude + strlen("#version 460\n"));
    else if (!(lib && stage == STAGE_GEOMETRY))  // (gs_lib: inside the host's source, after its prelude)
        sp(&s, "%s", glsl_prelude);
    if (maxwell_no_int64 && !(lib && stage == STAGE_GEOMETRY)) sp(&s, "%s", glsl_pairs);
    if (any_branch && c->flat_stacks && !(lib && stage == STAGE_GEOMETRY)) sp(&s, "%s", glsl_stacks);
    for (int i = 0; i < 18; i++) {
        if (!(info->cbuf_mask & (1u << i))) continue;
        uint32_t n = info->cbuf_size[i] / 16;
        if (c->cbuf_need[i] > n) n = c->cbuf_need[i];
        if ((info->cbuf_dynamic & (1u << i)) && n < 4096) n = 4096;
        if (!n) n = 1;
        const char *cb = lib && stage == STAGE_GEOMETRY ? "gcb" : "cb", *cbt = lib && stage == STAGE_GEOMETRY ? "GCB" : "CB";
        sp(&s, "layout(std140, set = %d, binding = %d) uniform %s%d { uvec4 %s%d[%u]; };\n", set, i, cbt, i, cb, i, n);
    }
    if (addressed) {  // (gbase[i]: a window's first word in the heap, its words, its device address)
        int nw = maxwell_gmem_windows < 1 ? 1 : maxwell_gmem_windows < GMEM_WINDOWS_MAX ? maxwell_gmem_windows : GMEM_WINDOWS_MAX;
        sp(&s, "layout(buffer_reference, std430, buffer_reference_align = 4) %sbuffer GMemRef { uint w; };\n"
               "layout(std140, set = %d, binding = %d) uniform GBase { uvec4 gbase[%d]; };\n"
               "GMemRef gm_at(uvec2 p, uint o) { uint cy; uint lo = uaddCarry(p.x, o << 2, cy); return GMemRef(uvec2(lo, p.y + (o >> 30) + cy)); }\n",
           c->uses_gmem_store ? "" : "readonly ", set, GBASE_BUFFER_INDEX, nw);
        static const struct { const char *head, *op, *tail; } fn[] = {
            {"uint gm_ld(uint g) { uint o;", "return gm_at(gbase[%d].zw, o).w;", " return 0u; }\n"},
            {"void gm_st(uint g, uint v) { uint o;", "{ gm_at(gbase[%d].zw, o).w = v; return; }", " }\n"},
            {"void gm_and(uint g, uint v) { uint o;", "{ atomicAnd(gm_at(gbase[%d].zw, o).w, v); return; }", " }\n"},
            {"void gm_or(uint g, uint v) { uint o;", "{ atomicOr(gm_at(gbase[%d].zw, o).w, v); return; }", " }\n"}};
        for (int f = 0; f < (c->uses_gmem_store ? 4 : 1); f++) {
            sp(&s, "%s", fn[f].head);
            for (int i = 0; i < nw; i++) {
                sp(&s, " o = g - gbase[%d].x; if (o < gbase[%d].y) ", i, i);
                sp(&s, fn[f].op, i);
            }
            sp(&s, "%s", fn[f].tail);
        }
    } else if (info->uses_gmem) {
        sp(&s, "layout(std430, set = %d, binding = %d) %sbuffer GMem { uint w[]; } gmem_;\n", set, GMEM_BUFFER_INDEX,
           c->uses_gmem_store ? "" : "readonly ");
        if (gmem_many()) {  // (the first window holds most of the pools: looked up first)
            int nw = maxwell_gmem_windows < GMEM_WINDOWS_MAX ? maxwell_gmem_windows : GMEM_WINDOWS_MAX;
            for (int i = 1; i < nw; i++)
                sp(&s, "layout(std430, set = %d, binding = %d) %sbuffer GMem%d { uint w[]; } gmem%d_;\n", set, GMEM_LOW_INDEX + i - 1,
                   c->uses_gmem_store ? "" : "readonly ", i, i);
            sp(&s, "layout(std140, set = %d, binding = %d) uniform GBase { uvec4 gbase[%d]; };\n", set, GBASE_BUFFER_INDEX, nw);
            static const struct { const char *head, *op, *tail; } fn[] = {
                {"uint gm_ld(uint g) { uint o;", "return gmem%s_.w[o];", " return 0u; }\n"},
                {"void gm_st(uint g, uint v) { uint o;", "{ gmem%s_.w[o] = v; return; }", " }\n"},
                {"void gm_and(uint g, uint v) { uint o;", "{ atomicAnd(gmem%s_.w[o], v); return; }", " }\n"},
                {"void gm_or(uint g, uint v) { uint o;", "{ atomicOr(gmem%s_.w[o], v); return; }", " }\n"}};
            for (int f = 0; f < (c->uses_gmem_store ? 4 : 1); f++) {
                sp(&s, "%s", fn[f].head);
                for (int i = 0; i < nw; i++) {
                    char num[8] = "";
                    if (i) snprintf(num, sizeof num, "%d", i);
                    sp(&s, " o = g - gbase[%d].x; if (o < gbase[%d].y) ", i, i);
                    sp(&s, fn[f].op, num);
                }
                sp(&s, "%s", fn[f].tail);
            }
        } else if (maxwell_gmem_window)
            sp(&s, "layout(std140, set = %d, binding = %d) uniform GBase { uvec4 gbase; };\n", set, GBASE_BUFFER_INDEX);
    }
    if (info->uses_gmem_map) {  // (compute) the dispatch's storage buffers, device-local: gmap[i] = heap offset, size, word
        sp(&s, "layout(std140, set = %d, binding = %d) uniform GMap { uvec4 gmap[%d]; };\n", set, GMAP_BUFFER_INDEX, GMAP_MAX + 1);
        sp(&s, "layout(std430, set = %d, binding = %d) %sbuffer GFast { uint w[]; } gfast_;\n", set, GFAST_BUFFER_INDEX,
           c->uses_gmem_store ? "" : "readonly ");
        sp(&s, "uint gfind(uint g) { uint n = gmap[%d].x; for (uint i = 0u; i < n; i++) { uint o = g - gmap[i].x; "
               "if (g >= gmap[i].x && o < gmap[i].y) return gmap[i].z + (o >> 2); } return 0xFFFFFFFFu; }\n", GMAP_MAX);
    }
    // (the edge stretch reads rscale[0] in the vertex epilogue: x_mode bits 1 to 3)
    if (c->uses_rscale || (stage == STAGE_VERTEX && key && (key->x_mode & 14))) {
        sp(&s, "layout(std140, set = %d, binding = 18) uniform RScale { vec4 rscale[%d]; };\n", set,
           key && (key->x_mode & 1) ? 66 : 65);  // ([65]: mirror mode's render target width)
        info->uses_rscale = true;
    }
    for (int i = 0; i < info->nimg; i++) {
        static const char *const names[] = {[TEXTYPE_1D] = "image1D", [TEXTYPE_1D_ARRAY] = "image1DArray", [TEXTYPE_2D] = "image2D",
                                            [TEXTYPE_2D_ARRAY] = "image2DArray", [TEXTYPE_3D] = "image3D"};
        sp(&s, "layout(set = %d, binding = %d) writeonly uniform %s img%d;\n", set, IMAGE_BINDING + i, names[info->img[i].type], i);
    }
    for (int i = 0; i < 256; i++)  // (the texture arrays' indices: read in tsize<i> too)
        if (c->hix_used[i]) sp(&s, "uint hix%d = 0u;\n", i);
    for (int i = 0; i < info->ntex; i++) {
        ShaderTexture *t = &info->tex[i];
        if (t->count > 1)  // (t<i> names the element hix<r> picks, the last for any past them)
            sp(&s, "layout(set = %d, binding = %d) uniform %s ta%d[%u];\n#define t%d ta%d[nonuniformEXT(min(hix%d, %uu))]\n",
               set, 32 + i, glsl_sampler_type(t), i, t->count, i, i, c->tex_hix[i], t->count - 1);
        else
            sp(&s, "layout(set = %d, binding = %d) uniform %s t%d;\n", set, 32 + i, glsl_sampler_type(t), i);
        // size of level l as (width, height, depth or layers)
        switch (t->type) {
        case TEXTYPE_1D: sp(&s, "ivec3 tsize%d(int l) { return ivec3(textureSize(t%d, l), 1, 1); }\n", i, i); break;
        case TEXTYPE_1D_ARRAY: sp(&s, "ivec3 tsize%d(int l) { ivec2 s = textureSize(t%d, l); return ivec3(s.x, 1, s.y); }\n", i, i); break;
        case TEXTYPE_3D: case TEXTYPE_2D_ARRAY: case TEXTYPE_CUBE_ARRAY:
            sp(&s, "ivec3 tsize%d(int l) { return textureSize(t%d, l); }\n", i, i); break;
        default: sp(&s, "ivec3 tsize%d(int l) { return ivec3(textureSize(t%d, l), 1); }\n", i, i);
        }
    }
    if (stage == STAGE_VERTEX) {
        for (int i = 0; i < 32; i++) {
            if (!(c->in_attr_mask & (1u << i))) continue;
            int kind = key ? key->attr_kind[i] : 0;
            sp(&s, "layout(location = %d) in %s a%d;\n", i, kind == 1 ? "ivec4" : kind == 2 ? "uvec4" : "vec4", i);
        }
        // depth pre-pass + EQUAL test needs identical positions from different shaders: invariant, and precise so no
        // compiler fuses or reorders the math feeding it (MSL gets this from preserveInvariance; without it foliage
        // drawn twice flickered black)
        sp(&s, "invariant gl_Position;\nprecise gl_Position;\n");
        if (nclip) sp(&s, "out float gl_ClipDistance[%d];\n", nclip);
        for (int i = 0; i < 32; i++) {
            if (!(c->out_attr_mask & (1u << i))) continue;
            if (lib) sp(&s, "vec4 v%d = vec4(0, 0, 0, 1);\n", i);  // (the geometry shader's input: it has the outputs)
            else sp(&s, "layout(location = %d) out vec4 v%d;\n", i, i);
        }
    } else if (stage == STAGE_FRAGMENT) {
        for (int i = 0; i < 32; i++) {
            if (!(c->in_attr_mask & (1u << i))) continue;
            const char *interp = (c->flat_mask & (1u << i)) ? "flat " : (c->noperspective_mask & (1u << i)) ? "noperspective " : "";
            sp(&s, "layout(location = %d) %sin vec4 v%d;\n", i, interp, i);
        }
        for (int rt = 0; rt < 8; rt++) {
            if (rt == 1 && key && key->rt_kind[1] == RT_KIND_DUAL) {  // (written even when the shader doesn't: 0)
                sp(&s, "layout(location = 0, index = 1) out vec4 c1;\n");
                continue;
            }
            if (!((c->omap_target >> (rt * 4)) & 0xF)) continue;
            int kind = key ? key->rt_kind[rt] : 0;
            // (the two outputs of target 0: Adreno's compiler takes them for a conflict unless both give their index)
            const char *index = rt == 0 && maxwell_flat_stacks && key && key->rt_kind[1] == RT_KIND_DUAL ? ", index = 0" : "";
            sp(&s, "layout(location = %d%s) out %s c%d;\n", rt, index, kind == 1 ? "ivec4" : kind == 2 ? "uvec4" : "vec4", rt);
        }
        if (c->omap_depth) info->writes_depth = true;
    } else if (stage == STAGE_GEOMETRY) {
        // ALD reads vin<i>[vertex] / gl_in[vertex]; AST writes gs_pos / gs_v<i> / gs_layer, which OUT's gs_emit()
        // copies to the outputs (GLSL leaves outputs undefined after EmitVertex), with the clip space epilogue the
        // vertex shader skipped (ShaderKey.gs_follows)
        static const char *const ins[] = {"points", "lines", "triangles", "lines_adjacency", "triangles_adjacency"};
        const char *outp = c->gs_out_topo == 1 ? "points" : c->gs_out_topo == 6 ? "line_strip" : "triangle_strip";
        if (lib) goto gs_outputs;  // (the host has the input vertices and emits)
        sp(&s, "layout(%s", ins[key && key->gs_in <= 4 ? key->gs_in : 2]);
        if (c->gs_invocations > 1) sp(&s, ", invocations = %u", c->gs_invocations);
        sp(&s, ") in;\nlayout(%s, max_vertices = %u) out;\n", outp, c->gs_max_verts ? c->gs_max_verts : 1);
        for (int i = 0; i < 32; i++)
            if (c->in_attr_mask & (1u << i)) sp(&s, "layout(location = %d) in vec4 vin%d[];\n", i, i);
        for (int i = 0; i < 32; i++)
            if (c->out_attr_mask & (1u << i)) sp(&s, "layout(location = %d) out vec4 v%d;\n", i, i);
    gs_outputs:
        sp(&s, "vec4 gs_pos = vec4(0, 0, 0, 1);\n");
        for (int i = 0; i < 32; i++)
            if (c->out_attr_mask & (1u << i)) sp(&s, "vec4 gs_v%d = vec4(0, 0, 0, 1);\n", i);
        if (c->gs_writes_layer) sp(&s, "int gs_layer = 0;\n");
        if (lib) goto gs_done;
        if (xfb_decl) sp(&s, "uint xfb_n = 0u;\n");
        if (xfb) {  // each triangle of the strip: a slot from XfbCount, its three vertices' words (XfbMap) into the buffer
            sp(&s, "layout(std430, set = %d, binding = %d) buffer XfbCount { uint prims; uint written; uint bytes; } xfb_;\n",
               set, XFB_BUFFER_INDEX);
            sp(&s, "layout(std140, set = %d, binding = %d) uniform XfbMap { uvec4 xfb_hdr; uvec4 xfb_map[%d]; };\n", set,
               XFB_MAP_INDEX, XFB_WORDS / 4);
            sp(&s, "uint xfb_rec[2][%d];\nvec4 xfb_vec(uint a) {\n  if (a == 0x1cu) return gs_pos;\n", XFB_WORDS);
            for (int i = 0; i < 32; i++)
                if (c->out_attr_mask & (1u << i)) sp(&s, "  if (a == %uu) return gs_v%d;\n", 0x20 + i, i);
            sp(&s, "  return vec4(0);\n}\n");
            sp(&s, "void xfb_emit() {\n  uint cur[%d];\n  uint nw = min(xfb_hdr.y, %du);\n", XFB_WORDS, XFB_WORDS);
            sp(&s, "  for (uint k = 0u; k < nw; k++) { uint m = xfb_map[k >> 2u][k & 3u];"
                   " cur[k] = m == 0xFFFFFFFFu ? 0u : floatBitsToUint(xfb_vec(m >> 2u)[m & 3u]); }\n");
            sp(&s, "  if (xfb_n >= 2u) {\n    uint idx = atomicAdd(xfb_.prims, 1u);\n    if (idx < xfb_hdr.z) {\n"
                   "      atomicAdd(xfb_.written, 1u);\n      atomicAdd(xfb_.bytes, 12u * nw);\n"
                   "      uint at = xfb_hdr.x + idx * 3u * nw;\n"
                   "      bool odd = ((xfb_n - 2u) & 1u) != 0u;  // (strip order: (n-2, n-1, n), odd ones (n-1, n-2, n))\n"
                   "      for (uint k = 0u; k < nw; k++) {\n");
            sp(&s, gmem_many() ? "        gm_st(at + k, odd ? xfb_rec[1][k] : xfb_rec[0][k]);\n"  // (hdr.x: words of the heap)
                                 "        gm_st(at + nw + k, odd ? xfb_rec[0][k] : xfb_rec[1][k]);\n"
                                 "        gm_st(at + 2u * nw + k, cur[k]);\n      }\n    }\n  }\n"
                               : "        gmem_.w[at + k] = odd ? xfb_rec[1][k] : xfb_rec[0][k];\n"
                                 "        gmem_.w[at + nw + k] = odd ? xfb_rec[0][k] : xfb_rec[1][k];\n"
                                 "        gmem_.w[at + 2u * nw + k] = cur[k];\n      }\n    }\n  }\n");
            sp(&s, "  for (uint k = 0u; k < nw; k++) { xfb_rec[0][k] = xfb_rec[1][k]; xfb_rec[1][k] = cur[k]; }\n"
                   "  xfb_n++;\n}\n");
        }
        sp(&s, "void gs_emit() {\n");
        if (xfb) sp(&s, "  xfb_emit();\n");
        sp(&s, "  gl_Position = gs_pos;\n");
        if (key && key->flip_y) sp(&s, "  gl_Position.y = -gl_Position.y;\n");
        if (key && (key->x_mode & 1)) sp(&s, "  gl_Position.x = -gl_Position.x;\n");
        if (key && key->depth_minus_one) sp(&s, "  gl_Position.z = (gl_Position.z + gl_Position.w) * 0.5f;\n");
        for (int i = 0; i < 32; i++)
            if (c->out_attr_mask & (1u << i)) sp(&s, "  v%d = gs_v%d;\n", i, i);
        if (c->gs_writes_layer) sp(&s, "  gl_Layer = gs_layer;\n");
        sp(&s, "  EmitVertex();\n}\n");
    gs_done:;
    } else {
        sp(&s, "layout(local_size_x_id = 0, local_size_y_id = 1, local_size_z_id = 2) in;\n");
    }
    sp(&s, "void %s() {\n", !lib ? "main" : stage == STAGE_GEOMETRY ? "gs_main" : "vs_main");
    if (stage == STAGE_VERTEX) {
        sp(&s, "  gl_Position = vec4(0, 0, 0, 1);\n");
        for (int i = 0; i < 32; i++)
            if (c->out_attr_mask & (1u << i)) sp(&s, "  v%d = vec4(0, 0, 0, 1);\n", i);
        if (info->writes_point_size) sp(&s, "  gl_PointSize = 0.0f;\n");
        for (int i = 0; i < nclip; i++) sp(&s, "  gl_ClipDistance[%d] = 0.0f;\n", i);  // (one a path skips: kept)
    }
    for (int i = 0; i < 256; i++)
        if (c->reg_used[i]) sp(&s, "  uint r%d = 0u;\n", i);
    for (int i = 0; i < 7; i++)
        if (c->pred_used[i]) sp(&s, "  bool p%d = false;\n", i);
    if (c->uses_cc) sp(&s, "  uint cc = 0u; bool ccz = false, ccs = false;\n");
    if (c->uses_local) sp(&s, "  uint lmem[%d]; for (int li_ = 0; li_ < %d; li_++) lmem[li_] = 0u;\n", LMEM_WORDS, LMEM_WORDS);
    if (dbg) sp(&s, maxwell_dbg_pc == 0xffffffffu ? "  float dbgv = 1.0f;\n" : "  float dbgv = -1.0f;\n");
    if (any_branch && c->flat_stacks)
        sp(&s, "  uint pc = 8u; uint ssy_n = 0u, pbk_n = 0u, pcnt_n = 0u; uvec4 ssy_a, ssy_b, pbk_a, pbk_b, pcnt_a, pcnt_b;\n");
    if (any_branch) {
        if (!c->flat_stacks) sp(&s, "  uint pc = 8u; uint ssy[16]; uint ssy_n = 0u; uint pbk[16]; uint pbk_n = 0u; uint pcnt[16]; uint pcnt_n = 0u;\n");
        sp(&s, "  bool exit_now = false;\n");
        sp(&s, "  for (uint guard = 0u; guard < 100000u; guard++) {\n  switch (pc) {\n");
        sp(&s, "%s", body.buf ? body.buf : "");
        sp(&s, "    exit_now = true; break;\n  default: exit_now = true; break;\n  }\n  if (exit_now) break;\n  }\n");
    } else {
        sp(&s, "  do {\n%s  } while (false);\n", body.buf ? body.buf : "");
    }
    free(body.buf);
    if (stage == STAGE_VERTEX && !(key && key->gs_follows)) {  // (before a geometry shader: it does this)
        if (key && (key->x_mode & 2))  // ultrawide edge stretch (shader.h ShaderKey.x_mode)
            sp(&s, "  { float ew_ = gl_Position.w, ex_ = ew_ != 0.0 ? gl_Position.x / ew_ : 0.0;\n"
                   "    gl_Position.x = abs(ex_) > 0.995 ? sign(ex_) * abs(ew_) : gl_Position.x / rscale[0].x; }\n");
        if (key && (key->x_mode & 4))  // ... up and down, in a window taller than 16:9
            sp(&s, "  { float ew_ = gl_Position.w, ey_ = ew_ != 0.0 ? gl_Position.y / ew_ : 0.0;\n"
                   "    gl_Position.y = abs(ey_) > 0.995 ? sign(ey_) * abs(ew_) : gl_Position.y / rscale[0].y; }\n");
        if (key && (key->x_mode & 8))  // ... and the spread there
            sp(&s, "  { float ew_ = gl_Position.w, ey_ = ew_ != 0.0 ? gl_Position.y / ew_ : 0.0;\n"
                   "    gl_Position.y = (gl_Position.y + (rscale[0].y - 1.0) * clamp(ey_ / 0.33, -1.0, 1.0) * ew_) / rscale[0].y; }\n");
        if (key && key->flip_y) sp(&s, "  gl_Position.y = -gl_Position.y;\n");
        if (key && (key->x_mode & 1)) sp(&s, "  gl_Position.x = -gl_Position.x;\n");
        if (key && key->depth_minus_one) sp(&s, "  gl_Position.z = (gl_Position.z + gl_Position.w) * 0.5f;\n");
        if (layer_out >= 0) sp(&s, "  gl_Layer = int(v%d[%d]);\n", layer_out >> 4, (layer_out >> 2) & 3);
    } else if (stage == STAGE_FRAGMENT) {
        int r = 0;
        if (key && key->rt_kind[1] == RT_KIND_DUAL && !((c->omap_target >> 4) & 0xF)) sp(&s, "  c1 = vec4(0.0f);\n");
        for (int rt = 0; rt < 8; rt++) {
            uint32_t m = (c->omap_target >> (rt * 4)) & 0xF;
            if (!m) continue;
            int kind = key && key->rt_kind[rt] != RT_KIND_DUAL ? key->rt_kind[rt] : 0;
            const char *cv = kind == 1 ? "int" : kind == 2 ? "uint" : "";
            for (int comp = 0; comp < 4; comp++) {
                if (!(m & (1u << comp))) continue;
                if (dbg) {
                    if (comp == 3) sp(&s, "  c%d[%d] = %s(1.0f);\n", rt, comp, cv);
                    else sp(&s, "  c%d[%d] = %s(dbgv);\n", rt, comp, cv);
                } else if (r < 256 && c->reg_used[r]) {
                    if (kind == 0) sp(&s, "  c%d[%d] = as_f(r%d);\n", rt, comp, r);
                    else sp(&s, "  c%d[%d] = %s(r%d);\n", rt, comp, cv, r);
                } else {
                    sp(&s, "  c%d[%d] = 0;\n", rt, comp);
                }
                r++;
            }
        }
        static int scrub = -1;  // (debug) LARECOMP_NAN_SCRUB: NaN / inf colour outputs written as 0
        if (scrub < 0) scrub = getenv("LARECOMP_NAN_SCRUB") != NULL;
        for (int rt = 0; scrub && rt < 8; rt++)
            if (((c->omap_target >> (rt * 4)) & 0xF) && !(key && key->rt_kind[rt]))
                sp(&s, "  c%d = mix(c%d, vec4(0.0f), isnan(c%d)); c%d = mix(c%d, vec4(0.0f), isinf(c%d));\n", rt, rt, rt, rt, rt, rt);
        if (c->omap_depth) {
            if (c->reg_used[r + 1]) sp(&s, "  gl_FragDepth = as_f(r%d);\n", r + 1);
            else sp(&s, "  gl_FragDepth = gl_FragCoord.z;\n");
        }
    }
    sp(&s, "}\n");
    info->msl = s.buf;
    info->attr_mask = c->in_attr_mask;
    info->out_mask = stage == STAGE_FRAGMENT ? c->omap_target : c->out_attr_mask;
    info->gs_emits = c->gs_emits;
    free(c->body.buf);
    free(c);
    return info;
}

// The end of the instructions: the last EXIT followed by self-branch padding, or max_size. Returns the instruction
// count; *read: the words the scan read to find it (through the word that stopped it).
static size_t code_end(const uint8_t *blob, size_t max_size, int stage, size_t *read) {
    const uint8_t *code = stage == STAGE_COMPUTE ? blob : blob + 0x80;  // (compute: no NVN header, no SPH)
    size_t n = (max_size - (code - blob)) / 8;
    if (n > 65536) n = 65536;
    size_t end = 0, i = 0;
    for (; i < n; i++) {
        uint64_t w = ((const uint64_t *)code)[i];
        if (i % 4 == 0) continue;
        if ((w & 0xfff0000000000000ull) == 0xe240000000000000ull && sbits(w, 20, 24) == -8 && end) break;  // bra self
        if (w == 0 && i > 4) break;
        end = i + 1;
    }
    *read = i < n ? i + 1 : n;
    return end;
}

// BRX jump tables (issue #61). A BRX jumps to a register, so any instruction might be its target: the translation labels
// every one a case of the switch (pc) then - correct, but the Character Gallery's lighting shaders (~1700 instructions)
// became 1700-way switches in a loop, and drivers took 15-35 s to build each pipeline with one (a first visit sat dark;
// labels at the real targets only: 0.4 s). Those BRX are a GLSL switch as NVIDIA's compiler makes it, a table of the
// cases' addresses in the compiler's constants (c1, which NVN keeps after the code: ShaderKey.cb1_at):
//     IMNMX.U32 Rx, Ra, K          the case clamped to 0..K
//     SHL       Ry, Rx, 0x2
//     LDC       Ry, c[0x1][Ry+off]
//     BRX       Ry - imm
// With exactly that chain - none of it predicated, nothing in between that may write the registers it hands on, no
// branch or branch target inside it - the cases are the table's K + 1 entries, and only they are labeled.
typedef struct { size_t at, from; uint32_t off, count; } BrxSite;  // the BRX, its IMNMX; the table: c1 + off, count words

// whether an instruction might write register r: its destination field (bits 0-7) - with the three after it for the
// memory, texture and other 0x8...-0xf... ops (vector results: TEX, LD.128, ALD), as many as an LDC loads, two for the
// doubles and conversions (64-bit results) - and the second destination of TEXS / TLDS / TLD4S (bits 28-35) and the one
// after. Stores and predicate sets read as writes too: only ever too cautious.
static bool may_write(uint64_t w, int r) {
    int d = (int)bits(w, 0, 8), n = 1, top = (int)(w >> 48);
    if ((top & 0xfff8) == 0xef90) n = bits(w, 48, 3) == 5 ? 2 : bits(w, 48, 3) == 6 ? 4 : 1;  // LDC
    else if (top >= 0x8000) n = 4;
    else {
        static const uint16_t wide[] = {0x5c70, 0x4c70, 0x3870, 0x5c80, 0x4c80, 0x3880, 0x5c50, 0x4c50, 0x3850, 0x5ca8, 0x4ca8,
                                        0x38a8, 0x5cb0, 0x4cb0, 0x38b0, 0x5cb8, 0x4cb8, 0x38b8, 0x5ce0, 0x4ce0, 0x38e0};
        for (size_t i = 0; i < sizeof wide / sizeof wide[0]; i++)  // DADD DMUL DMNMX F2F F2I I2F I2I (DFMA: below)
            if ((top & (wide[i] >> 8 == 0x38 ? 0xfef8 : 0xfff8)) == wide[i]) n = 2;
        if ((top & 0xfff0) == 0x5b70 || (top & 0xfff0) == 0x4b70 || (top & 0xfef0) == 0x3670 || (top & 0xfff0) == 0x5370) n = 2;
    }
    if (d != RZ && r >= d && r < d + n) return true;
    int d2 = (int)bits(w, 28, 8);
    return (top >> 12) == 0xd && d2 != RZ && r >= d2 && r < d2 + 2;
}

static bool unpredicated(uint64_t w) { return bits(w, 16, 3) == 7 && !bits(w, 19, 1); }

// the instruction before `at` that last might write r - 0 when a branch (or any flow instruction), a branch target
// (label, when given) or 64 instructions come first
static size_t last_writer(const uint64_t *code, const uint8_t *label, size_t at, int r) {
    if (label && label[at]) return 0;
    for (size_t j = at - 1, n = 0; j >= 1 && n < 64; j--) {
        if (j % 4 == 0) continue;
        n++;
        uint64_t w = code[j];
        if ((w >> 56) == 0xe2 || (w >> 56) == 0xe3) return 0;  // (BRA, BRX, CAL, RET, SYNC, BRK, EXIT, KIL, ...)
        if (may_write(w, r)) return j;
        if (label && label[j]) return 0;
    }
    return 0;
}

// the code's BRX, each with its table: their number, or -1 if one isn't the chain above (or more than max)
static int brx_sites(const uint64_t *code, size_t end, const uint8_t *label, BrxSite *s, int max) {
    int n = 0;
    for (size_t i = 1; i < end; i++) {
        if (i % 4 == 0) continue;
        uint64_t w = code[i];
        if ((w & 0xfff0000000000000ull) != 0xe250000000000000ull) continue;
        if (n == max || bits(w, 5, 1)) return -1;
        size_t ld = last_writer(code, label, i, (int)bits(w, 8, 8)), sh = 0, mn = 0;
        uint64_t l = ld ? code[ld] : 0, h = 0, m = 0;
        if (!ld || (l & 0xfff8000000000000ull) != 0xef90000000000000ull || !unpredicated(l) || bits(l, 36, 5) != 1 ||
            bits(l, 48, 3) != 4 || bits(l, 44, 2) || bits(l, 0, 8) != bits(w, 8, 8) || bits(l, 8, 8) == RZ ||
            bits(l, 20, 16) >= 0x8000)
            return -1;
        sh = last_writer(code, label, ld, (int)bits(l, 8, 8));
        h = sh ? code[sh] : 0;
        if (!sh || (h & 0xfef8000000000000ull) != 0x3848000000000000ull || !unpredicated(h) || bits(h, 56, 1) ||
            bits(h, 20, 19) != 2 || bits(h, 43, 1) || bits(h, 0, 8) != bits(l, 8, 8) || bits(h, 8, 8) == RZ)
            return -1;
        mn = last_writer(code, label, sh, (int)bits(h, 8, 8));
        m = mn ? code[mn] : 0;
        if (!mn || (m & 0xfef8000000000000ull) != 0x3820000000000000ull || !unpredicated(m) || bits(m, 56, 1) ||
            bits(m, 48, 1) || bits(m, 39, 3) != 7 || bits(m, 42, 1) || bits(m, 43, 2) || bits(m, 0, 8) != bits(h, 8, 8) ||
            bits(m, 20, 19) > 255)
            return -1;
        s[n++] = (BrxSite){i, mn, (uint32_t)bits(l, 20, 16), (uint32_t)bits(m, 20, 19) + 1};
    }
    return n;
}

uint32_t maxwell_jump_tables(const uint8_t *blob, size_t max_size, int stage) {
    size_t at = stage == STAGE_COMPUTE ? 0 : 0x80, read;
    if (max_size <= at) return 0;
    size_t end = code_end(blob, max_size, stage, &read);
    BrxSite s[64];
    int n = brx_sites((const uint64_t *)(blob + at), end, NULL, s, 64);
    uint32_t ext = 0;
    for (int i = 0; i < n; i++)
        if (s[i].off + 4 * s[i].count > ext) ext = s[i].off + 4 * s[i].count;
    return ext;
}

// the BRX's targets from their tables in c1, labeled: false (nothing labeled) when a BRX isn't the chain, an entry is no
// instruction of the code, or a target lands inside a chain
static bool brx_label(const uint64_t *code, size_t end, uint8_t *label, const uint8_t *c1) {
    BrxSite s[64];
    int n = brx_sites(code, end, label, s, 64);
    if (n <= 0) return false;
    uint8_t *t = calloc(end, 1);
    bool ok = true;
    for (int i = 0; i < n && ok; i++) {
        for (uint32_t k = 0; k < s[i].count && ok; k++) {
            uint32_t e;
            memcpy(&e, c1 + s[i].off + 4 * k, 4);
            uint32_t to = (uint32_t)(s[i].at * 8 + 8) + e + (uint32_t)sbits(code[s[i].at], 20, 24);  // (as the BRX does it)
            if (((to >> 3) & 3u) == 0u) to += 8u;
            ok = to % 8 == 0 && to / 8 >= 1 && to / 8 < end;
            if (ok) t[to / 8] = 1;
        }
    }
    for (int i = 0; i < n && ok; i++)
        for (size_t j = s[i].from + 1; j <= s[i].at && ok; j++) ok = !t[j];
    if (ok)
        for (size_t j = 0; j < end; j++) label[j] |= t[j];
    free(t);
    return ok;
}

// where the instructions end: the constants (c1) when the key says where they are, else max_size - the same either
// way (exec.c translates with the constants' offset as max_size, a recorded program with its recorded size)
static size_t code_limit(size_t max_size, const ShaderKey *key) {
    size_t c1 = key && key->cb1_at ? (size_t)key->cb1_at * 256 : 0;
    return c1 && c1 < max_size ? c1 : max_size;
}

size_t maxwell_code_size(const uint8_t *blob, size_t max_size, int stage, const ShaderKey *key) {
    size_t at = stage == STAGE_COMPUTE ? 0 : 0x80, read;
    max_size = code_limit(max_size, key);
    if (max_size <= at) return 0;
    code_end(blob, max_size, stage, &read);
    size_t n = at + read * 8;
    uint32_t ext = key && key->cb1_at ? maxwell_jump_tables(blob, max_size, stage) : 0;
    if (ext && (size_t)key->cb1_at * 256 + ext > n) n = (size_t)key->cb1_at * 256 + ext;  // (the tables, after the code)
    return n;
}

ShaderInfo *maxwell_translate(const uint8_t *blob, size_t max_size, int stage, const ShaderKey *key) {
    ShaderInfo *info = calloc(1, sizeof *info);
    info->stage = stage;
    Ctx *c = calloc(1, sizeof *c);
    c->info = info;
    c->key = key;
    c->stage = stage;
    c->ipa_mode = -1;
    c->glsl = key && key->glsl;
    const uint8_t *sph = blob + 0x30;
    const uint8_t *code = blob + 0x80;
    // compute programs have neither the 0x30-byte NVN header nor an SPH: code starts at the blob
    if (stage == STAGE_COMPUTE) code = blob;
    if (stage == STAGE_FRAGMENT) {
        c->omap_target = *(const uint32_t *)(sph + 0x48);
        c->omap_depth = (*(const uint32_t *)(sph + 0x4C) >> 1) & 1;
        // ImapGenericVector (SPH 0x18 + attribute, 2 bits a component: 0 unused, 1 constant, 2 perspective, 3 screen
        // linear). A screen-linear input is interpolated without perspective, and IPA's "pass" gives it as it is
        // (not attr/w). Glass that passes its screen position that way, already divided by w in the vertex shader, was
        // divided by w again when read as perspective - every pixel of it looked up one spot near the middle of the
        // screen's copy; drop shadows finding their screen position the same way were missing (another NVN game).
        for (int a = 0; a < 32; a++) {
            uint8_t m = sph[0x18 + a];
            int lin = 0, persp = 0;
            for (int k = 0; k < 4; k++) { int v = (m >> (2 * k)) & 3; lin += v == 3; persp += v == 2; }
            static int off = -1;  // (test) LARECOMP_NO_SCREEN_LINEAR=1: every input perspective, as before
            if (off < 0) off = getenv("LARECOMP_NO_SCREEN_LINEAR") != NULL;
            if (lin && !persp && !off) c->noperspective_mask |= 1u << a;
            // (a vec4 mixing the two can't be declared both ways: it stays perspective)
        }
    }
    if (stage == STAGE_GEOMETRY) {  // SPH words 2-4: invocations, output topology, max output vertices
        static const int nverts[] = {1, 2, 3, 4, 6};
        c->gs_nverts = nverts[key && key->gs_in <= 4 ? key->gs_in : 2];
        c->gs_invocations = (*(const uint32_t *)(sph + 8) >> 24) & 0xFF;
        c->gs_out_topo = (*(const uint32_t *)(sph + 12) >> 24) & 0xF;
        c->gs_max_verts = *(const uint32_t *)(sph + 16) & 0xFFF;
        if (!c->glsl) fail(c, "geometry shader: GLSL only");
    }
    size_t read;
    size_t end = code_end(blob, code_limit(max_size, key), stage, &read);
    (void)read;
    // collect branch targets (labels)
    uint8_t *label = calloc(end + 4, 1);
    label[1] = 1;
    int npush[3] = {0};  // (SSY, PBK, PCNT)
    bool any_branch = false, flow_seen = false;  // (and the geometry shader's emits: all unconditional, before any flow?)
    bool brx = false;
    for (size_t i = 0; i < end; i++) {
        if (i % 4 == 0) continue;
        uint64_t w = ((const uint64_t *)code)[i];
        uint32_t pc = (uint32_t)(i * 8);
        bool is_flow = (w & 0xfff0000000000020ull) == 0xe240000000000000ull ||
                       (w & 0xfff0000000000020ull) == 0xe290000000000000ull ||
                       (w & 0xfff0000000000020ull) == 0xe2a0000000000000ull ||
                       (w & 0xfff0000000000020ull) == 0xe2b0000000000000ull;
        if (is_flow) {
            int64_t t = norm_target((int64_t)pc + 8 + sbits(w, 20, 24));
            if (t >= 0 && (size_t)(t / 8) < end) label[t / 8] = 1;
            any_branch = true;
            int k = (int)((w >> 52) & 0xF) - 9;
            if (k >= 0 && k < 3) npush[k]++;
        }
        if ((w & 0xfff0000000000000ull) == 0xe250000000000000ull) any_branch = brx = true;  // (its targets: below)
        if ((w & 0xfff8000000000000ull) == 0xf0f8000000000000ull || (w & 0xfff0000000000000ull) == 0xe340000000000000ull ||
            (w & 0xfff0000000000000ull) == 0xe350000000000000ull)
            any_branch = true;
        bool out = (w & 0xfff8000000000000ull) == 0xfbe0000000000000ull || (w & 0xfef8000000000000ull) == 0xf6e0000000000000ull ||
                   (w & 0xfff8000000000000ull) == 0xebe0000000000000ull;
        if (out && ((w >> 39) & 1) && c->gs_emits >= 0)  // (an emit after a branch / exit, or predicated: how many run?)
            c->gs_emits = flow_seen || ((w >> 16) & 0xF) != 7 ? -1 : c->gs_emits + 1;
        if (any_branch || (w & 0xfff0000000000000ull) == 0xe300000000000000ull) flow_seen = true;  // (EXIT)
        (void)is_branch_target_op;
    }
    // BRX: the cases of its jump table (with the constants: key->cb1_at), or any instruction
    if (brx && !(key && key->cb1_at && brx_label((const uint64_t *)code, end, label, blob + (size_t)key->cb1_at * 256)))
        memset(label, 1, end);
    // translate
    bool dbg = maxwell_dbg_code && blob == maxwell_dbg_code && stage == STAGE_FRAGMENT;
    static int annotate = -1;
    if (annotate < 0) annotate = getenv("LARECOMP_SAVE_MSL") != NULL;
    c->branchy = any_branch;
    c->flat_stacks = c->glsl && maxwell_flat_stacks && npush[0] <= 8 && npush[1] <= 8 && npush[2] <= 8;
    for (size_t i = 0; i < end && !c->fail; i++) {
        if (i % 4 == 0) continue;
        uint32_t pc = (uint32_t)(i * 8);
        if (any_branch && label[i]) sp(&c->body, "  case %uu:\n", pc);
        if (annotate) sp(&c->body, "    // pc %x: %016llx\n", pc, (unsigned long long)((const uint64_t *)code)[i]);
        emit_insn(c, ((const uint64_t *)code)[i], pc);
        if (dbg && pc == maxwell_dbg_pc) {
            int rr = maxwell_dbg_reg % 1000, half = maxwell_dbg_reg / 1000;  // +1000: low f16, +2000: high f16
            c->reg_used[rr] = 1;
            if (half) sp(&c->body, c->glsl ? "    dbgv = unpackHalf2x16(r%d)[%d];\n" : "    dbgv = float(as_type<half2>(r%d)[%d]);\n", rr, half - 1);
            else sp(&c->body, "    dbgv = as_type<float>(r%d);\n", rr);
        }
        info->num_insts++;
    }
    free(label);
    if (c->fail) { free(c->body.buf); free(c); return info; }
    if (c->glsl) return glsl_finish(c, any_branch, dbg);

    // ---------------------------------------------------------- MSL source
    Str s = {0};
    sp(&s, "#include <metal_stdlib>\nusing namespace metal;\n");
    sp(&s, "static inline uint cbr(constant uint4 *cb, uint off) { return cb[off >> 4][(off >> 2) & 3]; }\n");
    sp(&s, "static inline uint brev(uint v) { return reverse_bits(v); }\n");
    sp(&s, "static inline float fmz_mul(float a, float b) { return (a == 0.0f || b == 0.0f) ? 0.0f : a * b; }\n");
    sp(&s, "static inline float fmz_fma(float a, float b, float c) { return (a == 0.0f || b == 0.0f) ? c : fma(a, b, c); }\n");
    sp(&s, "static inline uint bfe_u(uint v, uint ctl) { uint pos = ctl & 0xFFu, len = (ctl >> 8) & 0xFFu; if (len == 0u) return 0u; if (pos >= 32u) return 0u; return extract_bits(v, pos, min(len, 32u - pos)); }\n");
    sp(&s, "static inline uint bfe_s(uint v, uint ctl) { uint pos = ctl & 0xFFu, len = (ctl >> 8) & 0xFFu; if (len == 0u) return 0u; if (pos >= 32u) return (int(v) < 0) ? 0xFFFFFFFFu : 0u; return uint(extract_bits(int(v), pos, min(len, 32u - pos))); }\n");
    sp(&s, "static inline uint bfi(uint ins, uint ctl, uint base) { uint pos = ctl & 0xFFu, len = (ctl >> 8) & 0xFFu; if (len == 0u || pos >= 32u) return base; return insert_bits(base, ins, pos, min(len, 32u - pos)); }\n");
    sp(&s, "static inline float fswzadd(float a, float b, uint swz, uint lane) { uint m = (swz >> ((lane & 3u) * 2u)) & 3u; float ma = m == 1u ? -1.0f : (m == 3u ? 0.0f : 1.0f); float mb = m == 2u ? -1.0f : 1.0f; return a * ma + b * mb; }\n");
    sp(&s, "static inline uint2 rsc(uint2 c, float4 s) { return (s.x == 1.0f && s.y == 1.0f) ? c : uint2(floor((float2(c) + 0.5f) * s.xy)); }\n");
    sp(&s, "static inline float2 hx(uint v, uint swz) { if (swz == 1u) return float2(as_type<float>(v)); float2 h = float2(as_type<half2>(v)); return swz == 2u ? h.xx : swz == 3u ? h.yy : h; }\n");
    // merges on half2 lanes rather than with integer masks: on an M1 (macOS 15.0.1) the Metal compiler miscompiled
    // (old & 0xFFFF0000u) | lo in Link's body shader - the merged low half read back as a constant 512.0 and Link
    // rendered white. Same bits either way.
    sp(&s, "static inline uint hpack(float2 r, uint merge, uint old) { if (merge == 1u) return as_type<uint>(r.x); half2 o = as_type<half2>(old), n = half2(r); if (merge == 2u) o.x = n.x; else if (merge == 3u) o.y = n.y; else o = n; return as_type<uint>(o); }\n");
    sp(&s, "static inline uint prmt(uint a, uint b, uint sel) { uint r = 0; for (uint i = 0; i < 4; i++) { uint s = (sel >> (i * 4)) & 7u; uint byte = s < 4 ? (a >> (s * 8)) & 0xFFu : (b >> ((s - 4) * 8)) & 0xFFu; r |= byte << (i * 8); } return r; }\n");

    // inputs/outputs
    if (stage == STAGE_VERTEX) {
        sp(&s, "struct VIn {\n");
        for (int i = 0; i < 32; i++) {
            if (!(c->in_attr_mask & (1u << i))) continue;
            int kind = key ? key->attr_kind[i] : 0;
            sp(&s, "  %s4 a%d [[attribute(%d)]];\n", kind == 1 ? "int" : kind == 2 ? "uint" : "float", i, i);
        }
        sp(&s, "};\n");
        sp(&s, "struct VOut {\n  float4 pos [[position, invariant]];\n");  // depth pre-pass + EQUAL test needs identical positions
        for (int i = 0; i < 32; i++)
            if (c->out_attr_mask & (1u << i)) sp(&s, "  float4 v%d [[user(locn%d)]];\n", i, i);
        if (info->writes_point_size) sp(&s, "  float psize [[point_size]];\n");
        sp(&s, "};\n");
    } else if (stage == STAGE_FRAGMENT) {
        sp(&s, "struct FIn {\n  float4 pos [[position]];\n");
        for (int i = 0; i < 32; i++) {
            if (!(c->in_attr_mask & (1u << i))) continue;
            const char *interp = (c->flat_mask & (1u << i)) ? " [[flat]]" : (c->noperspective_mask & (1u << i)) ? " [[center_no_perspective]]" : "";
            sp(&s, "  float4 v%d [[user(locn%d)]]%s;\n", i, i, interp);
        }
        sp(&s, "};\n");
        sp(&s, "struct FOut {\n");
        for (int rt = 0; rt < 8; rt++) {
            if (!((c->omap_target >> (rt * 4)) & 0xF)) continue;
            int kind = key ? key->rt_kind[rt] : 0;
            sp(&s, "  %s4 c%d [[color(%d)]];\n", kind == 1 ? "int" : kind == 2 ? "uint" : "float", rt, rt);
        }
        if (c->omap_depth) { sp(&s, "  float depth [[depth(any)]];\n"); info->writes_depth = true; }
        sp(&s, "};\n");
    }

    // entry point
    Str args = {0};
    for (int i = 0; i < 18; i++)
        if (info->cbuf_mask & (1u << i)) sp(&args, ", constant uint4 *cb%d [[buffer(%d)]]", i, i);
    if (info->uses_gmem) {
        if (info->cbuf_mask & (1u << GMEM_BUFFER_INDEX)) {
            free(args.buf);
            args = (Str){0};  // (was a use after free + double free of args.buf)
            fail(c, "cbuf %d clashes with gmem", GMEM_BUFFER_INDEX);
        }
        sp(&args, ", device uchar *gmem [[buffer(%d)]]", GMEM_BUFFER_INDEX);
    }
    if (c->uses_rscale && stage != STAGE_VERTEX) {
        sp(&args, ", constant float4 *rscale [[buffer(18)]]");
        info->uses_rscale = true;
    }
    for (int i = 0; i < info->ntex; i++) {
        ShaderTexture *t = &info->tex[i];
        const char *tn = tex_type_name(t->type);
        if (t->shadow) sp(&args, ", depth%s<float> t%d [[texture(%d)]], sampler s%d [[sampler(%d)]]", tn, i, i, i, i);
        else sp(&args, ", texture%s<float> t%d [[texture(%d)]], sampler s%d [[sampler(%d)]]", tn, i, i, i, i);
    }
    if (stage == STAGE_VERTEX) {
        sp(&s, "vertex VOut main0(VIn in [[stage_in]], uint vid [[vertex_id]], uint iid [[instance_id]]%s%s) {\n",
           (maxwell_dbg_vs && blob == maxwell_dbg_vs) ? ", device float4 *dbgout [[buffer(29)]]" : "",
           args.buf ? args.buf : "");
        sp(&s, "  VOut out = {};\n  out.pos = float4(0, 0, 0, 1);\n");
        for (int i = 0; i < 32; i++)
            if (c->out_attr_mask & (1u << i)) sp(&s, "  out.v%d = float4(0, 0, 0, 1);\n", i);
    } else if (stage == STAGE_FRAGMENT) {
        sp(&s, "fragment FOut main0(FIn in [[stage_in]], bool front_facing [[front_facing]]%s%s) {\n",
           c->uses_lane ? ", uint lane [[thread_index_in_simdgroup]]" : "", args.buf ? args.buf : "");
    } else {
        sp(&s, "kernel void main0(uint3 tid [[thread_position_in_threadgroup]], uint3 ctaid [[threadgroup_position_in_grid]]%s) {\n",
           args.buf ? args.buf : "");
    }
    free(args.buf);
    for (int i = 0; i < 256; i++)
        if (c->reg_used[i]) sp(&s, "  uint r%d = 0;\n", i);
    for (int i = 0; i < 7; i++)
        if (c->pred_used[i]) sp(&s, "  bool p%d = false;\n", i);
    if (c->uses_cc) sp(&s, "  uint cc = 0; bool ccz = false, ccs = false;\n");
    if (c->uses_local) sp(&s, "  uint lmem[%d] = {};\n", LMEM_WORDS);
    if (dbg) sp(&s, maxwell_dbg_pc == 0xffffffffu ? "  float dbgv = 1.0f;\n" : "  float dbgv = -1.0f;\n");
    if (any_branch) {
        sp(&s, "  uint pc = 8u; uint ssy[16]; uint ssy_n = 0; uint pbk[16]; uint pbk_n = 0; uint pcnt[16]; uint pcnt_n = 0;\n");
        sp(&s, "  bool exit_now = false;\n");
        sp(&s, "  for (uint guard = 0; guard < 100000u; guard++) {\n  switch (pc) {\n");
        sp(&s, "%s", c->body.buf ? c->body.buf : "");
        sp(&s, "    exit_now = true; break;\n  default: exit_now = true; break;\n  }\n  if (exit_now) break;\n  }\n");
    } else {
        sp(&s, "  do {\n%s  } while (false);\n", c->body.buf ? c->body.buf : "");
    }
    if (stage == STAGE_VERTEX) {
        if (key && key->flip_y) sp(&s, "  out.pos.y = -out.pos.y;\n");
        if (key && (key->x_mode & 1)) sp(&s, "  out.pos.x = -out.pos.x;\n");
        if (key && key->depth_minus_one) sp(&s, "  out.pos.z = (out.pos.z + out.pos.w) * 0.5f;\n");
        if (maxwell_dbg_vs && blob == maxwell_dbg_vs) sp(&s, "  if (iid < 64u && vid < 8u) { dbgout[iid * 8u + vid] = out.pos; dbgout[512u + iid * 8u + vid] = %s; }\n", (c->out_attr_mask & 2u) ? "out.v1" : "float4(0)");
        sp(&s, "  return out;\n}\n");
    } else if (stage == STAGE_FRAGMENT) {
        sp(&s, "  FOut o;\n");
        int r = 0;
        for (int rt = 0; rt < 8; rt++) {
            uint32_t m = (c->omap_target >> (rt * 4)) & 0xF;
            if (!m) continue;
            int kind = key ? key->rt_kind[rt] : 0;
            for (int comp = 0; comp < 4; comp++) {
                if (!(m & (1u << comp))) continue;
                if (dbg) {
                    sp(&s, comp == 3 ? "  o.c%d[%d] = 1.0f;\n" : "  o.c%d[%d] = dbgv;\n", rt, comp);
                } else if (r < 256 && c->reg_used[r]) {
                    if (kind == 0) sp(&s, "  o.c%d[%d] = as_type<float>(r%d);\n", rt, comp, r);
                    else sp(&s, "  o.c%d[%d] = r%d;\n", rt, comp, r);
                } else {
                    sp(&s, "  o.c%d[%d] = 0;\n", rt, comp);
                }
                r++;
            }
        }
        if (c->omap_depth) {
            if (c->reg_used[r + 1]) sp(&s, "  o.depth = as_type<float>(r%d);\n", r + 1);
            else sp(&s, "  o.depth = in.pos.z;\n");
        }
        sp(&s, "  return o;\n}\n");
    } else {
        sp(&s, "  return;\n}\n");
    }
    info->msl = s.buf;
    info->attr_mask = c->in_attr_mask;
    info->out_mask = stage == STAGE_FRAGMENT ? c->omap_target : c->out_attr_mask;
    free(c->body.buf);
    free(c);
    return info;
}

void maxwell_free(ShaderInfo *s) {
    if (!s) return;
    free(s->msl);
    free(s);
}
