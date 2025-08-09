/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <functional>
#include <memory>
#include <cassert> // For assert

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include "MiraEngine.hpp"

namespace Mira {

	struct LogEntry {
		spdlog::level::level_enum Level;
		std::string               Timestamp;
		std::string               Source;
		std::string               LoggerName;
		std::string               Message;
		std::string               ThreadId;
	};


	class MIRA_API Log {
		public:
            /**
             * @brief Initializes the logging system. Must be called once at application startup.
             */
			static void Init();

            /**
             * @brief Shuts down the logging system. Should be called once at application exit.
             */
            static void Shutdown();

			/**
			 * @brief Retrieves the core engine logger.
			 * @pre Log::Init() must have been called.
			 * @return A shared pointer to the core logger.
			 */
			inline static std::shared_ptr< spdlog::logger >& GetCoreLogger() {
                // This assertion helps catch cases where Init() wasn't called.
                // It will only fire in debug builds.
                assert(s_CoreLogger && "Log::Init() must be called before GetCoreLogger()");
				return s_CoreLogger;
			}

			/**
			 * @brief Retrieves the client application logger.
			 * @pre Log::Init() must have been called.
			 * @return A shared pointer to the client logger.
			 */
			inline static std::shared_ptr< spdlog::logger >& GetClientLogger() {
                assert(s_ClientLogger && "Log::Init() must be called before GetClientLogger()");
				return s_ClientLogger;
			}

		private:
            // The std::once_flag is no longer needed with explicit initialization.
			static std::shared_ptr< spdlog::logger > s_CoreLogger;
			static std::shared_ptr< spdlog::logger > s_ClientLogger;
	};

}

// --- MACROS ---
// These remain unchanged.
#define MIRA_CORE_TRACE(...) ::Mira::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define MIRA_CORE_INFO(...) ::Mira::Log::GetCoreLogger()->info(__VA_ARGS__)
#define MIRA_CORE_WARN(...) ::Mira::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define MIRA_CORE_ERROR(...) ::Mira::Log::GetCoreLogger()->error(__VA_ARGS__)
#define MIRA_CORE_FATAL(...) ::Mira::Log::GetCoreLogger()->critical(__VA_ARGS__)

#define MIRA_TRACE(...) ::Mira::Log::GetClientLogger()->trace(__VA_ARGS__)
#define MIRA_INFO(...) ::Mira::Log::GetClientLogger()->info(__VA_ARGS__)
#define MIRA_WARN(...) ::Mira::Log::GetClientLogger()->warn(__VA_ARGS__)
#define MIRA_ERROR(...) ::Mira::Log::GetClientLogger()->error(__VA_ARGS__)
#define MIRA_FATAL(...) ::Mira::Log::GetClientLogger()->critical(__VA_ARGS__)
