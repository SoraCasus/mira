/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include "MiraEngine.hpp"

namespace flecs {
	class world;
}

namespace Mira::ECS {

	using EntityID = u64;

	class Entity {
		public:

			explicit
			Entity( EntityID id );

			[[nodiscard]]
			bool
			IsValid() const;

			[[nodiscard]]
			inline EntityID
			GetID() const {
				return m_ID;
			}

			void
			Destruct();

			template< typename T >
			void
			AddComponent();

			template< typename T >
			void
			RemoveComponent();

			template< typename T >
			void
			SetComponent( T&& componentData );

			template< typename T >
			T*
			GetComponent();

			template< typename T >
			const T*
			GetComponent() const;

			template< typename T >
			[[nodiscard]]
			bool
			HasComponent() const;

		private:

			flecs::world* m_World;
			EntityID      m_ID;
	};

}

#include "Entity.inl"
