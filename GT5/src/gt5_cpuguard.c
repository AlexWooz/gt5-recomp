/* gt5_cpuguard.c -- does this processor have what this gt5 was built for (GT5_CPU, CMakeLists.txt)?
 *
 * The game code is compiled for one processor level (avx2, avx-fma, avx, sse42); on a processor without
 * one of its instructions it used to stop at once with "illegal instruction" and no word. This file asks
 * the processor (cpuid) and the system (xgetbv: does it keep the AVX registers?) first, and when something
 * is missing says so in plain words and ends the game before any of that code has run.
 *
 * "Before any of that code": game code compiled for the level runs before main() too -- the startup
 * constructors of the lifted SPU jobs (spu_native_patch.py), spu_native.c and the PPU-native files, all
 * compiled with the level's flags, sit in .CRT$XCU (Windows) / .init_array (Linux). So the check is not in
 * main() but earlier:
 *   Windows  a C initializer in .CRT$XIY: the CRT runs .CRT$XI* (sorted by name, its own first: .CRT$XIAA,
 *            and a static UCRT's stdio at .CRT$XIC) before any .CRT$XC* (every C/C++ constructor), and
 *            nothing of the game's sits in .CRT$XI* or .CRT$XL* (checked on the 26 Nov build's objects).
 *            The main thread's dynamic thread_local initializers come after .CRT$XC*.
 *   Linux    constructor priority 101, the first a program may use: run before every constructor of
 *            default priority (the linker puts .init_array.101 first). Shared libraries (SDL2, FFmpeg)
 *            initialise before the program, with their own code.
 * This file and the CRT start-up before it are built for the baseline (x86-64, SSE2): it gets the gt5
 * target's own flags, never the level's (CMakeLists.txt gives it only GT5_CPU_LEVEL).
 *
 * CPUID alone never refuses. A hypervisor that masks CPUID but still runs the instructions (VMware EVC, KVM
 * with a named older CPU model, Hyper-V's compatibility mode) or a BIOS "Limit CPUID Maxval" hides leaf 7
 * or FMA from a PC that runs the game fine. So what CPUID leaves out is tried, once each: a tiny function
 * per feature, built with that feature (target attribute, never inlined, called only from the probe), run
 * where an illegal instruction is caught (SEH on Windows; a SIGILL handler with sigsetjmp on Linux). Only
 * a fault refuses. LZCNT is the exception that faults never: without it its bytes run as BSR, so its
 * probe checks the answer. An AVX probe faults also when the system doesn't keep the YMM registers.
 *
 * Log (stderr = GT5\logs\play.err): "[cpu] built for avx2; this processor has SSE4.1 SSE4.2 ..." on every
 * start (after "[cpu] ... CPUID does not list X, but it runs: carrying on" when a probe let it through);
 * when something is missing, "[cpu] ... lacks ...", a message box (Windows; none for PS3_WINDOW_NONE=1,
 * --prepare-shaders, --collect-shaders), and exit code 22.
 * GT5_CPU_GUARD=0: no check (as before). GT5_CPU_GUARD=sse42 | avx | avx-fma | avx2 | old: act as if the
 * processor had only what that level needs (old: not even SSE4.2), to see the message on any PC: no probe
 * then, it refuses. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#include <wchar.h>
#else
#include <unistd.h>
#include <signal.h>
#include <setjmp.h>
#endif

#ifndef GT5_CPU_LEVEL
#define GT5_CPU_LEVEL 3            /* CMakeLists.txt's default, avx2 */
#endif
#define GT5_CPU_EXIT 22            /* the game's own end: it has told the player (launcher: 0, 20, 21, 22) */

enum {
    GT5_CPU_SSSE3 = 1u << 0, GT5_CPU_SSE41 = 1u << 1, GT5_CPU_SSE42 = 1u << 2, GT5_CPU_POPCNT = 1u << 3,
    GT5_CPU_AVX = 1u << 4, GT5_CPU_FMA = 1u << 5, GT5_CPU_AVX2 = 1u << 6, GT5_CPU_BMI1 = 1u << 7,
    GT5_CPU_BMI2 = 1u << 8, GT5_CPU_MOVBE = 1u << 9, GT5_CPU_LZCNT = 1u << 10, GT5_CPU_F16C = 1u << 11,
    GT5_CPU_AVX512F = 1u << 12,
    GT5_CPU_AVX_OFF = 1u << 13     /* the processor has AVX, the system doesn't keep its registers */
};
static const char* const gt5_cpu_feature_name[] = {
    "SSSE3", "SSE4.1", "SSE4.2", "POPCNT", "AVX", "FMA", "AVX2", "BMI1", "BMI2", "MOVBE", "LZCNT", "F16C", "AVX-512",
    "(AVX off in the system)"
};
static const char* const gt5_cpu_level_name[] = { "sse42", "avx", "avx-fma", "avx2" };

