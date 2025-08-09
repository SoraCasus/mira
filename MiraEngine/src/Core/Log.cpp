/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 *
 * Implementation for the Mira Engine logging system.
 */


#include <chrono>
#include <vector>
#include <spdlog/details/os.h>
#include <spdlog/fmt/fmt.h>
#include <spdlog/sinks/base_sink.h>

#include "Core/Log.hpp"
#include "Core/EditorLog.hpp"

namespace Mira {

	// These can remain as they are.
	static LogCallback s_LogCallback         = nullptr;
	static void*       s_LogCallbackUserData = nullptr;


	// --- Custom Callback Sink ---
	// This sink forwards log messages to the user-provided callback function.
	template< typename Mutex >
	class CallbackSink : public spdlog::sinks::base_sink< Mutex > {
		protected:

			void
			sink_it_( const spdlog::details::log_msg& msg ) override {
				if( GetLogCallback() ) {
					// ... (Your existing formatting logic is perfectly fine)
					// 1. Level
					u32 level = static_cast< u32 >( msg.level );

					// 2. Timestamp
					auto    time = msg.time;
					time_t  tt = std::chrono::system_clock::to_time_t( time );
					std::tm tm_local = spdlog::details::os::localtime( tt );
					auto    duration_since_epoch = time.time_since_epoch();
					auto    millis = std::chrono::duration_cast< std::chrono::milliseconds >( duration_since_epoch ).
						count() % 1000;
					fmt::memory_buffer timestamp_buf;
					fmt::format_to(
						std::back_inserter( timestamp_buf ),
						"{:04d}-{:02d}-{:02d} {:02d}:{:02d}:{:02d}.{:03d}",
						tm_local.tm_year + 1900, tm_local.tm_mon + 1, tm_local.tm_mday,
						tm_local.tm_hour, tm_local.tm_min, tm_local.tm_sec, millis
					);
					std::string timestamp_str( timestamp_buf.data(), timestamp_buf.size() );

					// 3. Source
					std::string source_str;
					if( !msg.source.empty() ) {
						fmt::memory_buffer source_buf;
						fmt::format_to(
							std::back_inserter( source_buf ), "{}:{}", msg.source.filename, msg.source.line
						);
						source_str.assign( source_buf.data(), source_buf.size() );
					}

					// 4. Logger Name
					std::string logger_name( msg.logger_name.data(), msg.logger_name.size() );

					// 5. Message
					std::string message( msg.payload.data(), msg.payload.size() );

					// 6. Thread ID
					std::string thread_id = fmt::to_string( msg.thread_id );

					GetLogCallback()(
						level,
						timestamp_str.c_str(),
						source_str.c_str(),
						logger_name.c_str(),
						message.c_str(),
						thread_id.c_str(),
						GetLogCallbackUserData()
					);
				}
			}

			void
			flush_() override {}
	};

	using CallbackSink_mt = CallbackSink< std::mutex >;


	// --- Static Member Definitions ---
	std::shared_ptr< spdlog::logger > Log::s_CoreLogger;
	std::shared_ptr< spdlog::logger > Log::s_ClientLogger;

	// --- Log Class Implementation ---
	void
	Log::Init() {
		// No more std::call_once needed, as this function is now called explicitly.
		std::vector< spdlog::sink_ptr > sinks;

		auto console_sink = std::make_shared< spdlog::sinks::stdout_color_sink_mt >();
		console_sink->set_pattern( "%^[%Y-%m-%d %H:%M:%S.%e] [%n] [%l]: %v%$" );
		sinks.push_back( console_sink );

		auto callback_sink = std::make_shared< CallbackSink_mt >();
		callback_sink->set_level( spdlog::level::trace );
		sinks.push_back( callback_sink );

		s_CoreLogger = std::make_shared< spdlog::logger >( "MIRA_CORE", sinks.begin(), sinks.end() );
		spdlog::register_logger( s_CoreLogger );
		s_CoreLogger->set_level( spdlog::level::trace );
		s_CoreLogger->flush_on( spdlog::level::trace );

		s_ClientLogger = std::make_shared< spdlog::logger >( "MIRA_APP", sinks.begin(), sinks.end() );
		spdlog::register_logger( s_ClientLogger );
		s_ClientLogger->set_level( spdlog::level::trace );
		s_ClientLogger->flush_on( spdlog::level::trace );
	}

	void
	Log::Shutdown() {
		// It's good practice to shutdown spdlog to flush all sinks.
		s_ClientLogger.reset();
		s_CoreLogger.reset();
		spdlog::shutdown();
	}

	// --- Callback Getter/Setter ---
	// These remain unchanged
	void
	SetLogCallback( const LogCallback& callback, void* userData ) {
		s_LogCallback         = callback;
		s_LogCallbackUserData = userData;
	}

	LogCallback
	GetLogCallback() {
		return s_LogCallback;
	}

	void*
	GetLogCallbackUserData() {
		return s_LogCallbackUserData;
	}

	void
	InitLogFromEditor() {
		Log::Init();
	}

	LogLevel
	IntToLogLevel( int level ) {
		switch( static_cast< spdlog::level::level_enum >( level ) ) {
			case spdlog::level::trace: return LogLevel::Trace;
			case spdlog::level::debug: return LogLevel::Debug;
			case spdlog::level::info: return LogLevel::Info;
			case spdlog::level::warn: return LogLevel::Warn;
			case spdlog::level::err: return LogLevel::Error;
			case spdlog::level::critical: return LogLevel::Fatal;
			default: return LogLevel::Info;
		}
	}

} // namespace Mira
