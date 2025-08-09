#include <MiraEngine/Core/Log.hpp>

#include "SandboxApp.hpp"

SandboxApp::SandboxApp( s32 argc, char** argv ) : Application( argc, argv ) {}

SandboxApp::~SandboxApp() = default;

void
SandboxApp::OnInit() {
	MIRA_CORE_INFO( "Hello, MiraEngine Sandbox!" );
}

void
SandboxApp::OnUpdate( r32 /*delta*/ ) {}

void
SandboxApp::OnRender() {}

void
SandboxApp::OnShutdown() {
	MIRA_CORE_INFO( "Sandbox shutting down." );
}
