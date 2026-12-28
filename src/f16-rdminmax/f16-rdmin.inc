// clang-format off
// Copyright 2025 Google LLC
//
// This source code is licensed under the BSD-style license found in the
// LICENSE file in the root directory of this source tree.


#if XNN_ENABLE_ARM_FP16_VECTOR && (XNN_ARCH_ARM || XNN_ARCH_ARM64)
XNN_UKERNEL(xnn_arch_arm_neon_fp16_arith, xnn_f16_rdmin_ukernel_2p2x__neonfp16arith_u32, 2, 32, false, xnn_float16, xnn_float16, void*, NULL)
#endif  // XNN_ENABLE_ARM_FP16_VECTOR && (XNN_ARCH_ARM || XNN_ARCH_ARM64)

#if XNN_ENABLE_SSE41 && (XNN_ARCH_X86 || XNN_ARCH_X86_64)
XNN_UKERNEL(xnn_arch_x86_sse4_1, xnn_f16_rdmin_ukernel_2p2x__sse41_u32, 2, 32, false, xnn_float16, xnn_float16, void*, NULL)
#endif  // XNN_ENABLE_SSE41 && (XNN_ARCH_X86 || XNN_ARCH_X86_64)

#if XNN_ENABLE_AVX2 && (XNN_ARCH_X86 || XNN_ARCH_X86_64)
XNN_UKERNEL(xnn_arch_x86_avx2, xnn_f16_rdmin_ukernel_2p2x__avx2_u32, 2, 32, false, xnn_float16, xnn_float16, void*, NULL)
XNN_UKERNEL(xnn_arch_x86_avx2, xnn_f16_rdmin_ukernel_2p2x__avx2_u64, 2, 64, false, xnn_float16, xnn_float16, void*, NULL)
#endif  // XNN_ENABLE_AVX2 && (XNN_ARCH_X86 || XNN_ARCH_X86_64)

#if XNN_ENABLE_AVX512SKX && (XNN_ARCH_X86 || XNN_ARCH_X86_64)
XNN_UKERNEL(xnn_arch_x86_avx512skx, xnn_f16_rdmin_ukernel_2p2x__avx512skx_u32, 2, 32, false, xnn_float16, xnn_float16, void*, NULL)
XNN_UKERNEL(xnn_arch_x86_avx512skx, xnn_f16_rdmin_ukernel_2p2x__avx512skx_u64, 2, 64, false, xnn_float16, xnn_float16, void*, NULL)
XNN_UKERNEL(xnn_arch_x86_avx512skx, xnn_f16_rdmin_ukernel_2p2x__avx512skx_u128, 2, 128, false, xnn_float16, xnn_float16, void*, NULL)
#endif  // XNN_ENABLE_AVX512SKX && (XNN_ARCH_X86 || XNN_ARCH_X86_64)

#if XNN_ARCH_RISCV && XNN_ENABLE_RISCV_FP16_VECTOR
XNN_UKERNEL(xnn_arch_riscv_vector_fp16_arith, xnn_f16_rdmin_ukernel_2p2x__rvvfp16arith_u8v, 2, 8, true, xnn_float16, xnn_float16, void*, NULL)
#endif  // XNN_ARCH_RISCV && XNN_ENABLE_RISCV_FP16_VECTOR

XNN_UKERNEL(xnn_arch_none, xnn_f16_rdmin_ukernel_2p2x__scalar_u2, 2, 2, false, xnn_float16, xnn_float16, void*, NULL)
