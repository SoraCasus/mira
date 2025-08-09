#pragma once

#include "Entity.hpp"

#include <flecs.h>

#include "ECS/World.hpp"

namespace Impl {
	inline flecs::entity
	GetHandle( flecs::world* world, Mira::ECS::EntityID id ) {
		return flecs::entity( *world, id );
	}
}

namespace Mira::ECS {

	inline
	Entity::Entity( EntityID id ) :
		m_World( World::Get().GetFlecsWorld() ),
		m_ID( id ) {}

	inline bool
	Entity::IsValid() const {
		return m_World != nullptr && m_ID != 0 && Impl::GetHandle( m_World, m_ID ).is_valid();
	}

	// ReSharper disable CppMemberFunctionMayBeConst
	template< typename T >
	void
	Entity::AddComponent() {
		Impl::GetHandle( m_World, m_ID ).add< T >();
	}

	template< typename T >
	void
	Entity::RemoveComponent() {
		Impl::GetHandle( m_World, m_ID ).remove< T >();
	}

	// ReSharper restore CppMemberFunctionMayBeConst

	template< typename T >
	T*
	Entity::GetComponent() {
		return Impl::GetHandle( m_World, m_ID ).get_mut< T >();
	}

	template< typename T >
	const T*
	Entity::GetComponent() const {
		return Impl::GetHandle( m_World, m_ID ).get< T >();
	}

	template< typename T >
	bool
	Entity::HasComponent() const {
		return Impl::GetHandle( m_World, m_ID ).has< T >();
	}

	template< typename T >
	void
	Entity::SetComponent( T&& componentData ) {
		Impl::GetHandle( m_World, m_ID ).set< T >( std::forward< T >( componentData ) );
	}


}
