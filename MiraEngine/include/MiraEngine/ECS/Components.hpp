/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once
#include "MiraEngine.hpp"

namespace Mira::ECS {

	struct Transform {
		r32 x, y, z;
		r32 rotation;
		r32 scale;
	};

	struct TriangleRenderer {
		r32 r, g, b;
	};
	
}
