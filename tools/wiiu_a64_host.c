// P2b harness (fablefn rev 2): runs emitted A64 guest functions natively against a reference PPC interpreter.
// Build: clang -O1 -ffp-contract=off -fno-fast-math wiiu_a64_host.c -o host   (macOS arm64; tables.h generated)
// Run:   ./host blob.bin SEEDS
// The interpreter follows nWiiURuntime ppc_semantics_inl.h for every form; the native code's helper fallback is
// the same interpreter step (so only native forms are tested against it, as intended).
// Memory: one 4 GiB (+guard) arena per side, guest address = offset. CR: compared form (see wiiu_a64_emit.py).
#include <libkern/OSCacheControl.h>
#include <math.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>

typedef struct {
    uint32_t gpr[32];       // 0
    uint64_t fpr[32][2];    // 128
    int64_t crv[8];         // 640
    uint8_t crso[8];        // 704
    uint32_t xer, lr, ctr, pc;   // 712 716 720 724
    int64_t budget;         // 728
    uint64_t base, saved_sp;     // 736 744
    uint32_t raw, fpscr;    // 752 756
    uint32_t gqr[8];        // 760
    uint64_t helper, extcall;    // 792 800
    uint32_t reason, pad;   // 808
} Ctx;
_Static_assert(offsetof(Ctx, fpr) == 128, "fpr");
_Static_assert(offsetof(Ctx, crv) == 640, "crv");
_Static_assert(offsetof(Ctx, crso) == 704, "crso");
_Static_assert(offsetof(Ctx, xer) == 712, "xer");
_Static_assert(offsetof(Ctx, budget) == 728, "budget");
_Static_assert(offsetof(Ctx, base) == 736, "base");
_Static_assert(offsetof(Ctx, raw) == 752, "raw");
_Static_assert(offsetof(Ctx, gqr) == 760, "gqr");
_Static_assert(offsetof(Ctx, helper) == 792, "helper");
_Static_assert(offsetof(Ctx, reason) == 808, "reason");

#include "tables.h"   // N_PCS, PCS[], N_ENTRIES, ENTRIES[], N_HEADERS, HEADERS[] (offsets come from syms.txt)
static uint64_t ENTRY_OFF[N_ENTRIES], ENTER_OFF;
static int ENTRY_FOUND[N_ENTRIES];

#define SENTINEL 0x7FFFFFF0u
#define ARENA (((uint64_t)1 << 32) + (1u << 20))
#define WIN_A 0x10000000u
#define WIN_A_SIZE (2u << 20)
#define WIN_S 0x20000000u
#define WIN_S_SIZE (1u << 20)

static uint8_t* g_mem;   // the arena the interpreter step works on
static uint64_t g_ext_calls, g_helper_calls;

static inline uint32_t rd32(uint32_t a) { uint32_t v; memcpy(&v, g_mem + a, 4); return __builtin_bswap32(v); }
static inline uint16_t rd16(uint32_t a) { uint16_t v; memcpy(&v, g_mem + a, 2); return __builtin_bswap16(v); }
static inline uint8_t rd8(uint32_t a) { return g_mem[a]; }
static inline uint64_t rd64(uint32_t a) { uint64_t v; memcpy(&v, g_mem + a, 8); return __builtin_bswap64(v); }
static inline void wr32(uint32_t a, uint32_t v) { v = __builtin_bswap32(v); memcpy(g_mem + a, &v, 4); }
static inline void wr16(uint32_t a, uint16_t v) { v = __builtin_bswap16(v); memcpy(g_mem + a, &v, 2); }
static inline void wr8(uint32_t a, uint8_t v) { g_mem[a] = v; }
static inline void wr64(uint32_t a, uint64_t v) { v = __builtin_bswap64(v); memcpy(g_mem + a, &v, 8); }

static inline double D(uint64_t b) { double d; memcpy(&d, &b, 8); return d; }
static inline uint64_t B(double d) { uint64_t b; memcpy(&b, &d, 8); return b; }
static inline float F(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }
static inline uint32_t FB(float f) { uint32_t b; memcpy(&b, &f, 4); return b; }

// ---------------------------------------------------------------- CR in the compared form
static int cr_bit(Ctx* c, unsigned bi) {
    unsigned f = bi >> 2, b = bi & 3;
    uint8_t so = c->crso[f];
    if (so & 0x10) return (so >> (3 - b)) & 1;
    int64_t v = c->crv[f];
    switch (b) {
    case 0: return v < 0;
    case 1: return v > 0;
    case 2: return (uint32_t)v == 0;
    default: return so == 0 ? (int)(c->xer >> 31) : so - 1;
    }
}
static unsigned cr_nib(Ctx* c, unsigned f) {
    return (cr_bit(c, 4 * f) << 3) | (cr_bit(c, 4 * f + 1) << 2) | (cr_bit(c, 4 * f + 2) << 1) | cr_bit(c, 4 * f + 3);
}
// a helper-produced field: canonical value + explicit SO, or raw
static void cr_set_nib(Ctx* c, unsigned f, unsigned nib) {
    unsigned lge = nib >> 1;   // LT GT EQ
    int64_t v;
    switch (lge) {
    case 4: v = -1; break;                       // LT
    case 2: v = 1; break;                        // GT
    case 1: v = 0; break;                        // EQ
    case 5: v = (int64_t)0xFFFFFFFF00000000ull; break;   // LT+EQ
    case 3: v = (int64_t)0x0000000100000000ull; break;   // GT+EQ
    default:
        c->crso[f] = 0x10 | (nib & 15);
        c->raw = 1;
        return;
    }
    c->crv[f] = v;
    c->crso[f] = 1 + (nib & 1);
}
static void cr_set_cmp(Ctx* c, unsigned f, int64_t v) { c->crv[f] = v; c->crso[f] = 0; }
static void cr_rc(Ctx* c, uint32_t r) { cr_set_cmp(c, 0, (int64_t)(int32_t)r); }
static void xer_set(Ctx* c, uint32_t v) {
    if ((v ^ c->xer) >> 31) {   // SO changes: freeze the fields that follow XER.SO
        for (int f = 0; f < 8; ++f)
            if (c->crso[f] == 0) c->crso[f] = 1 + (c->xer >> 31);
    }
    c->xer = v;
}
static inline void set_ca(Ctx* c, int ca) { c->xer = (c->xer & ~(1u << 29)) | ((uint32_t)(ca != 0) << 29); }
static inline int get_ca(Ctx* c) { return (c->xer >> 29) & 1; }
static void set_ov(Ctx* c, int ov) {
    uint32_t x = c->xer & ~(1u << 30);
    if (ov) x |= (1u << 30) | (1u << 31);
    xer_set(c, x);
}

static inline uint32_t rotl32(uint32_t v, unsigned s) { s &= 31; return s ? (v << s) | (v >> (32 - s)) : v; }
static inline uint32_t ppc_mask(unsigned mb, unsigned me) {
    uint32_t left = 0xFFFFFFFFu >> mb, right = 0xFFFFFFFFu << (31 - me);
    return mb <= me ? (left & right) : (left | right);
}
static inline void set_single(Ctx* c, unsigned r, double v) { c->fpr[r][0] = c->fpr[r][1] = B(v); }
static inline void set_double(Ctx* c, unsigned r, double v) { c->fpr[r][0] = B(v); }
static inline double fd(Ctx* c, unsigned r) { return D(c->fpr[r][0]); }

