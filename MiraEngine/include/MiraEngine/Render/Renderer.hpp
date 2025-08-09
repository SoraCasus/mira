/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include "MiraEngine.hpp"

namespace Mira {

	class MIRA_API Renderer {

		public:

			using APIProc = void ( * )();
			using APIFunc = APIProc ( * )( const char* );

			Renderer();

			~Renderer();

			void
			Init( APIFunc getProcAddressFunc );

			void
			Draw();

			void
			SetClearColour( r32 r, r32 g, r32 b, r32 a );

			void
			SetViewport( r32 x, r32 y, r32 w, r32 h );

		private:

			u32 m_Vbo;
			u32 m_Vao;
			u32 m_ShaderProgram;

	};


}