/* ---- what the processor has ---- */
static void gt5_cpuid(unsigned leaf, unsigned sub, unsigned r[4])
{
#if defined(_MSC_VER) && !defined(__clang__)
    int v[4];
    __cpuidex(v, (int)leaf, (int)sub);
    r[0] = (unsigned)v[0]; r[1] = (unsigned)v[1]; r[2] = (unsigned)v[2]; r[3] = (unsigned)v[3];
#else
    __asm__ __volatile__("cpuid" : "=a"(r[0]), "=b"(r[1]), "=c"(r[2]), "=d"(r[3]) : "a"(leaf), "c"(sub));
#endif
}
/* XCR0, only where cpuid says the system has turned XSAVE on (else xgetbv is itself illegal) */
static unsigned long long gt5_xgetbv0(void)
{
#if defined(_MSC_VER) && !defined(__clang__)
    return _xgetbv(0);
#else
    unsigned lo, hi;
    __asm__ __volatile__("xgetbv" : "=a"(lo), "=d"(hi) : "c"(0));
    return (unsigned long long)hi << 32 | lo;
#endif
}
/* The GT5_CPU_* bits this processor and this system support. */
unsigned gt5_cpu_features(void)
{
    unsigned r[4], f = 0;
    gt5_cpuid(0, 0, r);
    const unsigned maxleaf = r[0];
    if (maxleaf < 1) return 0;
    gt5_cpuid(1, 0, r);
    const unsigned c1 = r[2];
    if (c1 & (1u << 9))  f |= GT5_CPU_SSSE3;
    if (c1 & (1u << 19)) f |= GT5_CPU_SSE41;
    if (c1 & (1u << 20)) f |= GT5_CPU_SSE42;
    if (c1 & (1u << 23)) f |= GT5_CPU_POPCNT;
    if (c1 & (1u << 22)) f |= GT5_CPU_MOVBE;
    unsigned b7 = 0;
    if (maxleaf >= 7) { gt5_cpuid(7, 0, r); b7 = r[1]; }
    if (b7 & (1u << 3)) f |= GT5_CPU_BMI1;
    if (b7 & (1u << 8)) f |= GT5_CPU_BMI2;
    gt5_cpuid(0x80000000u, 0, r);
    if (r[0] >= 0x80000001u) { gt5_cpuid(0x80000001u, 0, r); if (r[2] & (1u << 5)) f |= GT5_CPU_LZCNT; }
    /* AVX and everything on its registers: the processor's bit, and the system keeping XMM and YMM (XCR0 1, 2) */
    if (c1 & (1u << 28)) {
        const int os = (c1 & (1u << 27)) && (gt5_xgetbv0() & 6) == 6;
        if (!os) f |= GT5_CPU_AVX_OFF;
        else {
            f |= GT5_CPU_AVX;
            if (c1 & (1u << 12)) f |= GT5_CPU_FMA;
            if (c1 & (1u << 29)) f |= GT5_CPU_F16C;
            if (b7 & (1u << 5))  f |= GT5_CPU_AVX2;
            if ((b7 & (1u << 16)) && (gt5_xgetbv0() & 0xE6) == 0xE6) f |= GT5_CPU_AVX512F;
        }
    }
    return f;
}
/* What a level's code uses (CMakeLists.txt's flags; the runtime's -msse4.1 at every level). */
unsigned gt5_cpu_needs(int level)
{
    unsigned n = GT5_CPU_SSSE3 | GT5_CPU_SSE41 | GT5_CPU_SSE42 | GT5_CPU_POPCNT;
    if (level >= 1) n |= GT5_CPU_AVX;
    if (level >= 2) n |= GT5_CPU_FMA;
    if (level >= 3) n |= GT5_CPU_AVX2 | GT5_CPU_BMI1 | GT5_CPU_BMI2 | GT5_CPU_MOVBE | GT5_CPU_LZCNT;
    return n;
}
/* the names of the bits in m, in order, space separated */
void gt5_cpu_names(unsigned m, char* out, size_t n)
{
    size_t k = 0;
    out[0] = 0;
    for (unsigned i = 0; i < sizeof gt5_cpu_feature_name / sizeof gt5_cpu_feature_name[0]; i++) {
        if (!(m & (1u << i))) continue;
        const int w = snprintf(out + k, n - k, "%s%s", k ? " " : "", gt5_cpu_feature_name[i]);
        if (w < 0 || (size_t)w >= n - k) break;
        k += (size_t)w;
    }
}
/* The check, without its side effects: 0 when the processor has everything level needs, else 1 when the game
 * can be built again for it (it has at least what sse42 needs), 2 when it can't run the game at all. */
