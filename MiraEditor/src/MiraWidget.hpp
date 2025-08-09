/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <memory>
#include <QOpenGLFunctions>
#include <QOpenGLWidget>

namespace Mira {
	class Renderer;
}


class MiraWidget : public QOpenGLWidget, protected QOpenGLFunctions {
		Q_OBJECT

	public:

		explicit
		MiraWidget( QWidget* parent = nullptr );

		~MiraWidget() override;

	protected:

		void
		initializeGL() override;

		void
		paintGL() override;

		void
		resizeGL( int width, int height ) override;

	private:

		std::unique_ptr< Mira::Renderer > m_Renderer;
};
