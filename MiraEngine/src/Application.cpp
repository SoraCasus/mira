#include <chrono>
#include <thread>

#include "Application.hpp"
#include "ECS/World.hpp"

namespace Mira {

	Application::Application( s32 argc, char** argv ) :
		m_World( nullptr ),
		m_Running( true ) {}

	Application::~Application() {}

	void
	Application::OnInit() {
		ECS::World::Init();
		m_World = &ECS::World::Get();
		m_Renderer.Init( nullptr ); // Pass platform-specific getProcAddress if needed
	}

	void
	Application::OnUpdate( r32 /*delta*/ ) {
		// User override
	}

	void
	Application::OnRender() {
		m_Renderer.Draw();
	}

	void
	Application::OnShutdown() {
		ECS::World::Shutdown();
	}

}