int gt5_cpu_verdict(int level, unsigned have)
{
    if (!(gt5_cpu_needs(level) & ~have)) return 0;
    return (gt5_cpu_needs(0) & ~have) ? 2 : 1;
}

/* ---- trying what CPUID leaves out ----
 * One tiny function per feature, never inlined, called only from gt5_cpu_probe: each executes that feature's
 * instructions (inline assembly: written with intrinsics, the optimizer folded the known-answer checks --
 * lzcnt(x) == 31 into x == 1, andn, movbe, the lanes of a shuffle -- and emitted no such instruction at all).
 * Each returns 1 when it got through; an illegal instruction never returns here (gt5_cpu_try). The ymm ones
 * end with vzeroupper. Nothing else in this file uses these instructions. */
#define GT5_PROBE static __attribute__((noinline, used)) int
static volatile unsigned gt5_pv = 1;                  /* an input the compiler can't see through */
GT5_PROBE gt5_probe_ssse3(void) { __asm__ __volatile__("pshufb %%xmm0, %%xmm0" ::: "xmm0"); return 1; }
GT5_PROBE gt5_probe_sse41(void) { __asm__ __volatile__("pmulld %%xmm0, %%xmm0\n\tptest %%xmm0, %%xmm0" ::: "xmm0", "cc"); return 1; }
GT5_PROBE gt5_probe_sse42(void)
{
    unsigned c = gt5_pv;
    __asm__ __volatile__("crc32l %0, %0\n\tpcmpgtq %%xmm0, %%xmm0" : "+r"(c) :: "xmm0");
    return 1;
}
GT5_PROBE gt5_probe_popcnt(void) { unsigned c = gt5_pv; __asm__ __volatile__("popcntl %0, %0" : "+r"(c) :: "cc"); return c == 1; }
GT5_PROBE gt5_probe_avx(void)        /* a ymm op: faults also when the system doesn't keep the YMM registers */
{
    __asm__ __volatile__("vaddps %%ymm0, %%ymm0, %%ymm0\n\tvzeroupper" ::: "xmm0");
    return 1;
}
GT5_PROBE gt5_probe_fma(void) { __asm__ __volatile__("vfmadd231ps %%xmm0, %%xmm0, %%xmm0" ::: "xmm0"); return 1; }
GT5_PROBE gt5_probe_avx2(void)       /* integer ymm */
{
    __asm__ __volatile__("vpaddd %%ymm0, %%ymm0, %%ymm0\n\tvzeroupper" ::: "xmm0");
    return 1;
}
GT5_PROBE gt5_probe_bmi1(void) { unsigned c = gt5_pv; __asm__ __volatile__("andnl %0, %0, %0" : "+r"(c) :: "cc"); return c == 0; }
GT5_PROBE gt5_probe_bmi2(void)
{
    unsigned c = gt5_pv, m = 0xFFu;
    __asm__ __volatile__("bzhil %1, %0, %0\n\tpextl %1, %0, %0" : "+r"(c) : "r"(m) : "cc");
    return 1;
}
GT5_PROBE gt5_probe_movbe(void)
{
    static volatile unsigned be = 0x04030201u;
    unsigned c;
    __asm__ __volatile__("movbel %1, %0" : "=r"(c) : "m"(be));
    return c == 0x01020304u;
}
GT5_PROBE gt5_probe_lzcnt(void)      /* never faults: without LZCNT its bytes run as BSR, which gives 0 here */
{
    unsigned c, x = gt5_pv;
    __asm__ __volatile__("lzcntl %1, %0" : "=r"(c) : "r"(x) : "cc");
    return c == 31;
}
static int (*const gt5_probe_fn[])(void) = {          /* in GT5_CPU_* bit order */
    gt5_probe_ssse3, gt5_probe_sse41, gt5_probe_sse42, gt5_probe_popcnt, gt5_probe_avx, gt5_probe_fma,
    gt5_probe_avx2, gt5_probe_bmi1, gt5_probe_bmi2, gt5_probe_movbe, gt5_probe_lzcnt
};
/* 1: fn ran and gave the right answer; 0: wrong answer or an illegal instruction */
#ifdef _WIN32
static int gt5_cpu_try(int (*fn)(void))
{
    int ok = 0;
    __try { ok = fn(); }
    __except (GetExceptionCode() == EXCEPTION_ILLEGAL_INSTRUCTION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) { ok = 0; }
    return ok;
}
#else
static sigjmp_buf gt5_cpu_jb;
static void gt5_cpu_sigill(int sig) { (void)sig; siglongjmp(gt5_cpu_jb, 1); }
static int gt5_cpu_try(int (*fn)(void))
{
    struct sigaction sa, old;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = gt5_cpu_sigill;
    sigemptyset(&sa.sa_mask);
    if (sigaction(SIGILL, &sa, &old) != 0) return 0;          /* can't catch it: don't try */
    volatile int ok = 0;
    if (sigsetjmp(gt5_cpu_jb, 1) == 0) ok = fn();
    sigaction(SIGILL, &old, NULL);
    return ok;
}
#endif
/* The features of `missing` that run here. */
unsigned gt5_cpu_probe(unsigned missing)
{
    unsigned runs = 0;
    for (unsigned i = 0; i < sizeof gt5_probe_fn / sizeof gt5_probe_fn[0]; i++)
        if ((missing & (1u << i)) && gt5_cpu_try(gt5_probe_fn[i])) runs |= 1u << i;
    return runs;
}
/* The decision: CPUID's set, then what the probe lets through of what the level still lacks (*carried). The
 * probe is a parameter so the test can stand in for it. */
