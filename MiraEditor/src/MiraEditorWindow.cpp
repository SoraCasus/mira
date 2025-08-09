/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include <QDockWidget>
#include <QLabel>

#include "MiraEditorWindow.hpp"

#include "ConsoleWidget.hpp"
#include "MiraWidget.hpp"

MiraEditorWindow::MiraEditorWindow( QWidget* parent ) :
	QMainWindow( parent ) {
	SetupUI();
}

MiraEditorWindow::~MiraEditorWindow() {}

void
MiraEditorWindow::SetupUI() {
	setWindowTitle( "Mira Editor" );
	resize( 1920, 1080 );

	setDockNestingEnabled( true );

	m_GameWidget = new MiraWidget( this );

	m_NavigatorDock = new QDockWidget( "Navigator", this );
	m_NavigatorDock->setWidget( new QLabel( "Navigator" ) );
	addDockWidget( Qt::LeftDockWidgetArea, m_NavigatorDock );

	m_InspectorDock = new QDockWidget( "Inspector", this );
	m_InspectorDock->setWidget( new QLabel( "Inspector" ) );
	addDockWidget( Qt::RightDockWidgetArea, m_InspectorDock );

	m_VFSDock = new QDockWidget( "VFS", this );
	m_VFSDock->setWidget( new QLabel( "VFS" ) );
	addDockWidget( Qt::RightDockWidgetArea, m_VFSDock );

	m_ConsoleDock = new QDockWidget( "Console", this );
	m_ConsoleWidget = new ConsoleWidget( this );
	m_ConsoleDock->setWidget( m_ConsoleWidget );
	addDockWidget( Qt::BottomDockWidgetArea, m_ConsoleDock );

	setCentralWidget( m_GameWidget );
}