// ---------------------------------------------------------------- outside world (ABI-respecting model)
static uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x7feb352du; h ^= h >> 15; h *= 0x846ca68bu; h ^= h >> 16; return h; }
typedef struct { uint32_t target, lr, r[13]; uint64_t f1; } ExtRec;
static ExtRec* g_rec; static int g_nrec;
void ext_call(Ctx* c, uint32_t target) {
    ++g_ext_calls;
    if (g_rec && g_nrec < 4096) {
        ExtRec* x = &g_rec[g_nrec++];
        x->target = target; x->lr = c->lr; memcpy(x->r, c->gpr, sizeof x->r); x->f1 = c->fpr[1][0];
    }
    uint32_t h = mix32(target ^ mix32(c->gpr[3] ^ mix32(c->gpr[4] + c->gpr[1])));
    c->gpr[3] = h;
    c->gpr[4] = mix32(h + 1) & 0xFFFF;
    c->gpr[0] = mix32(h + 2);
    for (int r = 5; r <= 12; ++r) c->gpr[r] = mix32(h + r);
    for (int r = 0; r <= 13; ++r) {
        if (r == 1 || (h >> (r & 15)) & 1) {
            c->fpr[r][0] = B((double)(float)((int32_t)mix32(h + 40 + r) % 1000) / 8.0f);
            c->fpr[r][1] = B((double)(float)((int32_t)mix32(h + 80 + r) % 1000) / 4.0f);
        }
    }
    static const unsigned vol[5] = {0, 1, 5, 6, 7};
    for (int k = 0; k < 5; ++k) cr_set_nib(c, vol[k], ((h >> (2 * k)) & 1) ? 8 : ((h >> (2 * k + 1)) & 1) ? 4 : 2);
    c->raw = c->raw;   // canonical nibbles only (never raw)
    set_ca(c, (h >> 20) & 1);
    c->ctr = mix32(h + 99);
    wr32(c->gpr[1] - 8, h);   // below the stack pointer: callee frame area
    c->pc = c->lr;            // returns to LR
}

// ---------------------------------------------------------------- interpreter step (also the native helper)
static int g_unknown;
// fres / frsqrte: the Espresso estimate tables and algorithm of nWiiURuntime ppc_semantics_inl.h
// (approximate_reciprocal / approximate_rsqrt, source-verified there against Dolphin FloatUtils), copied 1:1
typedef struct { int base, dec; } EstEntry;
static const EstEntry kFrsqrteTable[32] = {
    {0x1a7e800, -0x568}, {0x17cb800, -0x4f3}, {0x1552800, -0x48d}, {0x130c000, -0x435}, {0x10f2000, -0x3e7},
    {0x0eff000, -0x3a2}, {0x0d2e000, -0x365}, {0x0b7c000, -0x32e}, {0x09e5000, -0x2fc}, {0x0867000, -0x2d0},
    {0x06ff000, -0x2a8}, {0x05ab800, -0x283}, {0x046a000, -0x261}, {0x0339800, -0x243}, {0x0218800, -0x226},
    {0x0105800, -0x20b}, {0x3ffa000, -0x7a4}, {0x3c29000, -0x700}, {0x38aa000, -0x670}, {0x3572000, -0x5f2},
    {0x3279000, -0x584}, {0x2fb7000, -0x524}, {0x2d26000, -0x4cc}, {0x2ac0000, -0x47e}, {0x2881000, -0x43a},
    {0x2665000, -0x3fa}, {0x2468000, -0x3c2}, {0x2287000, -0x38e}, {0x20c1000, -0x35e}, {0x1f12000, -0x332},
    {0x1d79000, -0x30a}, {0x1bf4000, -0x2e6}};
static const EstEntry kFresTable[32] = {
    {0x7ff800, 0x3e1}, {0x783800, 0x3a7}, {0x70ea00, 0x371}, {0x6a0800, 0x340}, {0x638800, 0x313},
    {0x5d6200, 0x2ea}, {0x579000, 0x2c4}, {0x520800, 0x2a0}, {0x4cc800, 0x27f}, {0x47ca00, 0x261},
    {0x430800, 0x245}, {0x3e8000, 0x22a}, {0x3a2c00, 0x212}, {0x360800, 0x1fb}, {0x321400, 0x1e5},
    {0x2e4a00, 0x1d1}, {0x2aa800, 0x1be}, {0x272c00, 0x1ac}, {0x23d600, 0x19b}, {0x209e00, 0x18b},
    {0x1d8800, 0x17c}, {0x1a9000, 0x16e}, {0x17ae00, 0x15b}, {0x14f800, 0x15b}, {0x124400, 0x143},
    {0x0fbe00, 0x143}, {0x0d3800, 0x12d}, {0x0ade00, 0x12d}, {0x088400, 0x11a}, {0x065000, 0x11a},
    {0x041c00, 0x108}, {0x020c00, 0x106}};
static double approx_recip(double val) {
    int64_t integral = (int64_t)B(val);
    const int64_t mantissa = integral & (((int64_t)1 << 52) - 1);
    const int64_t sign = integral & (int64_t)(1ull << 63);
    int64_t exponent = integral & ((int64_t)0x7FF << 52);
    if (mantissa == 0 && exponent == 0) return copysign(INFINITY, val);
    if (exponent == ((int64_t)0x7FF << 52)) {
        if (mantissa == 0) return copysign(0.0, val);
        return D((uint64_t)(integral | ((int64_t)1 << 51)));
    }
    if (exponent < ((int64_t)895 << 52)) return copysign((double)3.40282346638528859812e+38F, val);
    if (exponent >= ((int64_t)1149 << 52)) return copysign(0.0, val);
    exponent = ((int64_t)0x7FD << 52) - exponent;
    const int index = (int)(mantissa >> 37);
    const EstEntry* entry = &kFresTable[index / 1024];
    integral = sign | exponent;
    integral |= (int64_t)(entry->base - (entry->dec * (index % 1024) + 1) / 2) << 29;
    return D((uint64_t)integral);
}
// IEEE negate after the fused op, kept apart so the compiler cannot fold it into fnmadd / fnmsub (whose default-NaN
// and zero signs differ); the emitter emits the same two steps
static inline double nfma(double a, double b, double c) { double r = fma(a, b, c); __asm__("" : "+w"(r)); return -r; }
static double approx_rsqrt(double val) {
    int64_t integral = (int64_t)B(val);
    int64_t mantissa = integral & (((int64_t)1 << 52) - 1);
    const int64_t sign = integral & (int64_t)(1ull << 63);
    int64_t exponent = integral & ((int64_t)0x7FF << 52);
    if (mantissa == 0 && exponent == 0) return sign ? -INFINITY : INFINITY;
    if (exponent == ((int64_t)0x7FF << 52)) {
        if (mantissa == 0) return sign ? (double)NAN : 0.0;
        return D((uint64_t)(integral | ((int64_t)1 << 51)));
    }
    if (sign) return (double)NAN;
    if (!exponent) {
        do {
            exponent -= (int64_t)1 << 52;
            mantissa <<= 1;
        } while (!(mantissa & ((int64_t)1 << 52)));
        mantissa &= ((int64_t)1 << 52) - 1;
        exponent += (int64_t)1 << 52;
    }
    const int64_t exponent_lsb = exponent & ((int64_t)1 << 52);
    exponent = (((int64_t)0x3FF << 52) - ((exponent - ((int64_t)0x3FE << 52)) / 2)) & ((int64_t)0x7FF << 52);
    integral = sign | exponent;
    const int index = (int)((exponent_lsb | mantissa) >> 37);
    const EstEntry* entry = &kFrsqrteTable[index / 2048];
    integral |= (int64_t)(entry->base + entry->dec * (index % 2048)) << 26;
    return D((uint64_t)integral);
}