int gt5_cpu_decide(int level, unsigned* have, unsigned (*probe)(unsigned), unsigned* carried)
{
    *carried = 0;
    const unsigned lack = gt5_cpu_needs(level) & ~*have;
    if (lack && probe) {
        /* AVX's group stands or falls with AVX: FMA and AVX2 need the YMM state the AVX probe checks */
        unsigned runs = probe(lack);
        if ((lack & GT5_CPU_AVX) && !(runs & GT5_CPU_AVX)) runs &= ~(GT5_CPU_FMA | GT5_CPU_AVX2);
        *carried = runs;
        *have |= runs;
    }
    return gt5_cpu_verdict(level, *have);
}

/* ---- telling the player ---- */
#ifdef _WIN32
static int gt5_cpu_env(const char* name, char* buf, DWORD n)
{
    const DWORD r = GetEnvironmentVariableA(name, buf, n);
    if (!r || r >= n) { buf[0] = 0; return 0; }
    return 1;
}
#else
static int gt5_cpu_env(const char* name, char* buf, size_t n)
{
    const char* v = getenv(name);
    if (!v || strlen(v) >= n) { buf[0] = 0; return 0; }
    strcpy(buf, v);
    return 1;
}
#endif
/* The message (UTF-8 for stderr, wide for the box). what: 1 build again, 2 too old. */
#ifdef _WIN32
static void gt5_cpu_box(int level, int what)
{
    char e[16];
    if (gt5_cpu_env("PS3_WINDOW_NONE", e, sizeof e) && strcmp(e, "0") != 0) return;   /* nobody to tell */
    const wchar_t* cl = GetCommandLineW();
    if (cl && (wcsstr(cl, L"--prepare-shaders") || wcsstr(cl, L"--collect-shaders"))) return;
    int zh = 0;
    if (gt5_cpu_env("GT5_MENU_LANG", e, sizeof e) || gt5_cpu_env("GT5_LAUNCHER_LANG", e, sizeof e)) zh = _stricmp(e, "zh") == 0;
    static const wchar_t* const need_en[] = { L"SSE4.2", L"AVX", L"AVX and FMA", L"AVX2" };
    static const wchar_t* const need_zh[] = { L"SSE4.2", L"AVX", L"AVX 和 FMA", L"AVX2" };
    wchar_t buf[640];
    const wchar_t* text = buf;
    if (what == 2)
        text = zh ? L"这台电脑的处理器太旧，无法运行本游戏：需要支持 SSE4.2 的处理器（英特尔 2008 年起、AMD 2011 年起的处理器）。"
                  : L"This PC's processor is too old for the game: it needs one with SSE4.2 (Intel processors from "
                    L"2008 on, AMD ones from 2011 on).";
    else if (zh)
        swprintf(buf, sizeof buf / sizeof buf[0],
                 L"此游戏副本是为支持 %ls 的处理器构建的，而这台电脑的处理器不支持。请在这台电脑上运行启动器中的“更新”"
                 L"（或 Update.bat）：它会为这台处理器重新构建游戏，与首次安装一样需要一些时间。", need_zh[level]);
    else
        swprintf(buf, sizeof buf / sizeof buf[0],
                 L"This copy of the game was built for a processor with %ls, which this PC's processor doesn't have.\n\n"
                 L"Run Update in the launcher (or Update.bat) on this PC: it builds the game again for this processor. "
                 L"That takes a while, like the first install.", need_en[level]);
    MessageBoxW(NULL, text, zh ? L"GT赛车5" : L"Gran Turismo 5", MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND | MB_TOPMOST);
}
#endif

