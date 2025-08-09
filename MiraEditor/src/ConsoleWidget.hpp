/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <QWidget>
#include <QStyledItemDelegate>

#include "MiraEngine.hpp"

QT_BEGIN_NAMESPACE
class QTreeView;
class QLineEdit;
class QVBoxLayout;
class QStandardItemModel;
class QStandardItem;
class QPainter;
class QStyleOptionViewItem;
class QModelIndex;
QT_END_NAMESPACE


class LogItemDelegate : public QStyledItemDelegate {
		Q_OBJECT

	public:

		explicit
		LogItemDelegate( QObject* parent = nullptr );

		void
		paint( QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index ) const override;
};

class ConsoleWidget : public QWidget {
		Q_OBJECT

	public:

		explicit
		ConsoleWidget( QWidget* parent = nullptr );

		~ConsoleWidget() override;

	public slots:

		void
		OnLogReceived(
			int         level, const char* timestamp, const char* source, const char* logger, const char* message,
			const char* threadId
		);

	signals:

		void
		LogReceived(
			int         level, const char* timestamp, const char* source, const char* logger, const char* message,
			const char* threadId
		);

	private slots:

		void
		OnCommandEntered();

	private:

		QVBoxLayout*        m_Layout;
		QTreeView*          m_LogView;
		QLineEdit*          m_InputLine;
		QStandardItemModel* m_LogModel;
};
