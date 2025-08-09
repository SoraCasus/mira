/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <QMainWindow>

QT_BEGIN_NAMESPACE
class QDockWidget;
QT_END_NAMESPACE

class ConsoleWidget;
class MiraWidget;

class MiraEditorWindow final : public QMainWindow {
		Q_OBJECT

	public:

		explicit
		MiraEditorWindow( QWidget* parent = nullptr );

		~MiraEditorWindow() override;

	private:

		void
		SetupUI();

		ConsoleWidget* m_ConsoleWidget;
		MiraWidget*  m_GameWidget;

		QDockWidget* m_NavigatorDock;
		QDockWidget* m_ConsoleDock;
		QDockWidget* m_VFSDock;
		QDockWidget* m_InspectorDock;
};