/* The guard itself. Returns 0 (the CRT's initializer contract) or doesn't return. */
static int gt5_cpu_guard_run(void)
{
    char g[16];
    gt5_cpu_env("GT5_CPU_GUARD", g, sizeof g);
    if (!strcmp(g, "0")) return 0;
    const int level = GT5_CPU_LEVEL >= 0 && GT5_CPU_LEVEL <= 3 ? GT5_CPU_LEVEL : 3;
    unsigned have = gt5_cpu_features();
    int pretend = 0;
    for (int l = 0; l < 4; l++)                     /* GT5_CPU_GUARD=<level>: as if it had only that level's */
        if (!strcmp(g, gt5_cpu_level_name[l])) { have &= gt5_cpu_needs(l); pretend = 1; }
    if (!strcmp(g, "old")) { have = 0; pretend = 1; }
    unsigned carried;
    char hs[200], ms[120];
    const int v = gt5_cpu_decide(level, &have, pretend ? NULL : gt5_cpu_probe, &carried);   /* pretending: no probe */
    if (carried) {
        gt5_cpu_names(carried, ms, sizeof ms);
        fprintf(stderr, "[cpu] built for %s; CPUID does not list %s, but %s: carrying on\n", gt5_cpu_level_name[level], ms,
                (carried & (carried - 1)) ? "they run" : "it runs");
    }
    gt5_cpu_names(have, hs, sizeof hs);
    if (v == 0) {
        fprintf(stderr, "[cpu] built for %s; this processor has %s\n", gt5_cpu_level_name[level], hs);
        fflush(stderr);
        return 0;
    }
    gt5_cpu_names(gt5_cpu_needs(level) & ~have, ms, sizeof ms);
    fprintf(stderr, "[cpu] built for %s; this processor lacks %s (it has %s): %s\n", gt5_cpu_level_name[level], ms,
            hs[0] ? hs : "none of the ones checked",
            v == 2 ? "it is too old for the game" : "the game has to be built again on this PC (Update in the launcher)");
    fflush(stderr);
#ifdef _WIN32
    gt5_cpu_box(level, v);
    ExitProcess(GT5_CPU_EXIT);
#else
    if (v == 2) fprintf(stderr, "This PC's processor is too old for the game: it needs one with SSE4.2.\n");
    else fprintf(stderr, "This copy of the game was built for a processor with %s. Run bash setup.sh on this PC to build "
                         "it again for this processor.\n", level == 3 ? "AVX2" : level == 2 ? "AVX and FMA" : "AVX");
    fflush(stderr);
    _exit(GT5_CPU_EXIT);
#endif
    return 0;
}

#ifndef GT5_CPUGUARD_NO_HOOK
#if defined(_WIN32)
/* a C initializer: .CRT$XIA < .CRT$XIAA, .CRT$XIC (the CRT's) < .CRT$XIY (this) < .CRT$XIZ, all run before
 * .CRT$XC*. (.CRT$XIB worked with the game's -MD but not with a static CRT, whose stdio starts at .CRT$XIC.) */
#pragma section(".CRT$XIY", long, read)
__declspec(allocate(".CRT$XIY")) __attribute__((used)) int (*const gt5_cpu_guard_hook)(void) = gt5_cpu_guard_run;
#else
__attribute__((constructor(101), used)) static void gt5_cpu_guard_ctor(void) { (void)gt5_cpu_guard_run(); }
#endif
#endif
