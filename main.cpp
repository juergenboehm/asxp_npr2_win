
#include <QApplication>

#include <QtGlobal>
#include <QLibraryInfo>
#include <QDebug>

#include <QFile>


#include <QImageReader>

#include <QCoreApplication>
#include <QGuiApplication>
#include <QScreen>
#include <QStyleFactory>
#include <QFont>




#include <iostream>
#include <locale>

#include <string>

#include "mainwindow.h"
#include "asxp.h"
#include "roots.h"
#include "eigen.h"

#include "triangularize.h"

#include "tests.h"

using namespace std;

int main(int argc, char* argv[])
{
	if (argc == 2) {
	} else {
	}
	phong_exponent = 32;

    // 1) High-DPI einschalten (wichtig auf Win10/11 mit 125%/150% Skalierung)
    //QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    //QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    //QGuiApplication::setHighDpiScaleFactorRoundingPolicy(
    //Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);

    QCoreApplication::setAttribute(Qt::AA_DisableHighDpiScaling);



	QApplication app(argc, argv);

    // 2) Testweise Fusion-Style und Segoe UI setzen
    app.setStyle(QStyleFactory::create("Fusion"));
    app.setFont(QFont("Segoe UI", 9));   // typische Windows-Systemschrift

    // 3) Nur zur Diagnose einmal ausgeben, was Qt sieht
    QScreen* screen = app.primaryScreen();
    qDebug() << "DPI logical:" << screen->logicalDotsPerInch()
        << "DPI physical:" << screen->physicalDotsPerInch()
        << "scale factor:" << screen->devicePixelRatio();


	//QApplication::setStyle("motif");

    qDebug() << "Qt version:" << qVersion();
    qDebug() << "Qt prefix:" << QLibraryInfo::location(QLibraryInfo::PrefixPath);
    qDebug() << "Plugins:" << QLibraryInfo::location(QLibraryInfo::PluginsPath);


    qDebug() << "Supported image formats:";
    for (const QByteArray& fmt : QImageReader::supportedImageFormats()) {
        qDebug() << " -" << fmt;
    }

    QImage img("C:/Users/Boehm.J/Documents/work-tryout/asxp_npr2/images/open.png");   // oder absoluter Pfad zum Test
    qDebug() << "PNG is null?" << img.isNull();


    QFile f(":/icons/images/open.png");
    qDebug() << "Resource exists?" << f.exists();


    prepare_binom();

    // cout << "prep binom done" << endl;

    print_binom();

    if (argc > 1) {

    	if (string(argv[1]) != "no") {

    		test_unit(string(argv[1]));

    	}
    } else {
    	//test_unit("(x+y) * (a + b)");
    }

    eigen_test();

    //cin.get();

 	Window graphicWin;
	graphicWin.show();
	return app.exec();
}