static double psq_read(Ctx* c, uint32_t a, unsigned q) {
    uint32_t v = c->gqr[q & 7];
    unsigned type = (v >> 16) & 7;
    int raws = (int)((v >> 24) & 0x3F);
    int scale = raws >= 32 ? raws - 64 : raws;
    float raw;
    switch (type) {
    case 4: raw = (float)rd8(a); break;
    case 5: raw = (float)rd16(a); break;
    case 6: raw = (float)(int8_t)rd8(a); break;
    case 7: raw = (float)(int16_t)rd16(a); break;
    default: return (double)F(rd32(a));
    }
    return (double)(scale == 0 ? raw : raw * ldexpf(1.0f, -scale));
}
static unsigned psq_w(Ctx* c, unsigned q, int load) {
    unsigned t = (c->gqr[q & 7] >> (load ? 16 : 0)) & 7;
    return t == 4 || t == 6 ? 1 : t == 5 || t == 7 ? 2 : 4;
}
static double clampd(double v, double lo, double hi) { return v < lo ? lo : v > hi ? hi : v; }
static void psq_write(Ctx* c, uint32_t a, unsigned q, double value) {
    uint32_t g = c->gqr[q & 7];
    unsigned type = g & 7;
    if (type < 4) { wr32(a, FB((float)value)); return; }
    float single = (float)value;
    int raws = (int)((g >> 8) & 0x3F);
    int scale = raws >= 32 ? raws - 64 : raws;
    if (scale != 0) single *= ldexpf(1.0f, scale);
    value = single;
    value = isnan(value) ? 0.0 : trunc(value);
    if (type == 4) wr8(a, (uint8_t)clampd(value, 0.0, 255.0));
    else if (type == 5) wr16(a, (uint16_t)clampd(value, 0.0, 65535.0));
    else if (type == 6) wr8(a, (uint8_t)(int8_t)clampd(value, -128.0, 127.0));
    else wr16(a, (uint16_t)(int16_t)clampd(value, -32768.0, 32767.0));
}

static inline int32_t sx16(uint32_t w) { return (int16_t)(w & 0xFFFF); }

