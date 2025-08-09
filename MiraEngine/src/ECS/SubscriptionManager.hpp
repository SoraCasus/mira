/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include "MiraEngine.hpp"

#include <mutex>
#include <unordered_map>
#include <vector>

namespace flecs {
	class world;
}

namespace Mira::ECS {

	using EntityID       = u64;
	using ObserverHandle = u64;

	using EntityObserverCallback = void ( * )( EntityID );

	class SubscriptionManager {
		public:

			explicit
			SubscriptionManager( flecs::world* world );

			~SubscriptionManager();

			SubscriptionManager( const SubscriptionManager& ) = delete;

			SubscriptionManager&
			operator=( const SubscriptionManager& ) = delete;

			SubscriptionManager( SubscriptionManager&& ) = delete;

			SubscriptionManager&
			operator=( SubscriptionManager&& ) = delete;

			ObserverHandle
			Subscribe( EntityID entity, EntityObserverCallback callback );

			void
			Unsubscribe( ObserverHandle handle );

			void
			Notify( EntityID entity );

		private:

			void UnsubscribeImmediate( ObserverHandle handle );

		private:

			std::mutex m_Mutex;
			u64        m_NextObserverHandle = 1;

			std::unordered_map< EntityID, std::unordered_map< ObserverHandle, EntityObserverCallback > > m_Observers;

			std::unordered_map< ObserverHandle, EntityID > m_HandleToEntity;

			std::atomic_bool m_IsNotifying = false;
			std::vector< ObserverHandle > m_DeferredUnsubscribes;
	};

}
