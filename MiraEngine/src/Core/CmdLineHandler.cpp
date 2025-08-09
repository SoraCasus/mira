/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include <args.hxx>
#include <cstring>
#include <string>

#include "Core/CmdLineHandler.hpp"
#include "Core/Log.hpp"

namespace Mira::CommandLine {

	static char* s_PackPath = nullptr;
	static bool  s_Debug    = false;


	void
	Initialize( s32 argc, char** argv ) {
		args::ArgumentParser parser( "MiraEngine" );
		args::Group arguments( parser, "Arguments", args::Group::Validators::DontCare, args::Options::Global );
		args::ValueFlag< std::string > packPath( arguments, "pack", "Path to the pack to load", { 'p' } );
		args::Flag debug( arguments, "debug", "Enable debug mode", { 'd' } );

		try {
			parser.ParseCLI( argc, argv );
		} catch( const args::Completion& e ) {
			MIRA_CORE_ERROR( e.what() );
		} catch( const args::Help& e ) {
			MIRA_CORE_FATAL( "You done goofed!" );
		} catch( const args::ParseError& e ) {
			MIRA_CORE_FATAL( e.what() );
		}

		if( debug ) {
			s_Debug = true;
		}

		if( packPath ) {
			std::string packPathStr = args::get( packPath );
			if( s_PackPath ) {
				delete s_PackPath;
			}

			s_PackPath = new char[ packPathStr.size() + 1 ];
			std::ranges::copy( packPathStr, s_PackPath );
		}
	}

	const char*
	GetPackPath() {
		return s_PackPath;
	}


}
