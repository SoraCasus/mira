/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include <iostream>
#include <glad/gl.h>

#include "Render/Renderer.hpp"
#include "Core/Log.hpp"

namespace Mira {
	constexpr auto c_VertexShaderSource = R"(
	#version 330 core
	layout (location = 0) in vec3 aPos;
	void main()
	{
		gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
	}
	)";

	constexpr auto c_FragmentShaderSource = R"(
	#version 330 core
	out vec4 FragColor;
	void main()
	{
		FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);
	}
	)";

	Renderer::Renderer() :
		m_Vbo( 0 ),
		m_Vao( 0 ),
		m_ShaderProgram( 0 ) {}

	Renderer::~Renderer() {
		glDeleteVertexArrays( 1, &m_Vao );
		glDeleteBuffers( 1, &m_Vbo );
		glDeleteProgram( m_ShaderProgram );
	}

	void
	Renderer::Init( APIFunc getProcAddressFunc ) {
		s32 status = gladLoadGL( getProcAddressFunc );
		if( status == 0 ) {
			MIRA_CORE_ERROR( "Failed to initialize GLAD!" );
			return;
		}

		MIRA_CORE_INFO( "OpenGL Initialized!" );
		MIRA_CORE_TRACE( std::format( "OpenGL Version: {0}", (char*)glGetString( GL_VERSION ) ) );
		MIRA_CORE_TRACE( std::format( "OpenGL Vendor: {0}", (char*)glGetString( GL_VENDOR ) ) );
		MIRA_CORE_TRACE( std::format( "OpenGL Renderer: {0}", (char*)glGetString( GL_RENDERER ) ) );
		MIRA_CORE_TRACE(
			std::format( "OpenGL Shading Language Version: {0}", (char*)glGetString( GL_SHADING_LANGUAGE_VERSION ) )
		);

		u32 vertexShader = glCreateShader( GL_VERTEX_SHADER );
		glShaderSource( vertexShader, 1, &c_VertexShaderSource, nullptr );
		glCompileShader( vertexShader );

		u32 fragmentShader = glCreateShader( GL_FRAGMENT_SHADER );
		glShaderSource( fragmentShader, 1, &c_FragmentShaderSource, nullptr );
		glCompileShader( fragmentShader );

		m_ShaderProgram = glCreateProgram();
		glAttachShader( m_ShaderProgram, vertexShader );
		glAttachShader( m_ShaderProgram, fragmentShader );
		glLinkProgram( m_ShaderProgram );
		glDeleteShader( vertexShader );
		glDeleteShader( fragmentShader );

		// @formatter:off
		r32 vertices[] = {
			-0.5F, -0.5F, 0.0F, // Bottom left
			 0.5F, -0.5F, 0.0F, // Bottom right
			 0.0F,  0.5F, 0.0F  // Top center
		};
		// @formatter:on

		glGenVertexArrays( 1, &m_Vao );
		glGenBuffers( 1, &m_Vbo );
		glBindVertexArray( m_Vao );
		glBindBuffer( GL_ARRAY_BUFFER, m_Vbo );
		glBufferData( GL_ARRAY_BUFFER, sizeof( vertices ), vertices, GL_STATIC_DRAW );
		glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof( r32 ), nullptr );
		glEnableVertexAttribArray( 0 );
		glBindVertexArray( 0 );
	}

	void
	Renderer::SetClearColour( r32 r, r32 g, r32 b, r32 a ) {
		glClearColor( r, g, b, a );
	}

	void
	Renderer::SetViewport( r32 x, r32 y, r32 w, r32 h ) {
		glViewport( x, y, w, h );
	}

	void
	Renderer::Draw() {
		glClear( GL_COLOR_BUFFER_BIT );
		glUseProgram( m_ShaderProgram );
		glBindVertexArray( m_Vao );
		glDrawArrays( GL_TRIANGLES, 0, 3 );
	}


}
