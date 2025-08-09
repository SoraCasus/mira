/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <functional>

#include "MiraEngine.hpp"

namespace Mira {

	enum class LogLevel {
		Trace,
		Debug,
		Info,
		Warn,
		Error,
		Fatal
	};

	using LogCallback = std::function< void(
		int         level, const char* timestamp, const char* source, const char* logger, const char* message,
		const char* threadId, void*    userData
	) >;

	MIRA_API
	void
	SetLogCallback( const LogCallback& callback, void* userData = nullptr );

	MIRA_API
	LogCallback
	GetLogCallback();

	MIRA_API
	void*
	GetLogCallbackUserData();

	MIRA_API
	void InitLogFromEditor();

	MIRA_API
	LogLevel IntToLogLevel( int level );

}
