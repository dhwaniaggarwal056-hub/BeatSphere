#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <map>
#include <memory>

#include "musiclibrary.h"
#include "recommendationsystem.h"
#include "MYplaylist.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;

    MusicLibrary lib;
    RecommendationSystem recommendations;

    std::map<QString, std::unique_ptr<Playlist>> playlists;
};

#endif // MAINWINDOW_H