// returns 1 when the instruction was a call to a target the caller must handle (pc set to target, LR set)
void step(Ctx* c, uint32_t w, uint32_t pc) {
    unsigned op = w >> 26, rD = (w >> 21) & 31, rA = (w >> 16) & 31, rB = (w >> 11) & 31, rc = w & 1;
    uint32_t* g = c->gpr;
    uint32_t next = pc + 4;
    uint32_t ea;
#define RA0 (rA ? g[rA] : 0)
    switch (op) {
    case 7: g[rD] = g[rA] * (uint32_t)sx16(w); break;
    case 8: { uint64_t r = (uint64_t)(uint32_t)~g[rA] + (uint32_t)sx16(w) + 1; g[rD] = (uint32_t)r; set_ca(c, r >> 32); break; }
    case 10: cr_set_cmp(c, rD >> 2, (int64_t)(uint64_t)g[rA] - (int64_t)(uint64_t)(w & 0xFFFF)); break;
    case 11: cr_set_cmp(c, rD >> 2, (int64_t)(int32_t)g[rA] - (int64_t)sx16(w)); break;
    case 12: case 13: {
        uint64_t r = (uint64_t)g[rA] + (uint32_t)sx16(w); g[rD] = (uint32_t)r; set_ca(c, r >> 32);
        if (op == 13) cr_rc(c, g[rD]);
        break;
    }
    case 14: g[rD] = RA0 + (uint32_t)sx16(w); break;
    case 15: g[rD] = RA0 + ((uint32_t)sx16(w) << 16); break;
    case 16: case 18: case 19: {
        unsigned bo = rD, bi = rA, lk = w & 1;
        uint32_t target;
        int taken;
        if (op == 18) {
            int32_t off = (int32_t)(w << 6) >> 6; off &= ~3;
            target = ((w & 2) ? 0 : pc) + (uint32_t)off;
            taken = 1;
        } else {
            unsigned xo = (w >> 1) & 0x3FF;
            if (op == 19 && xo != 16 && xo != 528) {
                if (xo == 150) break;  // isync
                if (xo == 0) { cr_set_nib(c, rD >> 2, cr_nib(c, rA >> 2)); break; }  // mcrf
                int a = cr_bit(c, rA), b2 = cr_bit(c, rB), r;
                switch (xo) {
                case 33: r = !(a | b2); break; case 129: r = a & !b2; break; case 193: r = a ^ b2; break;
                case 225: r = !(a & b2); break; case 257: r = a & b2; break; case 289: r = !(a ^ b2); break;
                case 417: r = a | !b2; break; case 449: r = a | b2; break;
                default: g_unknown = 1; return;
                }
                unsigned f = rD >> 2, nib = cr_nib(c, f), bit = 3 - (rD & 3);
                nib = (nib & ~(1u << bit)) | ((unsigned)r << bit);
                cr_set_nib(c, f, nib);
                break;
            }
            if (!(bo & 4)) c->ctr -= 1;
            int ctr_ok = (bo & 4) || ((c->ctr != 0) ^ ((bo >> 1) & 1));
            int cond_ok = (bo & 16) || (cr_bit(c, bi) == (int)((bo >> 3) & 1));
            taken = ctr_ok && cond_ok;
            if (op == 16) target = ((w & 2) ? 0 : pc) + (uint32_t)(sx16(w & 0xFFFC));
            else target = (xo == 16 ? c->lr : c->ctr) & ~3u;
        }
        if (lk) c->lr = next;
        c->pc = taken ? target : next;
        if (taken && lk) c->reason = 0x100;   // call: the caller dispatches
        return;
    }
    case 20: { uint32_t m = ppc_mask((w >> 6) & 31, (w >> 1) & 31); g[rA] = (rotl32(g[rD], rB) & m) | (g[rA] & ~m); if (rc) cr_rc(c, g[rA]); break; }
    case 21: g[rA] = rotl32(g[rD], rB) & ppc_mask((w >> 6) & 31, (w >> 1) & 31); if (rc) cr_rc(c, g[rA]); break;
    case 23: g[rA] = rotl32(g[rD], g[rB] & 31) & ppc_mask((w >> 6) & 31, (w >> 1) & 31); if (rc) cr_rc(c, g[rA]); break;
    case 24: g[rA] = g[rD] | (w & 0xFFFF); break;
    case 25: g[rA] = g[rD] | ((w & 0xFFFF) << 16); break;
    case 26: g[rA] = g[rD] ^ (w & 0xFFFF); break;
    case 27: g[rA] = g[rD] ^ ((w & 0xFFFF) << 16); break;
    case 28: g[rA] = g[rD] & (w & 0xFFFF); cr_rc(c, g[rA]); break;
    case 29: g[rA] = g[rD] & ((w & 0xFFFF) << 16); cr_rc(c, g[rA]); break;
    case 32: case 33: ea = (op == 33 ? g[rA] : RA0) + (uint32_t)sx16(w); { uint32_t v = rd32(ea); if (op == 33) g[rA] = ea; g[rD] = v; } break;
    case 34: case 35: ea = (op == 35 ? g[rA] : RA0) + (uint32_t)sx16(w); { uint32_t v = rd8(ea); if (op == 35) g[rA] = ea; g[rD] = v; } break;
    case 40: case 41: ea = (op == 41 ? g[rA] : RA0) + (uint32_t)sx16(w); { uint32_t v = rd16(ea); if (op == 41) g[rA] = ea; g[rD] = v; } break;
    case 42: case 43: ea = (op == 43 ? g[rA] : RA0) + (uint32_t)sx16(w); { uint32_t v = (uint32_t)(int32_t)(int16_t)rd16(ea); if (op == 43) g[rA] = ea; g[rD] = v; } break;
    case 36: case 37: ea = (op == 37 ? g[rA] : RA0) + (uint32_t)sx16(w); wr32(ea, g[rD]); if (op == 37) g[rA] = ea; break;
    case 38: case 39: ea = (op == 39 ? g[rA] : RA0) + (uint32_t)sx16(w); wr8(ea, (uint8_t)g[rD]); if (op == 39) g[rA] = ea; break;
    case 44: case 45: ea = (op == 45 ? g[rA] : RA0) + (uint32_t)sx16(w); wr16(ea, (uint16_t)g[rD]); if (op == 45) g[rA] = ea; break;
    case 46: ea = RA0 + (uint32_t)sx16(w); for (unsigned r = rD; r < 32; ++r, ea += 4) g[r] = rd32(ea); break;
    case 47: ea = RA0 + (uint32_t)sx16(w); for (unsigned r = rD; r < 32; ++r, ea += 4) wr32(ea, g[r]); break;
    case 48: case 49: ea = (op == 49 ? g[rA] : RA0) + (uint32_t)sx16(w); set_single(c, rD, (double)F(rd32(ea))); if (op == 49) g[rA] = ea; break;
    case 50: case 51: ea = (op == 51 ? g[rA] : RA0) + (uint32_t)sx16(w); c->fpr[rD][0] = rd64(ea); if (op == 51) g[rA] = ea; break;
    case 52: case 53: ea = (op == 53 ? g[rA] : RA0) + (uint32_t)sx16(w); wr32(ea, FB((float)fd(c, rD))); if (op == 53) g[rA] = ea; break;
    case 54: case 55: ea = (op == 55 ? g[rA] : RA0) + (uint32_t)sx16(w); wr64(ea, c->fpr[rD][0]); if (op == 55) g[rA] = ea; break;
    case 56: case 57: case 60: case 61: {
        int32_t d = ((int32_t)(w << 20)) >> 20;
        unsigned W = (w >> 15) & 1, q = (w >> 12) & 7;
        int upd = op == 57 || op == 61;
        ea = (upd ? g[rA] : RA0) + (uint32_t)d;
        if (op < 60) {
            unsigned width = psq_w(c, q, 1);
            double p0 = psq_read(c, ea, q);
            double p1 = W ? 1.0 : psq_read(c, ea + width, q);
            c->fpr[rD][0] = B(p0); c->fpr[rD][1] = B(p1);
        } else {
            unsigned width = psq_w(c, q, 0);
            psq_write(c, ea, q, D(c->fpr[rD][0]));
            if (!W) psq_write(c, ea + width, q, D(c->fpr[rD][1]));
        }
        if (upd) g[rA] = ea;
        break;
    }
    case 4: {
        unsigned xo10 = (w >> 1) & 0x3FF, xo5 = (w >> 1) & 31, rC = (w >> 6) & 31;
        uint64_t(*fp)[2] = c->fpr;
        uint64_t l0, l1;
        switch (xo10) {
        case 0: case 32: case 64: case 96: {
            unsigned lane = xo10 >= 64;
            double a = D(fp[rA][lane]), b2 = D(fp[rB][lane]);
            int un = isnan(a) || isnan(b2);
            cr_set_nib(c, rD >> 2, ((!un && a < b2) << 3) | ((!un && a > b2) << 2) | ((!un && a == b2) << 1) | un);
            goto ps_done;
        }
        case 40: fp[rD][0] = fp[rB][0] ^ (1ull << 63); fp[rD][1] = fp[rB][1] ^ (1ull << 63); goto ps_done;
        case 72: fp[rD][0] = fp[rB][0]; fp[rD][1] = fp[rB][1]; goto ps_done;
        case 136: fp[rD][0] = fp[rB][0] | (1ull << 63); fp[rD][1] = fp[rB][1] | (1ull << 63); goto ps_done;
        case 264: fp[rD][0] = fp[rB][0] & ~(1ull << 63); fp[rD][1] = fp[rB][1] & ~(1ull << 63); goto ps_done;
        case 528: l0 = fp[rA][0]; l1 = fp[rB][0]; fp[rD][0] = l0; fp[rD][1] = l1; goto ps_done;
        case 560: l0 = fp[rA][0]; l1 = fp[rB][1]; fp[rD][0] = l0; fp[rD][1] = l1; goto ps_done;
        case 592: l0 = fp[rA][1]; l1 = fp[rB][0]; fp[rD][0] = l0; fp[rD][1] = l1; goto ps_done;
        case 624: l0 = fp[rA][1]; l1 = fp[rB][1]; fp[rD][0] = l0; fp[rD][1] = l1; goto ps_done;
        default: break;
        }
        double a0 = D(fp[rA][0]), a1 = D(fp[rA][1]), b0 = D(fp[rB][0]), b1 = D(fp[rB][1]);
        double c0 = D(fp[rC][0]), c1 = D(fp[rC][1]);
        float r0, r1;
        switch (xo5) {
        case 10: { float s = (float)a0 + (float)b1; uint64_t k = fp[rC][1]; fp[rD][0] = B((double)s); fp[rD][1] = k; goto ps_done; }
        case 11: { float s0 = (float)c0; float s1 = (float)(a0 + b1); fp[rD][0] = B((double)s0); fp[rD][1] = B((double)s1); goto ps_done; }
        case 12: { float s = (float)c0; r0 = (float)a0 * s; r1 = (float)a1 * s; break; }
        case 13: r0 = (float)(a0 * c1); r1 = (float)(a1 * c1); break;
        case 14: r0 = (float)fma(a0, c0, b0); r1 = (float)fma(a1, c0, b1); break;
        case 15: r0 = (float)fma(a0, c1, b0); r1 = (float)fma(a1, c1, b1); break;
        case 18: r0 = (float)a0 / (float)b0; r1 = (float)a1 / (float)b1; break;
        case 20: r0 = (float)a0 - (float)b0; r1 = (float)a1 - (float)b1; break;
        case 21: r0 = (float)a0 + (float)b0; r1 = (float)a1 + (float)b1; break;
        case 23: { uint64_t k0 = a0 >= 0.0 ? fp[rC][0] : fp[rB][0], k1 = a1 >= 0.0 ? fp[rC][1] : fp[rB][1];
                   fp[rD][0] = k0; fp[rD][1] = k1; goto ps_done; }
        case 24: r0 = (float)approx_recip(b0); r1 = (float)approx_recip(b1); break;
        case 25: r0 = (float)a0 * (float)c0; r1 = (float)a1 * (float)c1; break;
        case 26: r0 = (float)approx_rsqrt(b0); r1 = (float)approx_rsqrt(b1); break;
        case 28: r0 = (float)fma(a0, c0, -b0); r1 = (float)fma(a1, c1, -b1); break;
        case 29: r0 = (float)fma(a0, c0, b0); r1 = (float)fma(a1, c1, b1); break;
        case 30: r0 = (float)nfma(a0, c0, -b0); r1 = (float)nfma(a1, c1, -b1); break;
        case 31: r0 = (float)nfma(a0, c0, b0); r1 = (float)nfma(a1, c1, b1); break;
        default: g_unknown = 1; return;
        }
        fp[rD][0] = B((double)r0); fp[rD][1] = B((double)r1);
    ps_done:
        break;
    }
    case 59: {
        unsigned xo = (w >> 1) & 31, rC = (w >> 6) & 31;
        double a = fd(c, rA), b2 = fd(c, rB), cc = fd(c, rC);
        switch (xo) {
        case 18: set_single(c, rD, (double)(float)(a / b2)); break;
        case 20: set_single(c, rD, (double)(float)(a - b2)); break;
        case 21: set_single(c, rD, (double)(float)(a + b2)); break;
        case 24: set_single(c, rD, (double)(float)approx_recip(b2)); break;
        case 25: set_single(c, rD, (double)(float)(a * cc)); break;
        case 28: set_single(c, rD, (double)(float)fma(a, cc, -b2)); break;
        case 29: set_single(c, rD, (double)(float)fma(a, cc, b2)); break;
        case 30: set_single(c, rD, (double)(float)nfma(a, cc, -b2)); break;
        case 31: set_single(c, rD, (double)(float)nfma(a, cc, b2)); break;
        default: g_unknown = 1; return;
        }
        break;
    }
    case 63: {
        unsigned xo5 = (w >> 1) & 31, xo10 = (w >> 1) & 0x3FF, rC = (w >> 6) & 31;
        double a = fd(c, rA), b2 = fd(c, rB), cc = fd(c, rC);
        if (xo5 >= 18 && xo5 != 22 && xo5 != 24 && xo5 != 27 && xo5 != 19) {
            switch (xo5) {
            case 18: set_double(c, rD, a / b2); break;
            case 20: set_double(c, rD, a - b2); break;
            case 21: set_double(c, rD, a + b2); break;
            case 23: c->fpr[rD][0] = a >= 0.0 ? c->fpr[rC][0] : c->fpr[rB][0]; break;
            case 25: set_double(c, rD, a * cc); break;
            case 26: set_double(c, rD, approx_rsqrt(b2)); break;
            case 28: set_double(c, rD, fma(a, cc, -b2)); break;
            case 29: set_double(c, rD, fma(a, cc, b2)); break;
            case 30: set_double(c, rD, nfma(a, cc, -b2)); break;
            case 31: set_double(c, rD, nfma(a, cc, b2)); break;
            default: g_unknown = 1; return;
            }
            break;
        }
        switch (xo10) {
        case 0: case 32: {
            int un = isnan(a) || isnan(b2);
            cr_set_nib(c, rD >> 2, ((!un && a < b2) << 3) | ((!un && a > b2) << 2) | ((!un && a == b2) << 1) | un);
            break;
        }
        case 12: set_single(c, rD, (double)(float)b2); break;
        case 14: {   // fctiw: FPSCR[RN] rounding, as ppc_semantics_inl.h fctiw
            uint32_t r = 0x80000000u;
            if (isfinite(b2)) {
                double rd;
                switch (c->fpscr & 3) {
                case 0: {
                    double lower = floor(b2), fr = b2 - lower;
                    rd = fr < 0.5 ? lower : (fr > 0.5 || fmod(lower, 2.0) != 0) ? lower + 1 : lower;
                    break;
                }
                case 1: rd = trunc(b2); break;
                case 2: rd = ceil(b2); break;
                default: rd = floor(b2); break;
                }
                if (rd >= -2147483648.0 && rd < 2147483648.0) r = (uint32_t)(int32_t)rd;
            }
            c->fpr[rD][0] = r;
            break;
        }
        case 15: {
            uint32_t r = 0x80000000u;
            if (isfinite(b2) && b2 >= -2147483648.0 && b2 < 2147483648.0) r = (uint32_t)(int32_t)trunc(b2);
            c->fpr[rD][0] = r;
            break;
        }
        case 40: c->fpr[rD][0] = c->fpr[rB][0] ^ (1ull << 63); break;
        case 72: c->fpr[rD][0] = c->fpr[rB][0]; break;
        case 136: c->fpr[rD][0] = c->fpr[rB][0] | (1ull << 63); break;
        case 264: c->fpr[rD][0] = c->fpr[rB][0] & ~(1ull << 63); break;
        default: g_unknown = 1; return;
        }
        break;
    }
    case 31: {
        unsigned xo10 = (w >> 1) & 0x3FF, xo9 = (w >> 1) & 0x1FF, oe = (w >> 10) & 1;
        uint32_t a = g[rA], b2 = g[rB];
        switch (xo10) {
        case 0: cr_set_cmp(c, rD >> 2, (int64_t)(int32_t)a - (int64_t)(int32_t)b2); goto x_done;
        case 32: cr_set_cmp(c, rD >> 2, (int64_t)(uint64_t)a - (int64_t)(uint64_t)b2); goto x_done;
        case 28: g[rA] = g[rD] & b2; goto logic_rc;
        case 60: g[rA] = g[rD] & ~b2; goto logic_rc;
        case 444: g[rA] = g[rD] | b2; goto logic_rc;
        case 412: g[rA] = g[rD] | ~b2; goto logic_rc;
        case 316: g[rA] = g[rD] ^ b2; goto logic_rc;
        case 124: g[rA] = ~(g[rD] | b2); goto logic_rc;
        case 476: g[rA] = ~(g[rD] & b2); goto logic_rc;
        case 284: g[rA] = ~(g[rD] ^ b2); goto logic_rc;
        case 24: { unsigned s = b2 & 0x3F; g[rA] = s >= 32 ? 0 : g[rD] << s; goto logic_rc; }
        case 536: { unsigned s = b2 & 0x3F; g[rA] = s >= 32 ? 0 : g[rD] >> s; goto logic_rc; }
        case 792: {
            uint32_t v = g[rD]; unsigned s = b2 & 0x3F; int neg = (v >> 31) != 0;
            uint32_t sh = s == 0 ? v : s >= 32 ? (neg ? 0xFFFFFFFFu : 0) : (v >> s) | (neg ? (~0u << (32 - s)) : 0);
            uint32_t disc = s == 0 ? 0 : s >= 32 ? v : v & ((1u << s) - 1);
            g[rA] = sh; set_ca(c, neg && disc != 0); goto logic_rc;
        }
        case 824: {
            uint32_t v = g[rD]; unsigned s = rB; int neg = (v >> 31) != 0;
            uint32_t sh = s == 0 ? v : (v >> s) | (neg ? (~0u << (32 - s)) : 0);
            uint32_t disc = s == 0 ? 0 : v & ((1u << s) - 1);
            g[rA] = sh; set_ca(c, neg && disc != 0); goto logic_rc;
        }
        case 922: g[rA] = (uint32_t)(int32_t)(int16_t)g[rD]; goto logic_rc;
        case 954: g[rA] = (uint32_t)(int32_t)(int8_t)g[rD]; goto logic_rc;
        case 26: g[rA] = g[rD] ? (uint32_t)__builtin_clz(g[rD]) : 32; goto logic_rc;
        case 23: g[rD] = rd32(RA0 + b2); goto x_done;
        case 55: ea = a + b2; { uint32_t v = rd32(ea); g[rA] = ea; g[rD] = v; } goto x_done;
        case 87: g[rD] = rd8(RA0 + b2); goto x_done;
        case 119: ea = a + b2; { uint32_t v = rd8(ea); g[rA] = ea; g[rD] = v; } goto x_done;
        case 279: g[rD] = rd16(RA0 + b2); goto x_done;
        case 311: ea = a + b2; { uint32_t v = rd16(ea); g[rA] = ea; g[rD] = v; } goto x_done;
        case 343: g[rD] = (uint32_t)(int32_t)(int16_t)rd16(RA0 + b2); goto x_done;
        case 375: ea = a + b2; { uint32_t v = (uint32_t)(int32_t)(int16_t)rd16(ea); g[rA] = ea; g[rD] = v; } goto x_done;
        case 534: { uint32_t v; memcpy(&v, g_mem + (uint32_t)(RA0 + b2), 4); g[rD] = v; } goto x_done;
        case 151: wr32(RA0 + b2, g[rD]); goto x_done;
        case 183: ea = a + b2; wr32(ea, g[rD]); g[rA] = ea; goto x_done;
        case 215: wr8(RA0 + b2, (uint8_t)g[rD]); goto x_done;
        case 247: ea = a + b2; wr8(ea, (uint8_t)g[rD]); g[rA] = ea; goto x_done;
        case 407: wr16(RA0 + b2, (uint16_t)g[rD]); goto x_done;
        case 439: ea = a + b2; wr16(ea, (uint16_t)g[rD]); g[rA] = ea; goto x_done;
        case 662: { uint32_t v = g[rD]; memcpy(g_mem + (uint32_t)(RA0 + b2), &v, 4); } goto x_done;
        case 535: set_single(c, rD, (double)F(rd32(RA0 + b2))); goto x_done;
        case 567: ea = a + b2; set_single(c, rD, (double)F(rd32(ea))); g[rA] = ea; goto x_done;
        case 599: c->fpr[rD][0] = rd64(RA0 + b2); goto x_done;
        case 631: ea = a + b2; c->fpr[rD][0] = rd64(ea); g[rA] = ea; goto x_done;
        case 663: wr32(RA0 + b2, FB((float)fd(c, rD))); goto x_done;
        case 695: ea = a + b2; wr32(ea, FB((float)fd(c, rD))); g[rA] = ea; goto x_done;
        case 727: wr64(RA0 + b2, c->fpr[rD][0]); goto x_done;
        case 759: ea = a + b2; wr64(ea, c->fpr[rD][0]); g[rA] = ea; goto x_done;
        case 983: wr32(RA0 + b2, (uint32_t)c->fpr[rD][0]); goto x_done;
        case 1014: { uint32_t base = (RA0 + b2) & ~31u; for (int k = 0; k < 32; ++k) wr8(base + k, 0); } goto x_done;
        case 598: case 854: case 278: case 54: case 86: case 982: case 246: goto x_done;
        case 19: { uint32_t v = 0; for (int f = 0; f < 8; ++f) v |= cr_nib(c, f) << (28 - 4 * f); g[rD] = v; } goto x_done;
        case 144: { unsigned crm = (w >> 12) & 0xFF; for (int f = 0; f < 8; ++f) if (crm & (0x80 >> f)) cr_set_nib(c, f, (g[rD] >> (28 - 4 * f)) & 15); } goto x_done;
        case 339: case 467: {
            unsigned spr = ((w >> 16) & 31) | (((w >> 11) & 31) << 5);
            int mf = xo10 == 339;
            uint32_t* p = 0;
            if (spr == 1) { if (mf) g[rD] = c->xer; else xer_set(c, g[rD]); goto x_done; }
            if (spr == 8) p = &c->lr; else if (spr == 9) p = &c->ctr;
            else if (spr >= 912 && spr <= 919) p = &c->gqr[spr - 912];
            else if (spr >= 896 && spr <= 903) p = &c->gqr[spr - 896];
            if (!p) { g_unknown = 1; return; }
            if (mf) g[rD] = *p; else *p = g[rD];
            goto x_done;
        }
        default: break;
        }
        switch (xo9) {
        case 266: g[rD] = a + b2; if (oe) set_ov(c, ((~(a ^ b2)) & (a ^ g[rD])) >> 31); goto arith_rc;
        case 40: g[rD] = b2 - a; if (oe) set_ov(c, (((a ^ b2)) & (b2 ^ g[rD])) >> 31); goto arith_rc;
        case 104: g[rD] = (uint32_t)(-(int64_t)(int32_t)a); if (oe) set_ov(c, a == 0x80000000u); goto arith_rc;
        case 235: { int64_t p = (int64_t)(int32_t)a * (int32_t)b2; g[rD] = (uint32_t)p; if (oe) set_ov(c, p != (int32_t)p); goto arith_rc; }
        case 75: g[rD] = (uint32_t)((uint64_t)((int64_t)(int32_t)a * (int32_t)b2) >> 32); goto arith_rc;
        case 11: g[rD] = (uint32_t)(((uint64_t)a * b2) >> 32); goto arith_rc;
        case 491: { int32_t q = 0; int32_t x = (int32_t)a, y = (int32_t)b2;
                    if (y != 0) q = (x == INT32_MIN && y == -1) ? x : x / y;
                    g[rD] = (uint32_t)q; if (oe) set_ov(c, y == 0 || (x == INT32_MIN && y == -1)); goto arith_rc; }
        case 459: g[rD] = b2 == 0 ? 0 : a / b2; if (oe) set_ov(c, b2 == 0); goto arith_rc;
        case 10: { uint64_t r = (uint64_t)a + b2; g[rD] = (uint32_t)r; set_ca(c, r >> 32); goto arith_rc; }
        case 8: { uint64_t r = (uint64_t)(uint32_t)~a + b2 + 1; g[rD] = (uint32_t)r; set_ca(c, r >> 32); goto arith_rc; }
        case 138: { uint64_t r = (uint64_t)a + b2 + get_ca(c); g[rD] = (uint32_t)r; set_ca(c, r >> 32); goto arith_rc; }
        case 136: { uint64_t r = (uint64_t)b2 + (uint32_t)~a + get_ca(c); g[rD] = (uint32_t)r; set_ca(c, r >> 32); goto arith_rc; }
        case 202: { uint64_t r = (uint64_t)a + get_ca(c); g[rD] = (uint32_t)r; set_ca(c, r >> 32); goto arith_rc; }
        case 200: { uint64_t r = (uint64_t)(uint32_t)~a + get_ca(c); g[rD] = (uint32_t)r; set_ca(c, r >> 32); goto arith_rc; }
        case 234: { uint64_t r = (uint64_t)a + 0xFFFFFFFFull + get_ca(c); g[rD] = (uint32_t)r; set_ca(c, r >> 32); goto arith_rc; }
        case 232: { uint64_t r = (uint64_t)(uint32_t)~a + 0xFFFFFFFFull + get_ca(c); g[rD] = (uint32_t)r; set_ca(c, r >> 32); goto arith_rc; }
        default: g_unknown = 1; return;
        }
    arith_rc:
        if (rc) cr_rc(c, g[rD]);
        goto x_done;
    logic_rc:
        if (rc) cr_rc(c, g[rA]);
    x_done:
        break;
    }
    default: g_unknown = 1; return;
    }
    c->pc = next;
}

