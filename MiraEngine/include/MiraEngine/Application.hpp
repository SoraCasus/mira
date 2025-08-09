#pragma once

#include "ECS/World.hpp"
#include "Render/Renderer.hpp"

namespace Mira {

	class MIRA_API Application {
		public:

			Application( s32 argc, char** argv );

			virtual ~Application();

			// Called once at startup
			virtual void
			OnInit();

			// Called once per frame
			virtual void
			OnUpdate( r32 delta );

			// Called once per frame after update
			virtual void
			OnRender();

			// Called once at shutdown
			virtual void
			OnShutdown();

		protected:

			Renderer    m_Renderer;
			ECS::World* m_World;
			bool        m_Running;
	};

}
