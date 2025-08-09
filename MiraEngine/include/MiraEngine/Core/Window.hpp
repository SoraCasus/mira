/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <memory>
#include <string>

#include "MiraEngine.hpp"

struct GLFWwindow;

namespace Mira {

	class Window {

		public:

			virtual ~Window() = default;

			virtual void
			OnUpdate() = 0;

			virtual u32
			GetWidth() const = 0;

			virtual u32
			GetHeight() const = 0;

			virtual bool
			ShouldClose() const = 0;

			static std::unique_ptr< Window >
			Create( const std::string& title, u32 width, u32 height );

		protected:

			GLFWwindow* m_Window = nullptr;
	};

} // Mira
