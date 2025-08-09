#include <chrono>
#include <thread>
#include "Engine.hpp"
#include "ECS/World.hpp"

namespace Mira {

	Engine::Engine( Application* app ) :
		m_App( app ),
		m_Running( true ) {}

	void
	Engine::Run( u32 targetFps ) {
		m_App->OnInit();

		using clock               = std::chrono::high_resolution_clock;
		const r32 targetFrameTime = 1.0f / targetFps;

		while( m_Running ) {
			auto frameStart = clock::now();

			m_App->OnUpdate( targetFrameTime );
			ECS::World::Update( targetFrameTime );
			m_App->OnRender();

			auto                         frameEnd = clock::now();
			std::chrono::duration< r32 > elapsed  = frameEnd - frameStart;
			if( elapsed.count() < targetFrameTime ) {
				std::this_thread::sleep_for(
					std::chrono::duration< r32 >( targetFrameTime - elapsed.count() )
				);
			}
			// TODO: Add exit condition (e.g., window close event)
		}

		m_App->OnShutdown();
	}

}
