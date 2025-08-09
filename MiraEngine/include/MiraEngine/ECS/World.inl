#pragma once

#include "Entity.hpp"
#include "World.hpp"

#include <flecs.h>
#include <utility>

namespace Mira::ECS {

	inline bool
	World::Update( const r32 delta ) {
		return Get().m_World->progress( delta );
	}

	inline Entity
	World::CreateEntity() {
		std::scoped_lock    lock( Get().m_EntityCreateMutex );
		const flecs::entity e = Get().m_World->entity();
		return Entity( e.id() );
	}

	template< typename T >
	void
	World::RegisterComponent() {
		Get().m_World->component< T >();
	}

	inline void
	World::DeferBegin() {
		Get().m_World->defer_begin();
	}

	inline void
	World::DeferEnd() {
		Get().m_World->defer_end();
	}

	template< typename... Comps, typename Func >
	void
	World::AddSystem( Func&& func ) {
		flecs::world* worldPtr = Get().m_World;
		worldPtr->system< Comps... >().each(
			[func = std::forward< Func >( func )]( flecs::entity e, Comps... comps ) {
				func( Entity( e.id() ), comps... );
			}
		);
	}

	template< typename... Comps, typename Func >
	void
	World::Query( Func&& func ) {
		flecs::world* worldPtr = Get().m_World;
		worldPtr->query< Comps... >().each(
			[func = std::forward< Func >( func )]( flecs::entity e, Comps... comps ) {
				func( Entity( e.id() ), comps... );
			}
		);
	}

}
