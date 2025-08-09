#pragma once

#include "Application.hpp"

#if defined(_WIN32)
	#include <windows.h>
	using DllHandle = HMODULE;
#else
	#include <dlfcn.h>
	using DllHandle = void*;
#endif

namespace Mira::Internal {

class DllLoader {
public:
	DllLoader();
	~DllLoader();

	bool Load(const char* dllPath);
	void Unload();

	Mira::Application* CreateApplicationInstance();

	bool IsLoaded() const;

private:
	DllHandle m_Handle;
	using CreateAppFunc = Mira::Application* (*)();
	CreateAppFunc m_CreateApp;
};

}
