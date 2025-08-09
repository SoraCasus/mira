#include "VFS/VirtualFileSystem.hpp"
#include <fstream>
#include <filesystem>
#include <future>

namespace Mira {
	std::vector< uint8_t >
	NativeFileSystem::LoadAsset( const std::string& path ) {
		std::ifstream file( path, std::ios::binary );
		if( !file ) {
			return {};
		}
		return std::vector< uint8_t >(
			( std::istreambuf_iterator< char >( file ) ), std::istreambuf_iterator< char >()
		);
	}

	void
	NativeFileSystem::StoreAsset( const std::string& path, std::span< const uint8_t > data ) {
		std::ofstream file( path, std::ios::binary );
		file.write( reinterpret_cast< const char* >( data.data() ), data.size() );
	}

	bool
	PackFile::Load( const std::string& packPath ) {
		std::ifstream file( packPath, std::ios::binary );
		if( !file )
			return false;
		// Simple format: [index_size][index][data]
		size_t indexSize;
		file.read( reinterpret_cast< char* >( &indexSize ), sizeof( indexSize ) );
		std::vector< char > indexBuf( indexSize );
		file.read( indexBuf.data(), indexSize );
		size_t dataStart = sizeof( indexSize ) + indexSize;
		file.seekg( 0, std::ios::end );
		size_t dataSize = static_cast< size_t >( file.tellg() ) - dataStart;
		data.resize( dataSize );
		file.seekg( dataStart, std::ios::beg );
		file.read( reinterpret_cast< char* >( data.data() ), dataSize );
		// Deserialize index
		index.clear();
		size_t pos = 0;
		while( pos < indexBuf.size() ) {
			size_t nameLen = *reinterpret_cast< size_t* >( &indexBuf[ pos ] );
			pos += sizeof( size_t );
			std::string name( indexBuf.data() + pos, nameLen );
			pos += nameLen;
			size_t offset = *reinterpret_cast< size_t* >( &indexBuf[ pos ] );
			pos += sizeof( size_t );
			size_t size = *reinterpret_cast< size_t* >( &indexBuf[ pos ] );
			pos += sizeof( size_t );
			index[ name ] = { offset, size };
		}
		return true;
	}

	bool
	PackFile::Save( const std::string& packPath ) {
		std::ofstream file( packPath, std::ios::binary );
		if( !file )
			return false;
		std::vector< char > indexBuf;
		for( const auto& [ name, entry ] : index ) {
			size_t nameLen = name.size();
			indexBuf.insert(
				indexBuf.end(), reinterpret_cast< char* >( &nameLen ),
				reinterpret_cast< char* >( &nameLen ) + sizeof( size_t )
			);
			indexBuf.insert( indexBuf.end(), name.begin(), name.end() );
			indexBuf.insert(
				indexBuf.end(), reinterpret_cast< const char* >( &entry.offset ),
				reinterpret_cast< const char* >( &entry.offset ) + sizeof( size_t )
			);
			indexBuf.insert(
				indexBuf.end(), reinterpret_cast< const char* >( &entry.size ),
				reinterpret_cast< const char* >( &entry.size ) + sizeof( size_t )
			);
		}
		size_t indexSize = indexBuf.size();
		file.write( reinterpret_cast< const char* >( &indexSize ), sizeof( indexSize ) );
		file.write( indexBuf.data(), indexBuf.size() );
		file.write( reinterpret_cast< const char* >( data.data() ), data.size() );
		return true;
	}

	void
	PackFile::AddAsset( const std::string& assetName, std::span< const uint8_t > assetData ) {
		size_t offset = data.size();
		data.insert( data.end(), assetData.begin(), assetData.end() );
		index[ assetName ] = { offset, assetData.size() };
	}

	std::vector< uint8_t >
	PackFile::GetAsset( const std::string& assetName ) const {
		auto it = index.find( assetName );
		if( it == index.end() )
			return {};
		const Entry& e = it->second;
		return std::vector< uint8_t >( data.begin() + e.offset, data.begin() + e.offset + e.size );
	}

	void
	VirtualFileSystem::MountPackFile( const std::string& mountName, const std::shared_ptr< PackFile >& pack ) {
		mounts[ mountName ] = pack;
	}

	void
	VirtualFileSystem::UnmountPackFile( const std::string& mountName ) {
		mounts.erase( mountName );
	}

	std::vector< uint8_t >
	VirtualFileSystem::LoadAsset( const std::string& path ) {
		// Format: mountName/assetName or native path
		auto pos = path.find( '/' );
		if( pos != std::string::npos ) {
			std::string mount = path.substr( 0, pos );
			std::string asset = path.substr( pos + 1 );
			auto        it    = mounts.find( mount );
			if( it != mounts.end() )
				return it->second->GetAsset( asset );
		}
		return nativeFS.LoadAsset( path );
	}

	void
	VirtualFileSystem::StoreAsset( const std::string& path, std::span< const uint8_t > data ) {
		// Only supports native FS for storing
		nativeFS.StoreAsset( path, data );
	}

	std::future< std::vector< uint8_t > >
	VirtualFileSystem::LoadAssetAsync( const std::string& path ) {
		// Coroutine-based async loading
		return std::async(
			std::launch::async, [this, path] {
				return LoadAsset( path );
			}
		);
	}
}
