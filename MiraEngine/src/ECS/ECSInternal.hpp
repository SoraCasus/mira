/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <flecs.h>
#include <flecs/addons/flecs_cpp.h>

namespace Mira::ECS {

	flecs::world& GetMainWorld();

	struct WorldImpl {
		flecs::stage* m_Stage;
	};

}