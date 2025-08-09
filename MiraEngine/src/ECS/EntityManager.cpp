/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include <flecs.h>

#include "ECS/EntityManager.hpp"

namespace Mira {


	EntityManager&
	EntityManager::Get() {
		static EntityManager instance;
		return instance;
	}

	EntityManager::EntityManager() :
		m_World( new flecs::world ) {}

	EntityManager::~EntityManager() {
		delete m_World;
	}

	EntityID
	EntityManager::CreateEntity() const {
		return m_World->entity().id();
	}

	EntityID
	EntityManager::CreateNamedEntity( const char* name ) const {
		return m_World->entity( name ).id();
	}

	bool
	EntityManager::IsValid( EntityID entity ) const {
		return m_World->entity( entity ).is_alive();
	}

	void
	EntityManager::DeleteEntity( EntityID entity ) const {
		m_World->entity( entity ).destruct();
	}

	void
	EntityManager::Update( r32 delta ) const {
		m_World->progress( delta );
	}

	flecs::world*
	EntityManager::GetWorld() const {
		return m_World;
	}

}
