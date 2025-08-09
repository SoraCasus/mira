/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include "Core/Window.hpp"
#include "Core/GlfwWindow.hpp"

namespace Mira {

	bool GlfwWindow::s_GLFWInitialized = false;

	std::unique_ptr< Window >
	Window::Create( const std::string& title, u32 width, u32 height ) {
		return std::make_unique< GlfwWindow >( title, width, height );
	}


} // Mira
