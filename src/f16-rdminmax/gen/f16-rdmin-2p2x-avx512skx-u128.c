// clang-format off
// Auto-generated file. Do not edit!
//   Template: src/f16-rdminmax/s16-simd.c.in
//   Generator: tools/xngen
//
// Copyright 2026 Google LLC
//
// This source code is licensed under the BSD-style license found in the
// LICENSE file in the root directory of this source tree.

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

#include "src/xnnpack/common.h"
#include "src/xnnpack/reduce.h"
#include "src/xnnpack/simd/s16-avx512skx.h"


void xnn_f16_rdmin_ukernel_2p2x__avx512skx_u128(
    size_t rows,
    size_t channels,
    const void* input_ptr,
    size_t input_stride,
    const void* zero,
    void* output_ptr,
    const void* params)
{
  const int16_t* input = (const int16_t*) input_ptr;
  int16_t* output = (int16_t*) output_ptr;
  assert(rows != 0);
  assert(channels != 0);
  assert(input != NULL);
  assert(output != NULL);

  size_t input_increment = 2 * input_stride;
  for (; channels >= 128; channels -= 128) {
    const int16_t* i0 = input;
    const int16_t* i1 = (const int16_t*) ((uintptr_t) input + 1 * input_stride);

    xnn_simd_s16_t vmin0 = xnn_signcomplement_s16(xnn_loadu_s16(output));
    xnn_simd_s16_t vmin32 = xnn_signcomplement_s16(xnn_loadu_s16((const int16_t*) ((uintptr_t) output + 32 * sizeof(int16_t))));
    xnn_simd_s16_t vmin64 = xnn_signcomplement_s16(xnn_loadu_s16((const int16_t*) ((uintptr_t) output + 64 * sizeof(int16_t))));
    xnn_simd_s16_t vmin96 = xnn_signcomplement_s16(xnn_loadu_s16((const int16_t*) ((uintptr_t) output + 96 * sizeof(int16_t))));

    for (int r = rows; r > 0; r -= 2) {
      if XNN_UNPREDICTABLE(r < 2) {
        i1 = i0;
      }
      const xnn_simd_s16_t vin_0_0 = xnn_signcomplement_s16(xnn_loadu_s16(&i0[0]));
      const xnn_simd_s16_t vin_0_32 = xnn_signcomplement_s16(xnn_loadu_s16(&i0[32]));
      const xnn_simd_s16_t vin_0_64 = xnn_signcomplement_s16(xnn_loadu_s16(&i0[64]));
      const xnn_simd_s16_t vin_0_96 = xnn_signcomplement_s16(xnn_loadu_s16(&i0[96]));
      const xnn_simd_s16_t vin_1_0 = xnn_signcomplement_s16(xnn_loadu_s16(&i1[0]));
      const xnn_simd_s16_t vin_1_32 = xnn_signcomplement_s16(xnn_loadu_s16(&i1[32]));
      const xnn_simd_s16_t vin_1_64 = xnn_signcomplement_s16(xnn_loadu_s16(&i1[64]));
      const xnn_simd_s16_t vin_1_96 = xnn_signcomplement_s16(xnn_loadu_s16(&i1[96]));
      vmin0 = xnn_min_s16(vmin0, vin_0_0);
      vmin32 = xnn_min_s16(vmin32, vin_0_32);
      vmin64 = xnn_min_s16(vmin64, vin_0_64);
      vmin96 = xnn_min_s16(vmin96, vin_0_96);
      vmin0 = xnn_min_s16(vmin0, vin_1_0);
      vmin32 = xnn_min_s16(vmin32, vin_1_32);
      vmin64 = xnn_min_s16(vmin64, vin_1_64);
      vmin96 = xnn_min_s16(vmin96, vin_1_96);

      i0 = (const int16_t*) ((uintptr_t) i0 + input_increment);
      i1 = (const int16_t*) ((uintptr_t) i1 + input_increment);
    }

    xnn_storeu_s16(output, xnn_signcomplement_s16(vmin0));
    output = (int16_t*) ((uintptr_t) output + xnn_simd_bytes_s16);
    xnn_storeu_s16(output, xnn_signcomplement_s16(vmin32));
    output = (int16_t*) ((uintptr_t) output + xnn_simd_bytes_s16);
    xnn_storeu_s16(output, xnn_signcomplement_s16(vmin64));
    output = (int16_t*) ((uintptr_t) output + xnn_simd_bytes_s16);
    xnn_storeu_s16(output, xnn_signcomplement_s16(vmin96));
    output = (int16_t*) ((uintptr_t) output + xnn_simd_bytes_s16);

    input = (const int16_t*) ((uintptr_t) input + 128 * sizeof(int16_t));
  }
  if (channels != 0) {
    input_increment = 2 * input_stride;
    do {
      const int16_t* i0 = input;
      const int16_t* i1 = (const int16_t*) ((uintptr_t) input + 1 * input_stride);

      xnn_simd_s16_t vmin;

      if (channels >= xnn_simd_size_s16) {
        vmin = xnn_signcomplement_s16(xnn_loadu_s16(output));
      } else {
        vmin = xnn_signcomplement_s16(xnn_load_tail_safe_s16(output, channels));
      }

      for (int r = rows; r > 0; r -= 2) {
        if XNN_UNPREDICTABLE(r < 2) {
          i1 = i0;
        }
        xnn_simd_s16_t vin0;
        xnn_simd_s16_t vin1;
        if (channels >= xnn_simd_size_s16) {
          vin0 = xnn_signcomplement_s16(xnn_loadu_s16(&i0[0]));
        } else {
          vin0 = xnn_signcomplement_s16(xnn_load_tail_s16(&i0[0], channels));
        }
        if (channels >= xnn_simd_size_s16) {
          vin1 = xnn_signcomplement_s16(xnn_loadu_s16(&i1[0]));
        } else {
          vin1 = xnn_signcomplement_s16(xnn_load_tail_s16(&i1[0], channels));
        }
        vmin = xnn_min_s16(vmin, vin0);
        vmin = xnn_min_s16(vmin, vin1);
        i0 = (const int16_t*) ((uintptr_t) i0 + input_increment);
        i1 = (const int16_t*) ((uintptr_t) i1 + input_increment);
      }

      if (channels >= xnn_simd_size_s16) {
        xnn_storeu_s16(output, xnn_signcomplement_s16(vmin));
        output = (int16_t*) ((uintptr_t) output + xnn_simd_bytes_s16);
        input = (const int16_t*) ((uintptr_t) input + xnn_simd_bytes_s16);
        channels -= xnn_simd_size_s16;
      } else {
        xnn_store_tail_s16(output, xnn_signcomplement_s16(vmin), channels);

        channels = 0;
      }
    } while (channels != 0);
  }
}
