#include "Internal/DllLoader.hpp"

namespace Mira::Internal {

DllLoader::DllLoader()
	: m_Handle(nullptr), m_CreateApp(nullptr)
{
}

DllLoader::~DllLoader()
{
	Unload();
}

bool DllLoader::Load(const char* dllPath)
{
#if defined(_WIN32)
	m_Handle = LoadLibraryA(dllPath);
	if (!m_Handle) return false;
	m_CreateApp = reinterpret_cast<CreateAppFunc>(
		GetProcAddress(m_Handle, "CreateApplication")
	);
#else
	m_Handle = dlopen(dllPath, RTLD_LAZY);
	if (!m_Handle) return false;
	m_CreateApp = reinterpret_cast<CreateAppFunc>(
		dlsym(m_Handle, "CreateApplication")
	);
#endif
	return m_CreateApp != nullptr;
}

void DllLoader::Unload()
{
	if (m_Handle) {
#if defined(_WIN32)
		FreeLibrary(m_Handle);
#else
		dlclose(m_Handle);
#endif
		m_Handle = nullptr;
		m_CreateApp = nullptr;
	}
}

Mira::Application* DllLoader::CreateApplicationInstance()
{
	if (m_CreateApp)
		return m_CreateApp();
	return nullptr;
}

bool DllLoader::IsLoaded() const
{
	return m_Handle != nullptr && m_CreateApp != nullptr;
}

}
