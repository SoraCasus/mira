/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */

#include "MainWindow.hpp"

#include <QApplication>

int
main( int argc, char** argv ) {

	QApplication app( argc, argv );
	MainWindow   window;
	window.show();
	return app.exec();

}