void helper(Ctx* c, uint32_t w, uint32_t pc) { ++g_helper_calls; step(c, w, pc); }

// ---------------------------------------------------------------- reference run
static int in_sorted(const uint32_t* a, int n, uint32_t v) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) { int m = (lo + hi) / 2; if (a[m] == v) return 1; if (a[m] < v) lo = m + 1; else hi = m - 1; }
    return 0;
}
enum { STOP_RET = 1, STOP_OUT = 2, STOP_BUDGET = 3, STOP_STEPS = 4, STOP_UNKNOWN = 5 };
static uint64_t g_interp_steps;
static uint8_t g_cov[N_PCS];
static int pc_index(uint32_t v) {
    int lo = 0, hi = N_PCS - 1;
    while (lo <= hi) { int m = (lo + hi) / 2; if (PCS[m] == v) return m; if (PCS[m] < v) lo = m + 1; else hi = m - 1; }
    return -1;
}
static int interp_run(Ctx* c, long max_steps) {
    for (long n = 0; n < max_steps; ++n) {
        uint32_t pc = c->pc;
        if (pc == SENTINEL) return STOP_RET;
        if (!in_sorted(PCS, N_PCS, pc)) return STOP_OUT;
        if (in_sorted(HEADERS, N_HEADERS, pc)) { if (--c->budget < 0) return STOP_BUDGET; }
        uint32_t w = rd32(pc);
        g_cov[pc_index(pc)] = 1;
        c->reason = 0;
        step(c, w, pc);
        ++g_interp_steps;
        if (g_unknown) return STOP_UNKNOWN;
        if (c->reason == 0x100) {   // call to c->pc
            c->reason = 0;
            uint32_t op = w >> 26, xo = (w >> 1) & 0x3FF;
            int direct = op == 18 || op == 16;
            if (!(direct && in_sorted(ENTRIES, N_ENTRIES, c->pc))) ext_call(c, c->pc);
            (void)xo;
        }
    }
    return STOP_STEPS;
}

