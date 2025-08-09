#pragma once

#include "MiraEngine/Application.hpp"

class SandboxApp final : public Mira::Application {
	public:

		SandboxApp( s32 argc, char** argv );

		~SandboxApp() override;

		void
		OnInit() override;

		void
		OnUpdate( r32 delta ) override;

		void
		OnRender() override;

		void
		OnShutdown() override;
};
