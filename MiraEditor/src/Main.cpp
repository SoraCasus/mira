/**
 * Created by Sora Casus.
 * Copyright (c) Mirror Domain Studios 2025 All rights reserved.
 */
#include <QApplication>

#include "MiraEditorWindow.hpp"

int
main( int argc, char** argv ) {
	QApplication app( argc, argv );

	MiraEditorWindow window;
	window.show();

	return app.exec();
}
