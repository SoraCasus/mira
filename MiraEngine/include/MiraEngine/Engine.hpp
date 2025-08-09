#pragma once

#include "Application.hpp"

namespace Mira {

class MIRA_API Engine {
public:
	Engine(Application* app);

	void Run(u32 targetFps = 60);

private:
	Application* m_App;
	bool m_Running;
};

}
