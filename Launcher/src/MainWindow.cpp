/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QProcess>
#include <QPushButton>
#include <QVBoxLayout>

#include "MainWindow.hpp"
#include "Titlebar.hpp"

MainWindow::MainWindow( QWidget* parent ) :
	QMainWindow( parent ),
	m_BannerLabel( nullptr ),
	m_Fullscreen( nullptr ),
	m_GraphicsQuality( nullptr ),
	m_LaunchButton( nullptr ) {

	setWindowTitle( "Mira Launcher" );
	setWindowFlags( Qt::FramelessWindowHint );
	setFixedSize( 800, 600 );

	SetupUI();

}

MainWindow::~MainWindow() {}

void
MainWindow::SetupUI() {
	m_Titlebar                 = new Titlebar( this );
	m_BannerLabel              = new QLabel( this );
	const QPixmap bannerPixMap = QPixmap( ":/Banner.png" );
	m_BannerLabel->setPixmap( bannerPixMap.scaled( 800, 200, Qt::KeepAspectRatioByExpanding ) );
	m_BannerLabel->setScaledContents( true );

	QWidget*     menuWidget = new QWidget( this );
	QFormLayout* formLayout = new QFormLayout( menuWidget );

	m_Fullscreen = new QCheckBox( this );
	m_Fullscreen->setText( "Fullscreen" );
	formLayout->addRow( "Fullscreen:", m_Fullscreen );

	m_GraphicsQuality = new QComboBox( this );
	m_GraphicsQuality->addItems( { "Low", "Medium", "High", "Ultra", "Holy Fucking Shit!" } );
	formLayout->addRow( "Graphics Quality:", m_GraphicsQuality );

	m_LaunchButton = new QPushButton( "Launch Game", this );
	connect( m_LaunchButton, &QPushButton::clicked, this, &MainWindow::LaunchGame );

	QVBoxLayout* mainLayout = new QVBoxLayout();
	mainLayout->addWidget( m_Titlebar );
	mainLayout->addWidget( m_BannerLabel, 1 );
	mainLayout->addWidget( menuWidget, 2 );
	mainLayout->addWidget( m_LaunchButton );

	QWidget* centralWidget = new QWidget( this );
	centralWidget->setLayout( mainLayout );
	setCentralWidget( centralWidget );
}

void
MainWindow::LaunchGame() {
	QString     program = "./Mira.exe";
	QStringList arguments;

	// Todo: Write config to file

	QProcess::startDetached( program, arguments );
	QApplication::quit();
}
