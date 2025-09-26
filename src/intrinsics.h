#include "math.h"

#define Minimum(A, B) ((A < B) ? (A) : (B))
#define Maximum(A, B) ((A > B) ? (A) : (B))

inline real32
Sin(real32 Angle)
{
    real32 Result = sinf(Angle);
    return (Result);
}

inline real32
Cos(real32 Angle)
{
    real32 Result = cosf(Angle);
    return (Result);
}
//
inline real32
ATan2(real32 Y, real32 X)
{
    real32 Result = atan2f(Y, X);
    return (Result);
}

//
// inline int32
// SignOf(int32 Value)
// {
//     int32 Result = (Value >= 0) ? 1 : -1;
//     return (Result);
// }
//
// inline f32
// SquareRoot(f32 Real32)
// {
//     f32 Result = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(Real32)));
//     return (Result);
// }
//
// inline f32
// ReciprocalSquareRoot(f32 Real32)
// {
//     f32 Result = (1.0f / SquareRoot(Real32));
//     return (Result);
// }
//
// inline real32
// AbsoluteValue(real32 Real32)
// {
//     real32 Result = fabsf(Real32);
//     return (Result);
// }
//
// inline s32
// RoundReal32ToInt32(f32 Real32)
// {
//     s32 Result = _mm_cvtss_si32(_mm_set_ss(Real32));
//     return (Result);
// }
//
// inline u32
// RoundReal32ToUInt32(real32 Real32)
// {
//     u32 Result = (u32)_mm_cvtss_si32(_mm_set_ss(Real32));
//     return (Result);
// }
//
// inline int32
// FloorReal32ToInt32(real32 Real32)
// {
//     // TODO(casey): Do we want to forgo the use of SSE 4.1?
//     int32 Result = _mm_cvtss_si32(_mm_floor_ss(_mm_setzero_ps(), _mm_set_ss(Real32)));
//     return (Result);
// }
//
// inline f32
// Round(f32 Real32)
// {
//     f32 Result = _mm_cvtss_f32(
//         _mm_round_ss(_mm_setzero_ps(), _mm_set_ss(Real32), (_MM_FROUND_TO_NEAREST_INT | _MM_FROUND_NO_EXC)));
//     return (Result);
// }
//
// inline f32
// Floor(f32 Real32)
// {
//     // TODO(casey): Do we want to forgo the use of SSE 4.1?
//     f32 Result = _mm_cvtss_f32(_mm_floor_ss(_mm_setzero_ps(), _mm_set_ss(Real32)));
//     return (Result);
// }
//
// inline int32
// CeilReal32ToInt32(real32 Real32)
// {
//     // TODO(casey): Do we want to forgo the use of SSE 4.1?
//     int32 Result = _mm_cvtss_si32(_mm_ceil_ss(_mm_setzero_ps(), _mm_set_ss(Real32)));
//     return (Result);
// }
//
// inline u32
// Hash32(u64 A, u64 B = 0)
// {
//     u8 Seed[16] = {
//         0xaa,
//         0x9b,
//         0xbd,
//         0xb8,
//         0xa1,
//         0x98,
//         0xac,
//         0x3f,
//         0x1f,
//         0x94,
//         0x07,
//         0xb3,
//         0x8c,
//         0x27,
//         0x93,
//         0x69,
//     };
//     __m128i Hash = _mm_set_epi64x(A, B);
//     Hash = _mm_aesdec_si128(Hash, _mm_loadu_si128((__m128i *)Seed));
//     Hash = _mm_aesdec_si128(Hash, _mm_loadu_si128((__m128i *)Seed));
//     u32 Result = _mm_extract_epi32(Hash, 0);
//     return (Result);
// }
//
// inline int32
// TruncateReal32ToInt32(real32 Real32)
// {
//     int32 Result = (int32)Real32;
//     return (Result);
// }
//
//
// struct bit_scan_result {
//     bool32 Found;
//     uint32 Index;
// };
// inline bit_scan_result
// FindLeastSignificantSetBit(uint32 Value)
// {
//     bit_scan_result Result = {};
//     for (s32 Test = 0; Test < 32; ++Test) {
//         if (Value & (1 << Test)) {
//             Result.Index = Test;
//             Result.Found = true;
//             break;
//         }
//     }
//     return (Result);
// }
//
// inline bit_scan_result
// FindMostSignificantSetBit(uint32 Value)
// {
//     bit_scan_result Result = {};
//
//     for (s32 Test = 32; Test > 0; --Test) {
//         if (Value & (1 << (Test - 1))) {
//             Result.Index = Test - 1;
//             Result.Found = true;
//             break;
//         }
//     }
//     return (Result);
// }
