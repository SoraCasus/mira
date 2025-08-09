#include "SandboxApp.hpp"

extern "C" __declspec(dllexport) Mira::Application*
CreateApplication( s32 argc, char** argv ) {
	return new SandboxApp( argc, argv );
}
