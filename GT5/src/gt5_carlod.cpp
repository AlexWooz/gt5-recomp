// Car detail: how far away GT5 switches the cars to their simpler models (research: wip_v0102\carlod\NOTES.md).
//
// PS3_CAR_DETAIL      percent of the game's switching distance for the cars' level of detail: 100 = the game,
//                     50 = every car switches to its simpler models at half the distance (less work for the
//                     processor), 200 = at twice the distance (more detail). Accepted 25..400. Unset (or 100):
//                     nothing here touches the game, no hook is put in. Follows the settings registry, so the
//                     in-game menu (Performance page, menu\gt5_menu_ui.cpp) can change it during a race.
// GT5_CARLOD_PROBE=1  test only: wraps from the start and logs, every 600 car draws, the game's two level-of-detail
//                     numbers and the small-car factor as the game set them, the draws of each kind and the thread
//                     that drew them.
//
// How GT5 picks a car's detail (Europe 1.00 addresses; wip_v0102\carlod\NOTES.md has the evidence):
// - A model (PDIGraphics::ModelSet) is a small program. Its level-of-detail command holds a bounding sphere and,
//   usually, a list of thresholds. The interpreter (0x010315B4, run on the PPU while the car is drawn) measures
//   how big the sphere looks on screen: centre and centre + 1 m (up, in view space) through the projection
//   matrix (0x00CC70F8), times the radius, times 1000. So the size follows the distance and the field of view.
// - With thresholds, 0x00953108 picks the level from K * 0.2 * size; without, 0x0095319C compares the size
//   with T, T/2, T/4. K and T are two words of PDIGraphics' render state (state+0x14, state+0x10; 0x0193BF90 on
//   Europe 1.00). The game sets them for every view from the track's environment setting ("lod": discreteBase,
//   base) and the view's height on screen: K = 100 h / discreteBase, T = base * discreteBase / (100 h).
// - Each car also asks "am I small on screen?" (0x002F6278): the same size measure, times a factor of 25 (a
//   CarGraphics global, +4; 0x018F01F4 on Europe 1.00) and 100 h, under 1.0 = small: then its extra parts are not
//   drawn.
// Here the cars' render calls are wrapped (GTRender::CarGraphics::Impl::CallNormalRender, ...WithWheels,
// CallShadowRender, CallReflectRender: vtable slot 0, the render). Around each call K is multiplied and T and
// the small-car factor are divided / multiplied so that every car looks PS3_CAR_DETAIL percent as big to the
// level picker, then the game's values are put back. Only the cars change: the track's own models and the view
// are untouched. Every address is found by code pattern (two code shapes: the 1.00 / Asia 2.01 builds read the
// words through the TOC, the 2.1x updates through absolute addresses); checked on Europe 1.00, Asia 1.00 and
// 2.01, Europe 2.11 and 2.17 by tools\static_check.py. What isn't found is logged and left alone.
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ppu_context.h"

extern "C" unsigned char* vm_base;
extern "C" void ps3_on_loaded(void (*fn)(void));
extern "C" void ppu_register_function(uint64_t addr, void (*fn)(ppu_context*));
extern "C" PPU_THREAD_LOCAL void (*g_trampoline_fn)(void*);
// The settings registry (ps3recomp runtime/settings/gt5_settings.h).
extern "C" double gt5_setting_float(const char* key, double if_unset);
extern "C" void gt5_settings_on_change(const char* key,
                                       void (*fn)(const char* key, const char* old_value, const char* new_value, void* user),
                                       void* user);

// The lifted function table (generated/ppu_recomp_table.cpp): guest address -> lifted function.
struct gt5_func_entry {
    uint64_t addr;
    void (*func)(ppu_context*);
    const char* name;
};
extern "C" const gt5_func_entry function_table[];
extern "C" const uint64_t function_table_count;

