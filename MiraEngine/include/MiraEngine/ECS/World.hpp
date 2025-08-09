/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <mutex>

#include "MiraEngine.hpp"

namespace flecs {
	class world;
}

namespace Mira::ECS {

	class Entity;
	class SubscriptionManager;

	using ObserverHandle         = u64;
	using EntityID               = u64;
	using EntityObserverCallback = void ( * )( EntityID );

	class MIRA_API World {
		public:

			World( const World& ) = delete;

			World&
			operator=( const World& ) = delete;

			World( World&& ) = delete;

			World&
			operator=( World&& ) = delete;

			static void
			Init();

			static void
			Shutdown();

			static World&
			Get();

			static bool
			Update( r32 delta );

			static Entity
			CreateEntity();

			template< typename T >
			static void
			RegisterComponent();

			static void
			DeferBegin();

			static void
			DeferEnd();

			template< typename... Comps, typename Func >
			static void
			AddSystem( Func&& func );

			template< typename... Comps, typename Func >
			static void
			Query( Func&& func );

			flecs::world*
			GetFlecsWorld();

			ObserverHandle
			Subscribe( EntityID entityId, EntityObserverCallback callback );

			void
			Unsubscribe( ObserverHandle handle );

		private:

			World();

			~World();

			flecs::world* m_World;
			std::mutex    m_EntityCreateMutex;

			std::unique_ptr< SubscriptionManager > m_SubscriptionManager;

			static World* s_Instance;
	};

}

#include "World.inl"
