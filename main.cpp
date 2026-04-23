#include "mainwindow.h"

#include <sstream>

#include <QApplication>
#include <QTreeWidget>
#include <QFontDatabase>
#include <QLayout>
#include <QPushButton>

inline QString intToString(int i) {

    std::ostringstream stream;

    stream << std::fixed << i;

    return QString::fromStdString(stream.str());

}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    QTreeWidget fontTree;
    QIcon icon("F.png");

    w.setWindowTitle("A list of fonts available for your system");
    w.setWindowIcon(icon);

    fontTree.resize(640,700);
    fontTree.setColumnCount(2);
    fontTree.setColumnWidth(0,300);
    fontTree.setColumnWidth(1,300);
    fontTree.setHeaderLabels(QStringList() << "Font" << "Smooth Sizes");

    const QStringList fontFamilies = QFontDatabase::families();
    for (const QString &family : fontFamilies) {
        QTreeWidgetItem *familyItem = new QTreeWidgetItem(&fontTree);
        familyItem->setText(0, family);
        familyItem->setFont(0,family);

        const QStringList fontStyles = QFontDatabase::styles(family);
        for (const QString &style : fontStyles) {
            QTreeWidgetItem *styleItem = new QTreeWidgetItem(familyItem);
            styleItem->setText(0, style);

            QString sizes;
            const QList<int> smoothSizes = QFontDatabase::smoothSizes(family, style);
            for (const auto &points : smoothSizes)
                sizes += QString::number(points) + ' ';

            styleItem->setText(1, sizes.trimmed());
        }
    }

    w.layout()->addWidget(&fontTree);
    w.resize(fontTree.width(),fontTree.height());
    w.show();
    return a.exec();

}
