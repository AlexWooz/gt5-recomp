/* native_fma.h -- the fused multiply-adds of the sound natives (native_mixer.c, native_jFE031AF6.c,
 * native_jEB79FDFC.c) in a build without FMA (GT5_CPU=avx or sse42). With FMA (the avx2 and avx-fma
 * builds) this header adds nothing: the intrinsics stay the instructions, as before.
 *
 * Without FMA, _mm_fmadd_ps and the others the natives use name the forms below. The natives run
 * inside SPU code, under the SPU float mode (MXCSR round toward zero, flush-to-zero, denormals-are-zero;
 * spu_float_mode_enter), and there a single's x*y + z formed in double precision is the fused result
 * bit for bit: the product of two singles is exact in double, the add truncates once at 53 bits and
 * the narrowing at 24, which under round toward zero is the one truncation of the exact value;
 * denormals-are-zero reads a denormal operand as zero in cvtps2pd / cvtss2sd and flush-to-zero flushes
 * a result below 2^-126 in cvtpd2ps / cvtsd2ss, as they do for the fused op. Only the payload of a NaN
 * result can differ (which NaN operand wins is the instruction form's choice there too); the natives
 * leave a lane that is not an ordinary float to the lifted code. (spu_helpers.h's x4 forms do the same
 * for the lifted code; tests: wip_v0102/perf19/noavx2/tests.)
 * _mm_fmadd_pd (the EQ's twiddle step, in doubles) has no such form: it is fma() per lane, the libm call
 * the lifted code's own double fused multiply-add (spu_dfma) makes in a build without FMA. */
#ifndef NATIVE_FMA_H
#define NATIVE_FMA_H
#if !defined(__FMA__)
#include <immintrin.h>
#include <math.h>
#define NF_INLINE static inline __attribute__((always_inline))
NF_INLINE __m128 nf_fmadd_ps(__m128 a, __m128 b, __m128 c) {               /* a*b + c */
#if defined(__AVX__)
    return _mm256_cvtpd_ps(_mm256_add_pd(_mm256_mul_pd(_mm256_cvtps_pd(a), _mm256_cvtps_pd(b)), _mm256_cvtps_pd(c)));
#else
    const __m128d lo = _mm_add_pd(_mm_mul_pd(_mm_cvtps_pd(a), _mm_cvtps_pd(b)), _mm_cvtps_pd(c));
    const __m128d hi = _mm_add_pd(_mm_mul_pd(_mm_cvtps_pd(_mm_movehl_ps(a, a)), _mm_cvtps_pd(_mm_movehl_ps(b, b))),
                                  _mm_cvtps_pd(_mm_movehl_ps(c, c)));
    return _mm_movelh_ps(_mm_cvtpd_ps(lo), _mm_cvtpd_ps(hi));
#endif
}
NF_INLINE __m128 nf_sign_ps(void) { return _mm_castsi128_ps(_mm_set1_epi32((int)0x80000000u)); }
NF_INLINE __m128 nf_fmsub_ps(__m128 a, __m128 b, __m128 c) { return nf_fmadd_ps(a, b, _mm_xor_ps(c, nf_sign_ps())); }    /* a*b - c */
NF_INLINE __m128 nf_fnmadd_ps(__m128 a, __m128 b, __m128 c) { return nf_fmadd_ps(_mm_xor_ps(a, nf_sign_ps()), b, c); }   /* -(a*b) + c */
/* word 0: a*b + c; words 1-3: a's */
NF_INLINE __m128 nf_fmadd_ss(__m128 a, __m128 b, __m128 c) {
    const __m128d z = _mm_setzero_pd();
    return _mm_cvtsd_ss(a, _mm_add_sd(_mm_mul_sd(_mm_cvtss_sd(z, a), _mm_cvtss_sd(z, b)), _mm_cvtss_sd(z, c)));
}
NF_INLINE __m128 nf_fnmadd_ss(__m128 a, __m128 b, __m128 c) { return nf_fmadd_ss(a, _mm_xor_ps(b, nf_sign_ps()), c); }   /* -(a*b) + c */
NF_INLINE __m128d nf_fmadd_pd(__m128d a, __m128d b, __m128d c) {
    double x[2], y[2], z[2];
    _mm_storeu_pd(x, a); _mm_storeu_pd(y, b); _mm_storeu_pd(z, c);
    return _mm_setr_pd(fma(x[0], y[0], z[0]), fma(x[1], y[1], z[1]));
}
#define _mm_fmadd_ps  nf_fmadd_ps
#define _mm_fmsub_ps  nf_fmsub_ps
#define _mm_fnmadd_ps nf_fnmadd_ps
#define _mm_fmadd_ss  nf_fmadd_ss
#define _mm_fnmadd_ss nf_fnmadd_ss
#define _mm_fmadd_pd  nf_fmadd_pd
#endif
#endif