// ---------------------------------------------------------------- state generation and comparison
static uint64_t rng_s;
static uint32_t rnd(void) { rng_s ^= rng_s << 13; rng_s ^= rng_s >> 7; rng_s ^= rng_s << 17; return (uint32_t)(rng_s >> 11); }
static uint32_t rnd_ptr(void) { return WIN_A + ((rnd() % (WIN_A_SIZE - 0x1000)) & ~3u); }
static uint32_t rnd_word(void) {
    switch (rnd() % 10) {
    case 0: case 1: case 2: case 3: return rnd_ptr();
    case 4: case 5: { float f = (float)((int32_t)(rnd() % 20001) - 10000) / 64.0f; return FB(f); }
    case 6: case 7: return rnd() % 16;
    case 8: return rnd() % 300;
    default: return rnd();
    }
}
static double rnd_double(void) {
    static const double edge[] = {2147483647.0, 2147483647.5, 2147483648.0, 2147483648.5, -2147483648.0, -2147483648.5,
                                  -2147483649.0, -2147483647.5, 0.5, 1.5, 2.5, -0.5, -1.5, -2.5, 4294967296.0, 1e300,
                                  -1e300, 4.9e-324, -4.9e-324, 2.2250738585072009e-308, 1.1754943508222875e-38,
                                  9.223372036854775807e18, -9.3e18, 0.25, 0.9999999999999999};
    switch (rnd() % 16) {
    case 12: return edge[rnd() % (sizeof edge / sizeof edge[0])];
    case 13: { uint64_t b = ((uint64_t)rnd() << 32) | rnd(); if (rnd() & 1) b &= 0x800FFFFFFFFFFFFFull; return D(b); }   // any / denormal
    case 14: return D(((uint64_t)rnd() << 32) | rnd());
    case 15: return (double)((int32_t)rnd() >> (rnd() % 24)) + (double)(rnd() % 4) * 0.25;
    case 0: return 0.0;
    case 1: return -0.0;
    case 2: return (double)(float)((int32_t)rnd() % 100000) / 3.0;
    case 3: return (double)F(rnd());
    case 4: return 1.0;
    case 5: return (rnd() & 1) ? INFINITY : -INFINITY;
    case 6: return (rnd() % 8) ? (double)(float)(rnd() % 1000) / 7.0 : NAN;
    default: return (double)(float)(((int32_t)(rnd() % 2000001) - 1000000) / 1024.0);
    }
}
static void gen_state(Ctx* c, uint8_t* mem, uint32_t entry) {
    memset(c, 0, sizeof *c);
    for (int r = 0; r < 32; ++r) c->gpr[r] = rnd_word();
    c->gpr[1] = WIN_S + WIN_S_SIZE / 2 - 8 * (rnd() % 64);
    c->gpr[2] = WIN_A + 0x8000; c->gpr[13] = WIN_A + 0x10000;
    for (int r = 0; r < 32; ++r) {
        double d0 = rnd_double(), d1 = rnd_double();
        if (rnd() % 3 == 0) d1 = d0;
        c->fpr[r][0] = B(d0); c->fpr[r][1] = B(d1);
    }
    static const int64_t vals[] = {-5, 0, 7, (int64_t)0xFFFFFFFF00000000ull, 0x100000000ll, -1, 1, 123456};
    for (int f = 0; f < 8; ++f) { c->crv[f] = vals[rnd() % 8]; c->crso[f] = rnd() % 3; }
    c->xer = (rnd() & 0xE0000000u) | (rnd() & 0x7F);
    c->lr = SENTINEL;
    c->ctr = (rnd() & 1) ? rnd() % 40 : rnd_word();
    c->budget = 20 + rnd() % 600;
    static const uint32_t gq[8] = {0, 0, 0x40004, 0x50005, 0x60006, 0x70007, 0, 0};
    for (int q = 0; q < 8; ++q) c->gqr[q] = gq[q];
    if (rnd() % 8 == 0) c->gqr[rnd() % 8] = (rnd() & 0x3F073F07u);
    c->fpscr = rnd() & 3;   // RN: fctiw
    c->pc = entry;
    for (uint32_t a = 0; a < WIN_A_SIZE; a += 4) { uint32_t v = __builtin_bswap32(rnd_word()); memcpy(mem + WIN_A + a, &v, 4); }
    for (uint32_t a = 0; a < WIN_S_SIZE; a += 4) { uint32_t v = __builtin_bswap32(rnd_word()); memcpy(mem + WIN_S + a, &v, 4); }
}

