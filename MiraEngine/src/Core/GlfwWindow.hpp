/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Core/Log.hpp"
#include "Core/Window.hpp"

namespace Mira {

	class GlfwWindow : public Window {

		public:

			GlfwWindow( const std::string& title, u32 width, u32 height ) {
				m_Data.Title  = title;
				m_Data.Width  = width;
				m_Data.Height = height;
				m_Data.VSync  = true;

				if( !s_GLFWInitialized ) {
					s32 success = glfwInit();
					if( success != GLFW_TRUE ) {
						MIRA_CORE_ERROR( "Failed to initialize GLFW!" );
						return;
					}
					s_GLFWInitialized = true;
				}

				m_Window = glfwCreateWindow( m_Data.Width, m_Data.Height, m_Data.Title.c_str(), nullptr, nullptr );
				glfwMakeContextCurrent( m_Window );

				glfwSetWindowUserPointer( m_Window, &m_Data );
				SetVSync( true );
			}

			virtual ~GlfwWindow() {
				glfwDestroyWindow( m_Window );
				glfwTerminate();
			}

			void
			OnUpdate() override {
				glfwPollEvents();
				glfwSwapBuffers( m_Window );
			}

			u32
			GetWidth() const override {
				return m_Data.Width;
			}

			u32
			GetHeight() const override {
				return m_Data.Height;
			}

			bool
			ShouldClose() const override {
				return glfwWindowShouldClose( m_Window );
			}

			void
			SetVSync( bool enabled ) {
				glfwSwapInterval( enabled ? 1 : 0 );
				m_Data.VSync = enabled;
			}

		private:

			struct WindowData {
				std::string Title;
				u32         Width;
				u32         Height;
				bool        VSync;
			};

			WindowData m_Data;

			static bool s_GLFWInitialized;

	};

}
