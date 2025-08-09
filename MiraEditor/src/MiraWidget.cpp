/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include "MiraWidget.hpp"

#include <MiraEngine/Render/Renderer.hpp>

MiraWidget::MiraWidget( QWidget* parent ) :
	QOpenGLWidget( parent ) {}

MiraWidget::~MiraWidget() {
	makeCurrent();
	m_Renderer.reset();
	doneCurrent();
}

void
MiraWidget::initializeGL() {
	QSurfaceFormat format;
	format.setVersion( 4, 6 );
	format.setProfile( QSurfaceFormat::CoreProfile );
	QSurfaceFormat::setDefaultFormat( format );

	initializeOpenGLFunctions();

	m_Renderer = std::make_unique< Mira::Renderer >();
	m_Renderer->Init(
		[]( const char* proc ) {
			return QOpenGLContext::currentContext()->getProcAddress( proc );
		}
	);
}

void
MiraWidget::paintGL() {
	m_Renderer->SetClearColour( 0.15f, 0.15f, 0.15f, 1.0f );
	m_Renderer->Draw();

	update();
}

void
MiraWidget::resizeGL( int width, int height ) {
	m_Renderer->SetViewport( 0, 0, width, height );
}
