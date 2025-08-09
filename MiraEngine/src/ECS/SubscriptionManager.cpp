/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include "SubscriptionManager.hpp"
#include <flecs.h>
#include <algorithm> // For std::find

namespace Mira::ECS {

	// RAII helper to manage the notification flag.
	// This ensures the flag is reset even if a callback throws an exception.
	struct NotifyingGuard {
		std::atomic< bool >& m_flag;

		explicit
		NotifyingGuard( std::atomic< bool >& flag ) :
			m_flag( flag ) {
			m_flag.store( true );
		}

		~NotifyingGuard() {
			m_flag.store( false );
		}
	};

	SubscriptionManager::SubscriptionManager( flecs::world* world ) {
		// Create a flecs observer that listens for component changes on any entity.
		// It captures `this` to call our public NotifyObservers method.
		world->observer()
		     .event( flecs::OnAdd )
		     .event( flecs::OnRemove )
		     .event( flecs::OnSet )
		     .with( flecs::Any ).each(
			     [this]( flecs::entity e ) {
				     // This lambda is called by flecs. We forward the notification
				     // to our own subscription system.
				     this->Notify( e.id() );
			     }
		     );
	}

	SubscriptionManager::~SubscriptionManager() = default;

	void
	SubscriptionManager::Notify( EntityID entityID ) {
		std::vector< EntityObserverCallback > callbacksToCall;

		// Step 1: Lock and copy callbacks to a temporary list.
		{
			std::lock_guard< std::mutex > lock( m_Mutex );
			auto                          it = m_Observers.find( entityID );
			if( it != m_Observers.end() ) {
				callbacksToCall.reserve( it->second.size() );
				for( const auto& pair : it->second ) {
					callbacksToCall.push_back( pair.second );
				}
			}
		}

		if( callbacksToCall.empty() ) {
			return;
		}

		// Step 2: Set the notification flag and call the callbacks.
		// The guard ensures the flag is reset when this scope exits, making it exception-safe.
		NotifyingGuard guard( m_IsNotifying );
		for( const auto& callback : callbacksToCall ) {
			callback( entityID );
		}

		// Step 3: After all notifications are done (when guard is destroyed),
		// process any unsubscriptions that were requested during the callbacks.
		std::lock_guard< std::mutex > lock( m_Mutex );
		if( !m_DeferredUnsubscribes.empty() ) {
			for( ObserverHandle handle : m_DeferredUnsubscribes ) {
				// Call the internal, non-deferred version.
				UnsubscribeImmediate( handle );
			}
			m_DeferredUnsubscribes.clear();
		}
	}

	ObserverHandle
	SubscriptionManager::Subscribe( EntityID entity, EntityObserverCallback callback ) {
		std::lock_guard< std::mutex > lock( m_Mutex );
		ObserverHandle              handle = m_NextObserverHandle++;
		m_Observers[ entity ][ handle ] = callback;
		m_HandleToEntity[ handle ]      = entity;
		return handle;
	}

	void
	SubscriptionManager::Unsubscribe( ObserverHandle handle ) {
		std::lock_guard< std::mutex > lock( m_Mutex );

		// If a notification is in progress on any thread, defer this unsubscription.
		if( m_IsNotifying.load() ) {
			// Avoid adding duplicates to the deferred list.
			if( std::ranges::find( m_DeferredUnsubscribes, handle ) == m_DeferredUnsubscribes.end() ) {
				m_DeferredUnsubscribes.push_back( handle );
			}
			return;
		}

		// Otherwise, no notifications are happening, so we can unsubscribe immediately.
		UnsubscribeImmediate( handle );
	}

	void
	SubscriptionManager::UnsubscribeImmediate( ObserverHandle handle ) {
		// This is the actual removal logic. It assumes the mutex is already held by the caller.
		auto entityIt = m_HandleToEntity.find( handle );
		if( entityIt != m_HandleToEntity.end() ) {
			EntityID entityID      = entityIt->second;
			auto     observerMapIt = m_Observers.find( entityID );
			if( observerMapIt != m_Observers.end() ) {
				observerMapIt->second.erase( handle );
				if( observerMapIt->second.empty() ) {
					m_Observers.erase( observerMapIt );
				}
			}
			m_HandleToEntity.erase( entityIt );
		}
	}
}
