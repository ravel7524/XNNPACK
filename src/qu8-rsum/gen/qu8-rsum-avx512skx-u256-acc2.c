// clang-format off
// Auto-generated file. Do not edit!
//   Template: src/qu8-rsum/avx512skx.c.in
//   Generator: tools/xngen
//
// Copyright 2026 Google LLC
//
// This source code is licensed under the BSD-style license found in the
// LICENSE file in the root directory of this source tree.

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#include <immintrin.h>

#include "src/xnnpack/common.h"
#include "src/xnnpack/intrinsics-polyfill.h"
#include "src/xnnpack/microparams.h"
#include "src/xnnpack/reduce.h"


void xnn_qu8_rsum_ukernel__avx512skx_u256_acc2(
    size_t batch,
    const void* input_ptr,
    void* output_ptr,
    const void* restrict params)
{
  const uint8_t* input = (const uint8_t*) input_ptr;
  uint32_t* output = (uint32_t*) output_ptr;
  assert(batch != 0);
  assert(input != NULL);
  assert(output != NULL);

  const __m512i vzero = _mm512_setzero_si512();
  __m512i vacc0 = _mm512_setzero_si512();
  __m512i vacc1 = _mm512_setzero_si512();

  for (; batch >= 256; batch -= 256) {
    const __m512i vt0 = _mm512_sad_epu8(vzero, _mm512_loadu_si512((const __m512i*) (input + 0)));
    const __m512i vt1 = _mm512_sad_epu8(vzero, _mm512_loadu_si512((const __m512i*) (input + 64)));
    const __m512i vt2 = _mm512_sad_epu8(vzero, _mm512_loadu_si512((const __m512i*) (input + 128)));
    const __m512i vt3 = _mm512_sad_epu8(vzero, _mm512_loadu_si512((const __m512i*) (input + 192)));
    input += 256;
    vacc0 = _mm512_add_epi64(vacc0, vt0);
    vacc1 = _mm512_add_epi64(vacc1, vt1);
    vacc0 = _mm512_add_epi64(vacc0, vt2);
    vacc1 = _mm512_add_epi64(vacc1, vt3);
  }
  for (; batch >= 64; batch -= 64) {
    const __m512i vt = _mm512_sad_epu8(vzero, _mm512_loadu_si512((const __m512i*) input));
    input += 64;
    vacc0 = _mm512_add_epi64(vacc0, vt);
  }
  if (XNN_UNLIKELY(batch != 0)) {
    assert(batch >= 1 && batch <= 63);
    const __mmask64 vmask = _cvtu64_mask64((uint64_t) ((UINT64_C(1) << batch) - UINT64_C(1)));
    const __m512i vt = _mm512_sad_epu8(vzero, _mm512_maskz_loadu_epi8(vmask, input));
    vacc0 = _mm512_add_epi64(vacc0, vt);
  }

  vacc0 = _mm512_add_epi64(vacc0, vacc1);

  const __m256i vsum256 = _mm256_add_epi64(
      _mm512_castsi512_si256(vacc0),
      _mm512_extracti64x4_epi64(vacc0, 1));
  __m128i vsum128 = _mm_add_epi64(
      _mm256_castsi256_si128(vsum256),
      _mm256_extracti128_si256(vsum256, 1));
  vsum128 = _mm_add_epi64(vsum128, _mm_unpackhi_epi64(vsum128, vsum128));
  *output += (uint32_t) _mm_cvtsi128_si32(vsum128);
}
