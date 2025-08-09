/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>

#include "Titlebar.hpp"

Titlebar::Titlebar( QWidget* parent ) :
	QWidget( parent ),
	m_TitleLabel( nullptr ),
	m_MinimizeButton( nullptr ),
	m_MaximizeButton( nullptr ),
	m_CloseButton( nullptr ),
	m_IsDragging( false ) {

	setFixedHeight( 40 );

	m_TitleLabel     = new QLabel( "Mira Launcher" );
	m_MinimizeButton = new QPushButton( "-", this );
	m_MaximizeButton = new QPushButton( "[]", this );
	m_CloseButton    = new QPushButton( "X", this );

	// Set object names for styling
	setObjectName( "MiraTitlebar" );
	m_TitleLabel->setObjectName( "titleLabel" );
	m_MinimizeButton->setObjectName( "minimizeButton" );
	m_MaximizeButton->setObjectName( "maximizeButton" );
	m_CloseButton->setObjectName( "closeButton" );

	m_MinimizeButton->setFixedSize( 40, 40 );
	m_MaximizeButton->setFixedSize( 40, 40 );
	m_CloseButton->setFixedSize( 40, 40 );

	QHBoxLayout* layout = new QHBoxLayout( this );
	layout->setContentsMargins( 10, 0, 0, 0 );
	layout->addWidget( m_TitleLabel );
	layout->addStretch();
	layout->addWidget( m_MinimizeButton );
	layout->addWidget( m_MaximizeButton );
	layout->addWidget( m_CloseButton );
	setLayout( layout );

	connect( m_MinimizeButton, &QPushButton::clicked, this, &Titlebar::OnMinimizeClicked );
	connect( m_MaximizeButton, &QPushButton::clicked, this, &Titlebar::OnMaximizeClicked );
	connect( m_CloseButton, &QPushButton::clicked, this, &Titlebar::OnCloseClicked );

	setStyleSheet(
		R"(
        #customTitleBar {
            background-color: #2c3e50;
        }
        #titleLabel {
            color: white;
            font-weight: bold;
        }
        #minimizeButton, #maximizeButton, #closeButton {
            background-color: transparent;
            color: white;
            border: none;
            font-size: 16px;
            font-weight: bold;
        }
        #minimizeButton:hover, #maximizeButton:hover {
            background-color: #34495e;
        }
        #closeButton:hover {
            background-color: #e74c3c;
        }
    )"
	);
}

Titlebar::~Titlebar() {}

void
Titlebar::mousePressEvent( QMouseEvent* event ) {
	if( event->button() == Qt::LeftButton ) {
		m_IsDragging = true;
		m_StartPos   = event->globalPosition().toPoint() - window()->frameGeometry().topLeft();
	}
}

void
Titlebar::mouseMoveEvent( QMouseEvent* event ) {
	if( m_IsDragging ) {
		window()->move( event->globalPosition().toPoint() - m_StartPos );
	}
}

void
Titlebar::mouseReleaseEvent( QMouseEvent* event ) {
	if( event->button() == Qt::LeftButton ) {
		m_IsDragging = false;
	}
}

void
Titlebar::paintEvent( QPaintEvent* event ) {
	Q_UNUSED( event );
	QPainter painter( this );

}

void
Titlebar::OnMinimizeClicked() const {
	window()->showMinimized();
}

void
Titlebar::OnMaximizeClicked() const {
	if( window()->isMaximized() ) {
		window()->showNormal();
		m_MaximizeButton->setText( "[]" );
	} else {
		window()->showMaximized();
		m_MaximizeButton->setText( "[_]" );
	}
}

void
Titlebar::OnCloseClicked() const {
	window()->close();
}