// The last 1 MiB past 4 GiB aliases the first 1 MiB (same shared pages), so a multi-word access that wraps the
// 32-bit guest address space lands where the interpreter's wrapped address does.
static uint8_t* new_arena(void) {
    uint8_t* p = mmap(0, ARENA, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON | MAP_NORESERVE, -1, 0);
    if (p == MAP_FAILED) { perror("mmap arena"); exit(2); }
    char name[64];
    snprintf(name, sizeof name, "/nxa64_%d_%p", (int)getpid(), (void*)p);
    int fd = shm_open(name, O_RDWR | O_CREAT | O_EXCL, 0600);
    if (fd < 0) { perror("shm_open"); exit(2); }
    shm_unlink(name);
    if (ftruncate(fd, 1u << 20)) { perror("ftruncate"); exit(2); }
    if (mmap(p, 1u << 20, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED ||
        mmap(p + ((uint64_t)1 << 32), 1u << 20, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED, fd, 0) == MAP_FAILED) {
        perror("mmap alias"); exit(2);
    }
    close(fd);
    return p;
}

static uint8_t* g_text; static size_t g_text_n;
static void load_text(uint8_t* mem) { memcpy(mem + 0x02000020u, g_text, g_text_n); }

static int compare_mem(uint8_t* a, uint8_t* b, uint32_t* where) {
    size_t pg = (size_t)getpagesize();
    static char* va; static char* vb;
    size_t npages = ARENA / pg;
    if (!va) { va = malloc(npages); vb = malloc(npages); }
    if (mincore(a, ARENA, va) || mincore(b, ARENA, vb)) { perror("mincore"); exit(2); }
    static uint8_t zero[65536];
    for (size_t k = 0; k < npages; ++k) {
        int ia = va[k] & 1, ib = vb[k] & 1;
        if (!ia && !ib) continue;
        const uint8_t* pa = ia ? a + k * pg : zero;
        const uint8_t* pb = ib ? b + k * pg : zero;
        if (memcmp(pa, pb, pg)) {
            for (size_t o = 0; o < pg; ++o) if (pa[o] != pb[o]) { *where = (uint32_t)(k * pg + o); break; }
            return 1;
        }
    }
    return 0;
}

static int compare_ctx(const Ctx* a, const Ctx* b, char* what, size_t n) {
    for (int r = 0; r < 32; ++r) if (a->gpr[r] != b->gpr[r]) { snprintf(what, n, "r%d %08x vs %08x", r, a->gpr[r], b->gpr[r]); return 1; }
    for (int r = 0; r < 32; ++r) for (int l = 0; l < 2; ++l)
        if (a->fpr[r][l] != b->fpr[r][l]) { snprintf(what, n, "f%d.%d %016llx vs %016llx", r, l, (unsigned long long)a->fpr[r][l], (unsigned long long)b->fpr[r][l]); return 1; }
    for (int f = 0; f < 8; ++f) {
        if (a->crso[f] != b->crso[f] || (!(a->crso[f] & 0x10) && a->crv[f] != b->crv[f])) {
            snprintf(what, n, "cr%d %llx/%x vs %llx/%x", f, (unsigned long long)a->crv[f], a->crso[f], (unsigned long long)b->crv[f], b->crso[f]);
            return 1;
        }
    }
#define CK(field) if (a->field != b->field) { snprintf(what, n, #field " %llx vs %llx", (unsigned long long)a->field, (unsigned long long)b->field); return 1; }
    CK(xer) CK(lr) CK(ctr) CK(pc) CK(budget) CK(raw)
    for (int q = 0; q < 8; ++q) CK(gqr[q])
    return 0;
}

typedef uint32_t (*EnterFn)(Ctx*, void*);

int main(int argc, char** argv) {
    if (argc < 5) { fprintf(stderr, "usage: host blob.bin text.bin syms.txt seeds [entry_hex]\n"); return 2; }
    {
        FILE* sy = fopen(argv[3], "r");
        char name[128]; unsigned long long off;
        if (!sy) return 2;
        while (fscanf(sy, "%llx %*s %127s", &off, name) == 2) {
            if (!strcmp(name, "nxa_enter")) ENTER_OFF = off;
            if (!strncmp(name, "fn_", 3)) {
                uint32_t e = (uint32_t)strtoul(name + 3, 0, 16);
                for (int k = 0; k < N_ENTRIES; ++k) if (ENTRIES[k] == e) { ENTRY_OFF[k] = off; ENTRY_FOUND[k] = 1; }
            }
        }
        fclose(sy);
        for (int k = 0; k < N_ENTRIES; ++k) if (!ENTRY_FOUND[k]) { fprintf(stderr, "no symbol for %08X\n", ENTRIES[k]); return 2; }
    }
    FILE* f = fopen(argv[1], "rb");
    size_t size = 8u << 20;
    uint8_t* code = mmap(0, size, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANON | MAP_JIT, -1, 0);
    if (!f || code == MAP_FAILED) return 2;
    static uint8_t buf[8 << 20];
    size_t n = fread(buf, 1, sizeof buf, f);
    fclose(f);
    pthread_jit_write_protect_np(0); memcpy(code, buf, n); pthread_jit_write_protect_np(1);
    sys_icache_invalidate(code, n);
    if (getenv("NXA_TRACE")) fprintf(stderr, "code base %p\n", (void*)code);
    FILE* t = fopen(argv[2], "rb");
    if (!t) return 2;
    g_text = malloc(64u << 20); g_text_n = fread(g_text, 1, 64u << 20, t); fclose(t);
    int seeds = atoi(argv[4]);
    uint32_t only = argc > 5 ? (uint32_t)strtoul(argv[5], 0, 16) : 0;
    EnterFn enter = (EnterFn)(void*)(code + ENTER_OFF);
    int bad_total = 0;
    for (int e = 0; e < N_ENTRIES; ++e) {
        if (only && ENTRIES[e] != only) continue;
        int bad = 0, stops[8] = {0}, resumed = 0, nativeonly = 0;
        uint64_t steps0 = 0, steps1 = 0;
        g_ext_calls = g_helper_calls = 0;
        for (int s = 0; s < seeds; ++s) {
            rng_s = 0x9E3779B97F4A7C15ull ^ ((uint64_t)ENTRIES[e] << 20) ^ (uint64_t)(s + 1) * 0xD1B54A32D192ED03ull;
            uint8_t* ma = new_arena();
            uint8_t* mb = new_arena();
            Ctx c0; gen_state(&c0, ma, ENTRIES[e]);
            memcpy(mb + WIN_A, ma + WIN_A, WIN_A_SIZE);
            memcpy(mb + WIN_S, ma + WIN_S, WIN_S_SIZE);
            load_text(ma); load_text(mb);
            Ctx ref = c0, nat = c0;
            // reference
            g_mem = ma; g_unknown = 0;
            uint64_t st = g_interp_steps;
            int sr = interp_run(&ref, 2000000);
            steps0 += g_interp_steps - st;
            stops[sr]++;
            // the reference hit its step cap (e.g. a zoo mtlr / blr loop): the native side cannot stop at the same
            // instruction, so the seed is not comparable; counted under "steps" and skipped
            if (sr == STOP_STEPS) { munmap(ma, ARENA); munmap(mb, ARENA); continue; }
            if (sr == STOP_UNKNOWN) { fprintf(stderr, "unknown form at %08x (%08x)\n", ref.pc, rd32(ref.pc)); bad++; munmap(ma, ARENA); munmap(mb, ARENA); continue; }
            // native, then the interpreter from wherever it left the tier
            g_mem = mb; g_unknown = 0;
            nat.base = (uint64_t)mb; nat.helper = (uint64_t)(void*)helper; nat.extcall = (uint64_t)(void*)ext_call;
            uint32_t reason = enter(&nat, code + ENTRY_OFF[e]);
            int sn;
            if (reason == 1) sn = STOP_BUDGET;
            else {
                st = g_interp_steps;
                sn = interp_run(&nat, 2000000);
                if (g_interp_steps != st) resumed++; else nativeonly++;
                steps1 += g_interp_steps - st;
            }
            nat.base = ref.base; nat.saved_sp = ref.saved_sp; nat.helper = ref.helper; nat.extcall = ref.extcall; nat.reason = ref.reason;
            char what[160] = "";
            uint32_t where = 0;
            int d = sn != sr ? (snprintf(what, sizeof what, "stop %d vs %d", sr, sn), 1) : compare_ctx(&ref, &nat, what, sizeof what);
            int dm = d ? 0 : compare_mem(ma, mb, &where);
            if ((d || dm) && getenv("NXA_TRACE")) {
                static ExtRec ra[4096], rb2[4096];
                int na, nb;
                // rerun both with ext-call recording
                uint8_t* m1 = new_arena(); uint8_t* m2 = new_arena();
                rng_s = 0x9E3779B97F4A7C15ull ^ ((uint64_t)ENTRIES[e] << 20) ^ (uint64_t)(s + 1) * 0xD1B54A32D192ED03ull;
                Ctx k0; gen_state(&k0, m1, ENTRIES[e]);
                memcpy(m2 + WIN_A, m1 + WIN_A, WIN_A_SIZE); memcpy(m2 + WIN_S, m1 + WIN_S, WIN_S_SIZE);
                load_text(m1); load_text(m2);
                Ctx k1 = k0, k2 = k0;
                g_mem = m1; g_rec = ra; g_nrec = 0; interp_run(&k1, 2000000); na = g_nrec;
                g_mem = m2; g_rec = rb2; g_nrec = 0;
                k2.base = (uint64_t)m2; k2.helper = (uint64_t)(void*)helper; k2.extcall = (uint64_t)(void*)ext_call;
                if (enter(&k2, code + ENTRY_OFF[e]) != 1) interp_run(&k2, 2000000);
                nb = g_nrec; g_rec = 0;
                int k = 0;
                while (k < na && k < nb && !memcmp(&ra[k], &rb2[k], sizeof ra[k])) ++k;
                fprintf(stderr, "  trace: ext calls ref %d native %d, first difference at #%d\n", na, nb, k);
                if (k < na && k < nb) {
                    fprintf(stderr, "   ref: tgt %08x lr %08x f1 %016llx", ra[k].target, ra[k].lr, (unsigned long long)ra[k].f1);
                    for (int r = 0; r < 13; ++r) fprintf(stderr, " r%d=%08x", r, ra[k].r[r]);
                    fprintf(stderr, "\n   nat: tgt %08x lr %08x f1 %016llx", rb2[k].target, rb2[k].lr, (unsigned long long)rb2[k].f1);
                    for (int r = 0; r < 13; ++r) fprintf(stderr, " r%d=%08x", r, rb2[k].r[r]);
                    fprintf(stderr, "\n");
                }
                munmap(m1, ARENA); munmap(m2, ARENA);
            }
            if (d || dm) {
                if (dm && bad < 4) fprintf(stderr, "  mem@%08x ref %02x%02x%02x%02x native %02x%02x%02x%02x\n", where, ma[where], ma[where + 1], ma[where + 2], ma[where + 3], mb[where], mb[where + 1], mb[where + 2], mb[where + 3]);
                if (bad < 4) fprintf(stderr, "MISMATCH fn %08X seed %d: %s%s mem@%08x (ref pc %08x stop %d, native reason %u)\n", ENTRIES[e], s,
                                     what, dm ? " memory" : "", where, ref.pc, sr, reason);
                bad++;
            }
            munmap(ma, ARENA); munmap(mb, ARENA);
        }
        printf("fn %08X seeds %d mismatches %d | ref stops ret %d out %d budget %d steps %d | resumed %d native-only %d | ref instr %llu, interp after native %llu | ext %llu helper %llu\n",
               ENTRIES[e], seeds, bad, stops[1], stops[2], stops[3], stops[4], resumed, nativeonly,
               (unsigned long long)steps0, (unsigned long long)steps1, (unsigned long long)g_ext_calls, (unsigned long long)g_helper_calls);
        bad_total += bad;
    }
    {
        FILE* cf = fopen("coverage.txt", "w");
        for (int k = 0; k < N_PCS; ++k) if (g_cov[k]) fprintf(cf, "%08X\n", PCS[k]);
        fclose(cf);
    }
    printf("TOTAL mismatches %d\n", bad_total);
    return bad_total ? 1 : 0;
}
