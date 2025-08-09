/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <QWidget>

QT_BEGIN_NAMESPACE
class QLabel;
class QPushButton;
QT_END_NAMESPACE

class Titlebar final : public QWidget {
		Q_OBJECT

	public:

		explicit
		Titlebar( QWidget* parent = nullptr );

		~Titlebar() override;

	protected:

		void
		mousePressEvent( QMouseEvent* event ) override;

		void
		mouseMoveEvent( QMouseEvent* event ) override;

		void
		mouseReleaseEvent( QMouseEvent* event ) override;

		void
		paintEvent( QPaintEvent* event ) override;

	private slots:

		void
		OnMinimizeClicked() const;

		void
		OnMaximizeClicked() const;

		void
		OnCloseClicked() const;

	private:

		QLabel*      m_TitleLabel;
		QPushButton* m_MinimizeButton;
		QPushButton* m_MaximizeButton;
		QPushButton* m_CloseButton;

		QPoint m_StartPos;
		bool   m_IsDragging;
};
