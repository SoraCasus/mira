/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <cstdint>

#ifdef MIRA_PLATFORM_WINDOWS
#ifdef MIRA_BUILD_DLL
#define MIRA_API __declspec(dllexport)
#else
#define MIRA_API __declspec(dllimport)
#endif
#else
#define MIRA_API
#endif


using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

using s8  = int8_t;
using s16 = int16_t;
using s32 = int32_t;
using s64 = int64_t;

using r32 = float;
using r64 = double;
