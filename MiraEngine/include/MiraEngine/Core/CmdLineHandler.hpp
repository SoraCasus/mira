/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include "MiraEngine.hpp"

namespace Mira::CommandLine {

	MIRA_API void
	Initialize( s32 argc, char** argv );


	[[nodiscard]]
	MIRA_API const char*
	GetPackPath();

	[[nodiscard]]
	MIRA_API bool
	IsDebug();

}
