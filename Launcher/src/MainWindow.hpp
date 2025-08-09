/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#pragma once

#include <QMainWindow>


QT_BEGIN_NAMESPACE
class QProcess;
class QCheckBox;
class QLabel;
class QPushButton;
class QComboBox;
QT_END_NAMESPACE

class Titlebar;

class MainWindow final : public QMainWindow {
		Q_OBJECT

	public:

		explicit
		MainWindow( QWidget* parent = nullptr );

		~MainWindow() override;

	private:

		void
		SetupUI();

	private slots:

		static void
		LaunchGame();

	private:

		QLabel* m_BannerLabel;

		QCheckBox* m_Fullscreen;
		QComboBox* m_GraphicsQuality;

		QPushButton* m_LaunchButton;

		Titlebar* m_Titlebar;


};