namespace {

const uint32_t kImageLo = 0x00010000;
const uint32_t kImageHi = 0x02000000;

uint32_t rd32(uint32_t ea)
{
    uint32_t v;
    memcpy(&v, vm_base + ea, 4);
    return __builtin_bswap32(v);
}

void wr32(uint32_t ea, uint32_t v)
{
    v = __builtin_bswap32(v);
    memcpy(vm_base + ea, &v, 4);
}

float rdf(uint32_t ea)
{
    const uint32_t u = rd32(ea);
    float f;
    memcpy(&f, &u, 4);
    return f;
}

void wrf(uint32_t ea, float f)
{
    uint32_t u;
    memcpy(&u, &f, 4);
    wr32(ea, u);
}

int32_t s16(uint32_t w) { return (int16_t)(w & 0xFFFF); }

bool in_image(uint32_t ea) { return ea >= kImageLo && ea < kImageHi && !(ea & 3); }

// The first aligned word at or after `from` holding `value`, or 0.
uint32_t find_word(uint32_t value, uint32_t from)
{
    const uint32_t be = __builtin_bswap32(value);
    for (uint32_t ea = (from + 3) & ~3u; ea < kImageHi; ea += 4) {
        uint32_t w;
        memcpy(&w, vm_base + ea, 4);
        if (w == be) return ea;
    }
    return 0;
}

// The vtables ({0, type information, slots...}) of the class with this C++ type name. The byte before the name
// is not checked: GT5 packs some names right after other data (GTCourse's EnvironmentParameterInterface is one).
int find_vtables(const char* name, uint32_t* out, int max)
{
    const size_t len = strlen(name) + 1;   // with its terminating zero
    const unsigned char* lo = vm_base + kImageLo;
    const unsigned char* hi = vm_base + kImageHi;
    int n = 0;
    for (const unsigned char* p = lo; p + len <= hi; p++) {
        p = (const unsigned char*)memchr(p, name[0], (size_t)(hi - p));
        if (!p || p + len > hi) break;
        if (memcmp(p, name, len) != 0) continue;
        const uint32_t name_ea = (uint32_t)(p - vm_base);
        for (uint32_t h = find_word(name_ea, kImageLo); h; h = find_word(name_ea, h + 4)) {
            const uint32_t ti = h - 4;
            if (!rd32(ti)) continue;
            for (uint32_t v = find_word(ti, kImageLo); v; v = find_word(ti, v + 4))
                if (rd32(v - 4) == 0 && n < max) out[n++] = v - 4;
        }
    }
    return n;
}

int count_words(uint32_t value)
{
    int n = 0;
    for (uint32_t ea = find_word(value, kImageLo); ea; ea = find_word(value, ea + 4)) n++;
    return n;
}

struct Pat {
    uint32_t value, mask;
};
const uint32_t F = 0xFFFFFFFFu, H = 0xFFFF0000u;

// Where `pat` occurs in the image: the number of places, the first in *at.
int find_code(const Pat* pat, int n, uint32_t* at)
{
    int hits = 0;
    for (uint32_t ea = kImageLo; ea + 4 * n <= kImageHi; ea += 4) {
        if ((rd32(ea) & pat[0].mask) != pat[0].value) continue;
        int k = 1;
        while (k < n && (rd32(ea + 4 * k) & pat[k].mask) == pat[k].value) k++;
        if (k < n) continue;
        if (!hits) *at = ea;
        hits++;
    }
    return hits;
}

// The target of "bl" at ea, or 0.
uint32_t bl_target(uint32_t ea)
{
    const uint32_t w = rd32(ea);
    if ((w & 0xFC000003u) != 0x48000001u) return 0;
    int32_t off = (int32_t)(w & 0x03FFFFFCu);
    if (off & 0x02000000) off -= 0x04000000;
    return ea + off;
}

// Does the code at `code` call (bl) into the function that holds `inside` within its first n instructions? A call
// counts when no blr sits between its target and `inside`.
bool calls_into(uint32_t code, int n, uint32_t inside)
{
    for (int i = 0; i < n; i++) {
        const uint32_t t = bl_target(code + 4 * i);
        if (!t || t > inside || inside - t >= 0x200) continue;
        bool blr = false;
        for (uint32_t ea = t; ea < inside && !blr; ea += 4) blr = rd32(ea) == 0x4E800020u;
        if (!blr) return true;
    }
    return false;
}

// ---- The code shapes (Europe 1.00 addresses in the comments) ---------------------------------------------------

// The default level picker (0x0095319C): lwz r9,D(r2) | lis r9,HI; li r3,0; lfs f13,0x10(r9) | LO(r9); fcmpu cr7,f13,f1
const Pat kTPickToc[] = {{0x81220000u, H}, {0x38600000u, F}, {0xC1A90010u, F}, {0xFF8D0800u, F}};
const Pat kTPickAbs[] = {{0x3D200000u, H}, {0x38600000u, F}, {0xC1A90000u, H}, {0xFF8D0800u, F}};
// The threshold-list picker (0x00953108): ...; slwi r5,r5,2; (lfs); mr r4,r3; srawi r5,r5,2; lfs f0|f13,0x14(r9)|LO(r9)
const Pat kKPickToc[] = {{0x81220000u, H}, {0x54A5103Au, F}, {0xC1A20000u, H}, {0x7C641B78u, F}, {0x7CA51670u, F},
                         {0xC0090014u, F}};
const Pat kKPickAbs[] = {{0x3D200000u, H}, {0x54A5103Au, F}, {0x7C641B78u, F}, {0x7CA51670u, F}, {0xC1A90000u, H}};
// The small-car test (0x002F636C): the factor is lfs f13,4(r9) after lwz r9,G(r2) | lfs f0,LO(r9) after lis r9,HI
const Pat kSmallToc[] = {{0x81220000u, H}, {0xC1820000u, H}, {0x38000001u, F}, {0xC00B0000u, F}, {0xEC210032u, F},
                         {0xC1A90004u, F}, {0xEC210372u, F}, {0xEC2107F2u, F}, {0xFF816000u, F}};
const Pat kSmallAbs[] = {{0x3D200000u, H}, {0x38000001u, F}, {0xC1AB0000u, F}, {0xEC210372u, F}, {0xC0090000u, H},
                         {0x3D200000u, H}, {0xEC210032u, F}, {0xC0090000u, H}, {0xEC2107F2u, F}, {0xFF810000u, F}};
#define N_OF(a) ((int)(sizeof(a) / sizeof((a)[0])))

// The car render calls wrapped: their vtable slot 0 is render(view).
const int kCalls = 4;
const char* const kCallName[kCalls] = {
    "N8GTRender11CarGraphics4Impl16CallNormalRenderE",
    "N8GTRender11CarGraphics4Impl26CallNormalRenderWithWheelsE",
    "N8GTRender11CarGraphics4Impl16CallShadowRenderE",
    "N8GTRender11CarGraphics4Impl17CallReflectRenderE",
};
const char* const kCallShort[kCalls] = {"normal", "wheels", "shadow", "reflect"};

uint32_t s_opd[kCalls];                    // the render's function descriptor, 0 = not wrapped
uint32_t s_code[kCalls];
void (*s_render[kCalls])(ppu_context*);
int s_calls_found;
uint32_t s_k, s_t;                         // the two level-of-detail words (state+0x14, state+0x10), 0 = not found
uint32_t s_small;                          // the small-car factor (CarGraphics globals +4), 0 = not found
const char* s_how = "";                    // "toc" / "absolute"
float s_mult = 1.0f;                       // PS3_CAR_DETAIL / 100
bool s_wrapped;
bool s_probe;
thread_local int t_depth;                  // render calls inside render calls are left to the outer one

// The two LOD words, by the pickers' code. False when they aren't found exactly once.
bool find_lod_words()
{
    uint32_t ta = 0, tb = 0, ka = 0, kb = 0;
    const int nta = find_code(kTPickToc, N_OF(kTPickToc), &ta), ntb = find_code(kTPickAbs, N_OF(kTPickAbs), &tb);
    const int nka = find_code(kKPickToc, N_OF(kKPickToc), &ka), nkb = find_code(kKPickAbs, N_OF(kKPickAbs), &kb);
    if (nta == 1 && nka == 1 && !ntb && !nkb) {
        // Through the engine's TOC: the descriptor of the ModelSet::Callback slot that calls the default picker.
        uint32_t vts[4];
        const int nvt = find_vtables("N11PDIGraphics8ModelSet8CallbackE", vts, 4);
        uint32_t toc = 0;
        for (int v = 0; v < nvt && !toc; v++)
            for (int i = 0; i < 48 && !toc; i++) {
                const uint32_t opd = rd32(vts[v] + 8 + 4 * i);
                if (!in_image(opd) || !in_image(rd32(opd))) break;
                for (int k = 0; k < 8 && !toc; k++)
                    if (bl_target(rd32(opd) + 4 * k) == ta) toc = rd32(opd + 4);
            }
        if (!toc) return false;
        const uint32_t st_t = rd32(toc + s16(rd32(ta))), st_k = rd32(toc + s16(rd32(ka)));
        if (st_t != st_k || !in_image(st_t)) return false;
        s_t = st_t + 0x10;
        s_k = st_t + 0x14;
        s_how = "toc";
        return true;
    }
    if (ntb == 1 && nkb == 1 && !nta && !nka) {
        const uint32_t t = ((rd32(tb) & 0xFFFF) << 16) + s16(rd32(tb + 8));
        const uint32_t k = ((rd32(kb) & 0xFFFF) << 16) + s16(rd32(kb + 16));
        if (k != t + 4 || !in_image(t)) return false;
        s_t = t;
        s_k = k;
        s_how = "absolute";
        return true;
    }
    return false;
}

// The small-car factor; `normal_opd` = CallNormalRender's descriptor (its code calls the test directly, and its
// TOC is the game's).
bool find_small_factor(uint32_t normal_opd)
{
    uint32_t a = 0, b = 0;
    const int na = find_code(kSmallToc, N_OF(kSmallToc), &a), nb = find_code(kSmallAbs, N_OF(kSmallAbs), &b);
    if (na + nb != 1 || !normal_opd) return false;
    const uint32_t sig = na ? a : b;
    if (!calls_into(rd32(normal_opd), 0x400, sig)) return false;
    uint32_t f;
    if (na) {
        const uint32_t g = rd32(rd32(normal_opd + 4) + s16(rd32(sig)));
        f = g + 4;
    } else {
        f = ((rd32(sig) & 0xFFFF) << 16) + s16(rd32(sig + 16));
    }
    if (!in_image(f)) return false;
    s_small = f;
    return true;
}

// GT5_CARLOD_PROBE: a line every 600 car draws (at most 100 lines).
void probe_note(int i, float k, float t, float small)
{
    static int s_n[kCalls], s_total, s_lines;
    s_n[i]++;
    if (++s_total < 600 || s_lines >= 100) return;
    s_lines++;
    fprintf(stderr, "[carlod-probe] game K %.5g T %.5g small-car factor %.4g | x%.2f | draws: normal %d, wheels %d,"
                    " shadow %d, reflect %d | thread %p\n", k, t, small, s_mult, s_n[0], s_n[1], s_n[2], s_n[3],
            (void*)&t_depth);
    memset(s_n, 0, sizeof s_n);
    s_total = 0;
}

void car_render(int i, ppu_context* ctx)
{
    const float m = s_mult;                    // the menu can change it on another thread
    const bool outer = t_depth == 0;
    float k = 0.0f, t = 0.0f, small = 0.0f, k_w = 0.0f, t_w = 0.0f, small_w = 0.0f;
    if (outer && (m != 1.0f || s_probe)) {
        if (s_k) { k = rdf(s_k); t = rdf(s_t); }
        if (s_small) small = rdf(s_small);
        if (s_probe) probe_note(i, k, t, small);
        if (m != 1.0f) {
            // Every car looks m times as big to the level picker: K * m, T / m, the small-car factor * m.
            if (k > 0.0f && k < 1e30f) { k_w = k * m; wrf(s_k, k_w); }
            if (t > 0.0f && t < 1e30f) { t_w = t / m; wrf(s_t, t_w); }
            if (small > 0.0f && small < 1e30f) { small_w = small * m; wrf(s_small, small_w); }
        }
    }
    t_depth++;
    s_render[i](ctx);
    while (g_trampoline_fn) {
        void (*tf)(void*) = g_trampoline_fn;
        g_trampoline_fn = nullptr;
        tf(ctx);
    }
    t_depth--;
    // The game's values back, unless the game wrote new ones meanwhile.
    if (k_w != 0.0f && rdf(s_k) == k_w) wrf(s_k, k);
    if (t_w != 0.0f && rdf(s_t) == t_w) wrf(s_t, t);
    if (small_w != 0.0f && rdf(s_small) == small_w) wrf(s_small, small);
}

template <int I>
void car_render_n(ppu_context* ctx) { car_render(I, ctx); }
void (*const kWrap[kCalls])(ppu_context*) = {car_render_n<0>, car_render_n<1>, car_render_n<2>, car_render_n<3>};

// Reads PS3_CAR_DETAIL and, the first time it isn't 100, points the descriptors at the wrappers (one aligned word
// each: a render call on another thread sees the old or the new one). The wrappers stay once they are in; at 100
// they only run the game's render.
void carlod_refresh()
{
    double pc = gt5_setting_float("PS3_CAR_DETAIL", 100.0);
    if (!(pc == pc) || pc == 0.0) pc = 100.0;   // unset, empty or not a number: the game
    pc = pc < 25.0 ? 25.0 : (pc > 400.0 ? 400.0 : pc);
    const float m = (float)(pc / 100.0);
    static bool said_none;
    if (m == 1.0f && !s_wrapped && !s_probe) return;   // the game as it is
    if (!s_calls_found || !s_k) {
        if (!said_none) {
            said_none = true;
            fprintf(stderr, "[carlod] the cars' level of detail isn't found in this executable (render calls %d of %d,"
                            " level words %s): PS3_CAR_DETAIL ignored\n", s_calls_found, kCalls, s_k ? "found" : "not found");
        }
        return;
    }
    const bool changed = m != s_mult;
    s_mult = m;
    if (!s_wrapped) {
        for (int i = 0; i < kCalls; i++)
            if (s_opd[i]) wr32(s_opd[i], s_opd[i]);   // the descriptor's own address stands in for the function
        s_wrapped = true;
    }
    if (changed || s_probe)
        fprintf(stderr, "[carlod] car detail %.0f %%: cars switch to simpler models at %.2fx the game's distance"
                        " (render calls wrapped %d of %d; level words 0x%08X/0x%08X by %s; small-car factor %s0x%08X)\n",
                pc, m, s_calls_found, kCalls, s_k, s_t, s_how, s_small ? "" : "not found ", s_small);
}

void carlod_setting_changed(const char*, const char*, const char*, void*) { carlod_refresh(); }

void gt5_carlod_loaded()
{
    // Found once, when the game is loaded (code and the TOC are in the image already; the small-car factor's
    // value is only set by the game's start-up code, so it is read at each call, never here).
    const char* probe = getenv("GT5_CARLOD_PROBE");
    s_probe = probe && probe[0] == '1';
    uint32_t normal_opd = 0;
    for (int i = 0; i < kCalls; i++) {
        uint32_t vts[4];
        if (find_vtables(kCallName[i], vts, 4) != 1) continue;
        const uint32_t opd = rd32(vts[0] + 8);
        if (!in_image(opd) || !in_image(rd32(opd))) continue;
        const uint32_t code = rd32(opd);
        bool frame = false;
        for (int k = 0; k < 4; k++)
            if ((rd32(code + 4 * k) & 0xFFFF0000u) == 0xF8210000u) frame = true;   // stdu r1,-N(r1)
        if (!frame || count_words(opd) != 1) continue;                            // only this vtable uses it
        void (*fn)(ppu_context*) = nullptr;
        for (uint64_t f = 0; f < function_table_count; f++)
            if (function_table[f].addr == code) fn = function_table[f].func;
        if (!fn) continue;
        s_opd[i] = opd;
        s_code[i] = code;
        s_render[i] = fn;
        ppu_register_function(opd, kWrap[i]);   // nothing calls it until carlod_refresh points the descriptor here
        s_calls_found++;
        if (i == 0) normal_opd = opd;
    }
    if (!find_lod_words()) s_k = s_t = 0;
    find_small_factor(normal_opd);
    if (s_probe)
        fprintf(stderr, "[carlod-probe] render calls %s 0x%08X, %s 0x%08X, %s 0x%08X, %s 0x%08X; level words 0x%08X/0x%08X"
                        " (%s); small-car factor 0x%08X\n", kCallShort[0], s_code[0], kCallShort[1], s_code[1],
                kCallShort[2], s_code[2], kCallShort[3], s_code[3], s_k, s_t, s_how, s_small);
    carlod_refresh();
    gt5_settings_on_change("PS3_CAR_DETAIL", carlod_setting_changed, nullptr);
}

const int s_registered = (ps3_on_loaded(gt5_carlod_loaded), 0);

}  // namespace

// For the in-game menu: whether the car detail can be changed in this executable.
extern "C" int gt5_car_detail_found(void) { return s_calls_found && s_k ? 1 : 0; }
