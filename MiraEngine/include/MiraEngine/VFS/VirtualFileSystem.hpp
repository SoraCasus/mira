#pragma once

#include <future>
#include <memory>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

#include "MiraEngine.hpp"

namespace Mira {

	class MIRA_API IFileSystem {
		public:

			virtual ~IFileSystem() = default;

			virtual std::vector< uint8_t >
			LoadAsset( const std::string& path ) = 0;

			virtual void
			StoreAsset( const std::string& path, std::span< const uint8_t > data ) = 0;
	};

	class MIRA_API NativeFileSystem : public IFileSystem {
		public:

			std::vector< uint8_t >
			LoadAsset( const std::string& path ) override;

			void
			StoreAsset( const std::string& path, std::span< const uint8_t > data ) override;
	};

	class MIRA_API PackFile {
		public:

			bool
			Load( const std::string& packPath );

			bool
			Save( const std::string& packPath );

			void
			AddAsset( const std::string& assetName, std::span< const uint8_t > data );

			std::vector< uint8_t >
			GetAsset( const std::string& assetName ) const;

		private:

			struct Entry {
				size_t offset, size;
			};

			std::unordered_map< std::string, Entry > index;
			std::vector< uint8_t >                   data;
	};

	class MIRA_API VirtualFileSystem : public IFileSystem {
		public:

			void
			MountPackFile( const std::string& mountName, const std::shared_ptr<PackFile>& pack );

			void
			UnmountPackFile( const std::string& mountName );

			std::vector< uint8_t >
			LoadAsset( const std::string& path ) override;

			void
			StoreAsset( const std::string& path, std::span< const uint8_t > data ) override;

			std::future< std::vector< uint8_t > >
			LoadAssetAsync( const std::string& path );

		private:

			std::unordered_map< std::string, std::shared_ptr< PackFile > > mounts;
			NativeFileSystem                                               nativeFS;
	};
}