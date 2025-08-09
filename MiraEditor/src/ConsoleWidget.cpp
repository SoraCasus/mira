/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include <QHeaderView>
#include <QLineEdit>
#include <QPainter>
#include <QStandardItemModel>
#include <QTime>
#include <QTreeView>
#include <QVBoxLayout>

#include <MiraEngine/Core/EditorLog.hpp>

#include "ConsoleWidget.hpp"

static QString
LogLevelToString( Mira::LogLevel level ) {
	switch( level ) {
		case Mira::LogLevel::Trace: return "Trace";
		case Mira::LogLevel::Debug: return "Debug";
		case Mira::LogLevel::Info: return "Info";
		case Mira::LogLevel::Warn: return "Warn";
		case Mira::LogLevel::Error: return "Error";
		case Mira::LogLevel::Fatal: return "Fatal";
		default: return "Unknown";
	}
}

static QColor
GetColorForLevel( Mira::LogLevel level ) {
	switch( level ) {
		case Mira::LogLevel::Trace: return Qt::gray;
		case Mira::LogLevel::Debug: return Qt::cyan;
		case Mira::LogLevel::Info: return Qt::white;
		case Mira::LogLevel::Warn: return Qt::yellow;
		case Mira::LogLevel::Error: return Qt::red;
		case Mira::LogLevel::Fatal: return Qt::darkRed;
		default: return Qt::white;
	}
}

// This C-style callback function is registered with the Mira logging system.
// It receives log data, packages it into a LogEntry, and emits a signal
// to pass the data to the ConsoleWidget on the main GUI thread.
void
Log_Callback(
	const int   level, const char* timestamp, const char* source, const char* logger, const char* message,
	const char* threadId, void*    userData
) {
	auto* console = static_cast< ConsoleWidget* >( userData );
	if( console ) {
		// Emit the signal. Qt's signal/slot mechanism will handle the thread-safe
		// delivery of this data to the OnLogReceived slot.
		emit console->LogReceived( level, timestamp, source, logger, message, threadId );
	}
}

LogItemDelegate::LogItemDelegate( QObject* parent ) :
	QStyledItemDelegate( parent ) {}

void
LogItemDelegate::paint( QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index ) const {
	// Let the base class handle the basic painting
	QStyledItemDelegate::paint( painter, option, index );

	// Custom painting for the 'Level' column to add colour
	if( index.column() == 0 ) {
		auto level = Mira::IntToLogLevel( index.data( Qt::UserRole ).toInt() );
		painter->save();

		painter->setPen( GetColorForLevel( level ) );
		painter->drawText( option.rect.adjusted( 3, 0, 0, 0 ), Qt::AlignVCenter, index.data().toString() );
		painter->restore();
	}
}


ConsoleWidget::ConsoleWidget( QWidget* parent ) :
	QWidget( parent ) {
	m_Layout = new QVBoxLayout( this );
	m_Layout->setContentsMargins( 0, 0, 0, 0 );
	m_Layout->setSpacing( 2 );

	m_LogView = new QTreeView( this );
	m_LogView->setEditTriggers( QAbstractItemView::NoEditTriggers );
	m_LogView->setAlternatingRowColors( true );
	m_LogView->setUniformRowHeights( true );
	m_LogView->header()->setSectionResizeMode( QHeaderView::ResizeToContents );
	m_LogView->header()->setStretchLastSection( true );

	m_LogModel = new QStandardItemModel( 0, 3, this );
	m_LogModel->setHorizontalHeaderLabels( { "Level", "Timestamp", "Message" } );
	m_LogView->setModel( m_LogModel );

	m_LogView->setItemDelegate( new LogItemDelegate( this ) );

	m_InputLine = new QLineEdit( this );
	m_InputLine->setPlaceholderText( "Enter command..." );

	m_Layout->addWidget( m_LogView );
	m_Layout->addWidget( m_InputLine );
	setLayout( m_Layout );

	connect( m_InputLine, &QLineEdit::returnPressed, this, &ConsoleWidget::OnCommandEntered );

	// Connect the cross-thread signal to the thread-safe slot
	connect( this, &ConsoleWidget::LogReceived, this, &ConsoleWidget::OnLogReceived );

	Mira::InitLogFromEditor();
	Mira::SetLogCallback( Log_Callback, this );
}

ConsoleWidget::~ConsoleWidget() {}

void
ConsoleWidget::OnLogReceived(
	int level, const char* timestamp, const char* source, const char* logger, const char* message, const char* threadId
) {
	QList< QStandardItem* > newRow;

	auto levelItem = new QStandardItem( LogLevelToString( Mira::IntToLogLevel( level ) ) );
	levelItem->setData( level, Qt::UserRole );
	newRow.append( levelItem );

	newRow.append( new QStandardItem( timestamp ) );
	newRow.append( new QStandardItem( message ) );

	auto sourceItem = new QStandardItem( QString( "Source: %1" ).arg( source ) );
	auto loggerItem = new QStandardItem( QString( "Logger: %1" ).arg( logger ) );
	auto threadItem = new QStandardItem( QString( "Thread: %1" ).arg( threadId ) );

	levelItem->appendRow( { sourceItem, new QStandardItem(), new QStandardItem() } );
	levelItem->appendRow( { loggerItem, new QStandardItem(), new QStandardItem() } );
	levelItem->appendRow( { threadItem, new QStandardItem(), new QStandardItem() } );

	m_LogView->setFirstColumnSpanned( 0, sourceItem->index(), true );
	m_LogView->setFirstColumnSpanned( 0, loggerItem->index(), true );
	m_LogView->setFirstColumnSpanned( 0, threadItem->index(), true );

	m_LogModel->appendRow( newRow );
}

void
ConsoleWidget::OnCommandEntered() {
	QString command = m_InputLine->text();
	if( command.isEmpty() ) {
		return;
	}

	if( command.toLower() == "clear" ) {
		m_LogModel->clear();
		m_LogModel->setHorizontalHeaderLabels( { "Level", "Timestamp", "Message" } );
	}

	m_InputLine->clear();
}
