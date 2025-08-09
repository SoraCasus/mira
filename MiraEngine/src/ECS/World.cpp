/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include "ECS/World.hpp"
#include "Core/Log.hpp"
#include "ECS/SubscriptionManager.hpp"

namespace Mira::ECS {

	World* World::s_Instance = nullptr;

	void
	World::Init() {
		if( !s_Instance ) {
			s_Instance = new World();
			MIRA_CORE_INFO( "World Initialized!" );
		}
	}

	void
	World::Shutdown() {
		if( s_Instance ) {
			delete s_Instance;
			s_Instance = nullptr;
			MIRA_CORE_INFO( "World Shutdown!" );
		}
	}

	World&
	World::Get() {
		return *s_Instance;
	}

	flecs::world*
	World::GetFlecsWorld() {
		return m_World;
	}

	ObserverHandle
	World::Subscribe( EntityID entityId, EntityObserverCallback callback ) {
		return m_SubscriptionManager->Subscribe( entityId, callback );
	}

	void
	World::Unsubscribe( ObserverHandle handle ) {
		m_SubscriptionManager->Unsubscribe( handle );
	}

	World::World() :
		m_World( new flecs::world ) {}

	World::~World() {
		delete m_World;
	}

}
